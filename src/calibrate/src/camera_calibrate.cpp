#include "iris/camera_calibrate.hpp"

#include <opencv2/core/utils/filesystem.hpp>

#include "iris/chessboard_capture.hpp"

namespace iris
{

bool CameraParams::save(const std::string & path) const
{
  namespace fs = cv::utils::fs;
  auto parent = fs::getParent(path);
  if (!parent.empty() && !fs::createDirectories(parent)) return false;

  cv::FileStorage storage(path, cv::FileStorage::WRITE);
  if (!storage.isOpened()) return false;
  storage << "camera_matrix" << camera_matrix;
  storage << "dist_coeffs" << dist_coeffs;
  storage << "image_size" << image_size;
  storage << "error" << error;
  return true;
}

bool CameraParams::load(const std::string & path)
{
  cv::FileStorage storage(path, cv::FileStorage::READ);
  if (!storage.isOpened()) return false;
  storage["camera_matrix"] >> camera_matrix;
  storage["dist_coeff"] >> dist_coeffs;
  storage["image_size"] >> image_size;
  storage["error"] >> error;
  return !camera_matrix.empty() && !dist_coeffs.empty();
}

CameraCalibrator::CameraCalibrator(Camera & camera, cv::Size board_size, float square_size)
: camera_(camera), borad_size_(board_size), square_size_(square_size)
{
}

CameraParams CameraCalibrator::calibrate()
{
  std::vector<std::vector<cv::Point3f>> objPoints;
  std::vector<std::vector<cv::Point2f>> imgPoints;
  cv::Size imgSize;

  chessboard_capture(camera_, borad_size_, square_size_, objPoints, imgPoints, imgSize);

  CameraParams camParams;
  std::vector<cv::Mat> rvecs, tvecs;

  camParams.error = cv::calibrateCamera(
    objPoints, imgPoints, imgSize, camParams.camera_matrix, camParams.dist_coeffs, rvecs, tvecs);
  camParams.image_size = imgSize;

  return camParams;
}

}  // namespace iris
