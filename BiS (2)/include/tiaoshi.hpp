#ifndef HSV_HPP
#define HSV_HPP
#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

extern int blue_threshold;
extern int kernel_size;

cv::Mat getMask(cv::Mat img);

#endif // HSV_HPP