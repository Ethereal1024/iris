#pragma once

#include "detector.hpp"
#include "ql/backend.hpp"

namespace ql
{
template <typename T>
class YoloDetector : public Detector<T>
{
public:
  explicit YoloDetector(
    Backend & backend, float conf_threshold = 0.75f, float score_threshold = 0.75f,
    float nms_threshold = 0.45f, const cv::Size & input_size = cv::Size(640, 640));
  std::vector<T> detect(const cv::Mat & input);

protected:
  virtual std::vector<T> parse(const std::vector<cv::Mat> & outputs, float scale) = 0;

  float conf_threshold_;
  float score_threshold_;
  float nms_threshold_;

private:
  float standarlize(const cv::Mat & input, cv::Mat & output);

  Backend & backend_;
  cv::Size input_size_;
};

}  // namespace ql

#include "yolo_detector.tpp"