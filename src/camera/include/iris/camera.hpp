#pragma once

#include <chrono>
#include <opencv2/opencv.hpp>

namespace iris {

struct ImageStamped {
  cv::Mat image;
  std::chrono::steady_clock::time_point timestamp;
};

class Camera
{
public:
  virtual ~Camera() = default;
  virtual ImageStamped read() = 0;
};

}