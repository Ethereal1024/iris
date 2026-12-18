#include "iris/camera_calibrate.hpp"
#include "iris/chessboard_capture.hpp"
#include "iris/storage.hpp"

namespace iris
{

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
