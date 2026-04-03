#ifndef LIGHT_HPP
#define LIGHT_HPP

#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

class LightBar {
    public:
        RotatedRect rect; // 灯条的旋转矩形
        float length; // 灯条长度
        float width; // 灯条宽度
        float angle; // 灯条角度

        Point2f center;//point2f(x,y)二维浮点坐标

        LightBar (RotatedRect r);
};
vector<LightBar> findLightBars(const Mat mask);

#endif // LIGHT_HPP