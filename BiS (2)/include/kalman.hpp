#pragma once
#include <opencv2/opencv.hpp>

class ArmorKalman
{
public:
    ArmorKalman(float dt = 0.05f);   // ⭐加入dt

    cv::Point2f predict();
    void update(cv::Point2f measurement);

    bool isInitialized() const;

private:
    cv::KalmanFilter kf;
    bool initialized;
    cv::Point2f last_measure;
};