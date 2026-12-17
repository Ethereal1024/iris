#include "iris/camera_calibrate.hpp"
#include "iris/chessboard_capture.hpp"

namespace iris
{

bool CameraParams::save(const std::string& path) const {
  cv::FileStorage fs(path, cv::FileStorage::WRITE);
  if (!fs.isOpened()) return false;
  fs << "camera_matrix" << camera_matrix;
  fs << "dist_coeffs" << dist_coeffs;
  fs << "image_size" << image_size;
  fs << "error" << error;
  return true;
}

bool CameraParams::load(const std::string& path) {
  cv::FileStorage fs(path, cv::FileStorage::READ);
  if (!fs.isOpened()) return false;
  fs["camera_matrix"] >> camera_matrix;
  fs["dist_coeff"] >> dist_coeffs;
  fs["image_size"] >> image_size;
  fs["error"] >> error;
  return !camera_matrix.empty() && !dist_coeffs.empty();
}

CameraCalibrator::CameraCalibrator(Camera& camera, cv::Size board_size, float square_size)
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
    objPoints, imgPoints, imgSize, camParams.camera_matrix, camParams.dist_coeffs, rvecs, tvecs
  );

  return camParams;
}

}  // namespace iris
