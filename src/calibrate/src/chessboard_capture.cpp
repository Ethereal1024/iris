#include "iris/chessboard_capture.hpp"
#include <future>

namespace iris
{

std::vector<cv::Mat> chessboard_capture(Camera & camera, cv::Size board_size)
{
  std::vector<cv::Mat> imgs;
  while (true) {
    ImageStamped imgst = camera.read();
    cv::Mat & img = imgst.image;

    cv::Mat gray;
    cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);

    std::vector<cv::Point2f> corners;
    int flags =
      cv::CALIB_CB_ADAPTIVE_THRESH | cv::CALIB_CB_NORMALIZE_IMAGE | cv::CALIB_CB_FAST_CHECK;
    auto fut = std::async(std::launch::async, [=]{
      return cv::findChessboardCorners(gray, board_size, corners, flags);
    });

    using namespace std::chrono_literals;
    if (fut.wait_for(20ms) != std::future_status::ready) continue;

    cv::Mat img_show = img.clone();
    cv::drawChessboardCorners(img_show, board_size, corners, fut.get());

    cv::imshow("Press q to quit, c to capture", img_show);
    auto key = cv::waitKey(1);
    if (key == 'q')
      break;
    else if (key != 'c')
      continue;
    imgs.push_back(img.clone());
  }
  return imgs;
}

}  // namespace iris