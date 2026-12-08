#pragma once
#include <opencv2/opencv.hpp>
#include <vector>

#include "iris/camera.hpp"

namespace iris
{

void chessboard_capture(
  Camera & camera, const cv::Size & board_size, const float square_size,
  std::vector<std::vector<cv::Point3f>> & obj_points,
  std::vector<std::vector<cv::Point2f>> & img_points, cv::Size & img_size);

}