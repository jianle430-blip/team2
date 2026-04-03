#ifndef PNP_HPP
#define PNP_HPP

#include <iostream>
#include <vector>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;


class PnPSolver
{
public:

    cv::Mat cameraMatrix;
    cv::Mat distCoeffs;

    PnPSolver();

    bool solve(std::vector<cv::Point2f> imagePoints,
               cv::Vec3d &rvec,
               cv::Vec3d &tvec);
};

#endif // PNP_HPP

