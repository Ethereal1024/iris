#include "iris/chessboard_capture.hpp"

namespace iris
{

std::vector<cv::Mat> chessboard_capture(Camera & camera) {
  while(true) {
    ImageStamped imgst = camera.read();
    cv::imshow("Capture", imgst.image);
  }
}

}