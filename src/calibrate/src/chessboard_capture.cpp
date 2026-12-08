#include "iris/chessboard_capture.hpp"

#include <future>
#include <queue>
#include <thread>
#include <vector>

#include "iris/time_limit.hpp"

namespace iris
{

struct FindCornersResult
{
  std::vector<cv::Point2f> corners;
  bool found;
};

std::vector<cv::Mat> chessboard_capture(Camera & camera, cv::Size board_size)
{
  std::vector<cv::Mat> imgs;
  TimeLimit limit(20);
  while (true) {
    ImageStamped imgst = camera.read();
    cv::Mat & img = imgst.image;

    cv::Mat gray;
    cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);

    cv::Mat img_show = img.clone();

    bool update = cv::checkChessboard(gray, board_size);
    if (update) {
      using namespace std::chrono_literals;
      auto fut = limit.invoke_time_limited(100ms, [=] {
        FindCornersResult result;
        result.found = cv::findChessboardCorners(gray, board_size, result.corners);
        return result;
      });

      if (fut.valid()) {
        FindCornersResult result = fut.get();
        std::vector<cv::Point2f> & corners = result.corners;
        bool found = result.found;
        cv::drawChessboardCorners(img_show, board_size, corners, found);
      }
    }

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