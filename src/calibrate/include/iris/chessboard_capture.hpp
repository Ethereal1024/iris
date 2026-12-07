#pragma once
#include <vector>
#include <opencv2/opencv.hpp>
#include "iris/camera.hpp"

namespace iris
{

std::vector<cv::Mat> chessboard_capture(Camera & camera, cv::Size board_size);

}