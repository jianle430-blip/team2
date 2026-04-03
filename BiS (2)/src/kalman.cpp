#include "kalman.hpp"

ArmorKalman::ArmorKalman(float dt)
{
    kf = cv::KalmanFilter(6, 2, 0);
    // 
kf.transitionMatrix = (cv::Mat_<float>(6,6) << 
    1,0,dt,0,0.5f*dt*dt,0, 
    0,1,0,dt,0,0.5f*dt*dt, 
    0,0,1,0,dt,0, 
    0,0,0,1,0,dt, 
    0,0,0,0,1,0, 
    0,0,0,0,0,1);

    // 只观测位置
    kf.measurementMatrix = cv::Mat::zeros(2,6,CV_32F);
    kf.measurementMatrix.at<float>(0,0)=1;
    kf.measurementMatrix.at<float>(1,1)=1;

    // 核心参数（装甲板稳定关键）
    cv::setIdentity(kf.processNoiseCov, cv::Scalar::all(2));//// Q：系统噪声
    cv::setIdentity(kf.measurementNoiseCov, cv::Scalar::all(0.01));//// R：测量噪声
    cv::setIdentity(kf.errorCovPost, cv::Scalar::all(1000));

    initialized = false;
}

cv::Point2f ArmorKalman::predict()
{
    if(!initialized)
        return {0,0};

    cv::Mat pred = kf.predict();
    return {
        pred.at<float>(0),
        pred.at<float>(1)
    };
}

void ArmorKalman::update(cv::Point2f m)
{
    cv::Mat meas(2,1,CV_32F);
    meas.at<float>(0)=m.x;
    meas.at<float>(1)=m.y;

    // ===== 初始化 =====
    if(!initialized)
    {
        kf.statePost = (cv::Mat_<float>(6,1) <<
            m.x, m.y,
            0, 0,
            0, 0);

        initialized = true;
        return;
    }

    kf.correct(meas);
}

bool ArmorKalman::isInitialized() const
{
    return initialized;
}