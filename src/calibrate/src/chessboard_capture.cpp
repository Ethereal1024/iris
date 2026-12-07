#include "iris/chessboard_capture.hpp"

namespace iris
{

std::vector<cv::Mat> chessboard_capture(Camera & camera, cv::Size board_size) {
  std::vector<cv::Mat> imgs;
  while(true) {
    ImageStamped imgst = camera.read();
    cv::Mat & img = imgst.image;

    std::vector<cv::Point2f> corners;
    bool found = cv::findChessboardCorners(img, board_size, corners);

    cv::Mat img_show = img.clone();
    cv::drawChessboardCorners(img_show, board_size, corners, found);

    cv::imshow("Press q to quit, c to capture", img_show);
    auto key = cv::waitKey(1);
    if (key == 'q') break;
    else if (key != 'c') continue;
    cv::imshow("Captured", img_show);
    imgs.push_back(img);
  }
  return imgs;
}

}