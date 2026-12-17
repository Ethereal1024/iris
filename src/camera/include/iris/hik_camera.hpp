#pragma once

#include "camera.hpp"
namespace iris
{

class HikCamera : public Camera
{
public:
  HikCamera(float exposure_ms = 2, float gain = 10);
  ~HikCamera();
  ImageStamped read() override;

private:
  void * handle_ = nullptr;
};

}  // namespace iris
