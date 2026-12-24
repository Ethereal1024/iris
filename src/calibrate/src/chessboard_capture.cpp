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

void chessboard_capture(
  Camera & camera, const cv::Size & board_size, const float square_size,
  std::vector<std::vector<cv::Point3f>> & obj_points,
  std::vector<std::vector<cv::Point2f>> & img_points, cv::Size & img_size)
{
  std::vector<cv::Point3f> obj;
  for (int i = 0; i < board_size.height; ++i) {
    for (int j = 0; j < board_size.width; ++j) {
      obj.emplace_back(j * square_size, i * square_size, 0);
    }
  }
  img_size = camera.read().image.size();

  TimeLimit limit(20);
  int img_num = 0;
  while (true) {
    ImageStamped imgst = camera.read();
    cv::Mat & img = imgst.image;

    cv::Mat gray;
    cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);

    cv::Mat img_show = img.clone();
    std::vector<cv::Point2f> corners;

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
        corners = result.corners;
        cv::drawChessboardCorners(img_show, board_size, corners, result.found);
      }
    }

    cv::imshow("Press q to quit, r to record", img_show);
    auto key = cv::waitKey(1);
    if (key == 'q')
      break;
    else if (key != 'r')
      continue;

    if (!corners.empty()) {
      cv::cornerSubPix(
        gray, corners, cv::Size(11, 11), cv::Size(-1, -1),
        cv::TermCriteria(cv::TermCriteria::EPS | cv::TermCriteria::COUNT, 50, 0.001));
      obj_points.push_back(obj);
      img_points.push_back(corners);
      cv::putText(
        img, cv::format("%d images recorded", img_num++), cv::Point(20, 35),
        cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0, 255, 0), 2, cv::LINE_AA);
    }
  }
}

}  // namespace iris