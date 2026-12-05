#include <opencv2/opencv.hpp>
#include <opencv2/barcode.hpp>
#include <iostream>

using namespace std;

int main() {
  cv::Mat img = cv::imread("../media/1.JPEG");
  cv::imshow("blah", img);
  cv::waitKey(0);
  cv::destroyAllWindows();
  return 0;
}
