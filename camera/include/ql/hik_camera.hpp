#ifndef PINGPONG_HIK_CAMERA
#define PINGPONG_HIK_CAMERA

#include "camera.hpp"

class HikCamera : public Camera {
public:
  HikCamera(float exposure_ms = 2, float gain = 10);
  ~HikCamera();
  void read(cv::Mat & img, std::chrono::steady_clock::time_point & timestamp) override;
private:
  void* handle_;
};

#endif