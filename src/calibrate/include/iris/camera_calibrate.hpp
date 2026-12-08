#pragma once

#include <opencv2/opencv.hpp>
#include "iris/camera.hpp"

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
  explicit CameraCalibrator(Camera & camera, cv::Size board_size, float square_size);
  CameraParams calibrate();

private:
  Camera & camera_;
  cv::Size borad_size_;
  float square_size_;
};

}  // namespace iris