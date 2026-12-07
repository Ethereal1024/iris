#include "iris/chessboard_capture.hpp"

#include <future>
#include <queue>
#include <thread>
#include <vector>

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
  std::queue<std::future<FindCornersResult>> workers;
  while (true) {
    ImageStamped imgst = camera.read();
    cv::Mat & img = imgst.image;

    cv::Mat gray;
    cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);

    cv::Mat img_show = img.clone();

    while (
      !workers.empty() &&
      (workers.front().valid() == false ||
       workers.front().wait_for(std::chrono::seconds(0)) == std::future_status::ready))
      workers.pop();

    bool update = cv::checkChessboard(gray, board_size);
    if (update) {
      workers.push(std::async(std::launch::async, [=] {
        FindCornersResult result;
        result.found = cv::findChessboardCorners(gray, board_size, result.corners);
        return result;
      }));
      
      if (!workers.empty()) {
        using namespace std::chrono_literals;
        auto & fut = workers.back();
        if (fut.wait_for(100ms) == std::future_status::ready) {
          FindCornersResult result = fut.get();
          std::vector<cv::Point2f> & corners = result.corners;
          bool found = result.found;
          cv::drawChessboardCorners(img_show, board_size, corners, found);
        }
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