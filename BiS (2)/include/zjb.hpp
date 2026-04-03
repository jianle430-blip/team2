#ifndef ZJB_HPP
#define ZJB_HPP

#include <iostream>
#include <vector>
#include <opencv2/opencv.hpp>
#include "light.hpp"

using namespace std;
using namespace cv;

class Armor
{
public:

    LightBar left;//装甲板的左边灯条
    LightBar right;//装甲板的右边灯条

    vector<Point2f> pts;//装甲板的四个顶点坐标，按照顺时针或逆时针顺序存储

    Point2f center;//装甲板的中心坐标

    Armor(LightBar l,LightBar r);

};

vector<Armor> matchArmor(const vector<LightBar> &lights);//

#endif // ZJB_HPP
