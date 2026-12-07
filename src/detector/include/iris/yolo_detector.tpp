#include "yolo_detector.hpp"

namespace iris
{

template<typename T>
YoloDetector<T>::YoloDetector(
  Backend & backend, float conf_threshold, float score_threshold, float nms_threshold,
  const cv::Size & input_size)
: input_size_(input_size),
  conf_threshold_(conf_threshold),
  score_threshold_(score_threshold),
  nms_threshold_(nms_threshold),
  backend_(backend)
{
}

template<typename T>
std::vector<T> YoloDetector<T>::detect(const cv::Mat & frame)
{
  cv::Mat img;
  float scale = standarlize(frame, img);

  cv::Mat blob;
  cv::dnn::blobFromImage(img, blob, 1.0 / 255.0, input_size_, cv::Scalar(0, 0, 0), true, false);

  std::vector<cv::Mat> outputs;
  backend_.infer(blob, outputs);

  return parse(outputs, scale);
}

template<typename T>
float YoloDetector<T>::standarlize(const cv::Mat & input, cv::Mat & output)
{
  if (input.empty()) return 1.0f;
  output = cv::Mat(input_size_, input.type(), cv::Scalar());
  auto x_scale = input.cols / static_cast<float>(input_size_.width);
  auto y_scale = input.rows / static_cast<float>(input_size_.height);
  float scale = std::max(x_scale, y_scale);

  auto h = static_cast<int>(input.rows / scale);
  auto w = static_cast<int>(input.cols / scale);

  auto roi = cv::Rect(0, 0, w, h);
  cv::resize(input, output(roi), {w, h});
  return scale;
}

}  // namespace iris