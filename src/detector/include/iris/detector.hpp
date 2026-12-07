#ifndef PINGPONG_DETECTOR
#define PINGPONG_DETECTOR

#include <opencv2/opencv.hpp>

namespace iris
{

template <typename T>
class Detector
{
public:
  virtual ~Detector() = default;

protected:
  virtual std::vector<T> detect(const cv::Mat & input) = 0;
};

}  // namespace iris

#endif