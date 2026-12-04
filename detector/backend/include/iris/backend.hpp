#ifndef PINGPONG_BACKEND
#define PINGPONG_BACKEND

#include <opencv2/opencv.hpp>

namespace iris
{

class Backend
{
public:
  virtual ~Backend() = default;
  virtual void infer(const cv::Mat & blob, std::vector<cv::Mat> & outputs) = 0;
};

}  // namespace iris

#endif