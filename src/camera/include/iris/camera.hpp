#ifndef PINGPONG_CAMERA
#define PINGPONG_CAMERA

#include <chrono>
#include <opencv2/opencv.hpp>

class Camera
{
public:
  virtual ~Camera() = default;
  virtual void read(cv::Mat & img, std::chrono::steady_clock::time_point & timestamp) = 0;
};

#endif  // CAMERA