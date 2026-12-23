#pragma once

#include <opencv2/opencv.hpp>
#include "iris/camera.hpp"
#include "iris/storage.hpp"

namespace iris
{

struct CameraParams
{
  cv::Mat camera_matrix;
  cv::Mat dist_coeffs;
  cv::Size image_size;
  double error;
};

IRIS_SERIALIZE_DEF(CameraParams,
  IRIS_SERIALIZE_ELEMENT(camera_matrix);
  IRIS_SERIALIZE_ELEMENT(dist_coeffs);
  IRIS_SERIALIZE_ELEMENT(image_size);
  IRIS_SERIALIZE_ELEMENT(error);
)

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