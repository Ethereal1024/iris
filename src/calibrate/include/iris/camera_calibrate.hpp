#pragma once

#include <opencv2/opencv.hpp>

namespace iris
{

struct CameraParams
{
  cv::Mat camera_matrix;
  cv::Mat dist_coeffs;
  double error;
};

class CameraCalibrator
{
public:
  explicit CameraCalibrator(cv::Size board_size, float square_size);
  CameraParams calibrate(const std::vector<cv::Mat> & images);

private:
  cv::Size borad_size_;
  float square_size_;
};

}  // namespace iris