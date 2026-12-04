#include "iris/camera_calibrate.hpp"

namespace iris
{

CameraCalibrator::CameraCalibrator(cv::Size board_size, float square_size)
: borad_size_(board_size), square_size_(square_size)
{
}

CameraParams CameraCalibrator::calibrate(const std::vector<cv::Mat> & images)
{
  std::vector<std::vector<cv::Point3f>> objPoints;
  std::vector<std::vector<cv::Point2f>> imgPoints;
  cv::Size imgSize;

  for (const auto & img : images) {
    if (img.empty()) continue;
    imgSize = img.size();

    cv::Mat gray;
    cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);

    std::vector<cv::Point2f> corners;

    bool found = cv::findChessboardCorners(gray, borad_size_, corners);
    if (!found) continue;

    cv::cornerSubPix(
      gray, corners, cv::Size(11, 11), cv::Size(-1, -1),
      cv::TermCriteria(cv::TermCriteria::EPS | cv::TermCriteria::COUNT, 50, 0.001));

    imgPoints.push_back(corners);

    std::vector<cv::Point3f> obj;
    for (int i = 0; i < borad_size_.height; ++i) {
      for (int j = 0; j < borad_size_.width; ++j) {
        obj.emplace_back(j * square_size_, i * square_size_, 0);
      }
    }
    objPoints.push_back(obj);
  }

  CameraParams camParams;

  std::vector<cv::Mat> rvecs, tvecs;

  camParams.error = cv::calibrateCamera(
    objPoints, imgPoints, imgSize, camParams.camera_matrix, camParams.dist_coeffs, rvecs, tvecs
  );

  return camParams;
}

}  // namespace iris
