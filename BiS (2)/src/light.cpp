#include "../include/light.hpp"

LightBar::LightBar(RotatedRect r)//构造函数，输入一个旋转矩形，计算灯条的属性
{
    rect = r;//保存输入给class的rect旋转矩形

    center = r.center;//保存旋转矩形的中心坐标

    length = max(r.size.height,r.size.width);//灯条长度取旋转矩形的较长边
    width  = min(r.size.height,r.size.width);//灯条宽度取旋转矩形的较短边

float raw_angle = r.angle;

// 统一为竖直方向角度
if (r.size.width > r.size.height)
    raw_angle += 90.0f;

// 归一化到 [-90,90]
if (raw_angle > 90)  raw_angle -= 180;
if (raw_angle < -90) raw_angle += 180;

angle = raw_angle;  
}

vector<LightBar> findLightBars(const Mat mask)//输入一个二值化掩膜，输出一个包含所有灯条信息的vector
{
    vector<vector<Point>> contours;//存储轮廓的vector，每个轮廓是一个Point的vector
    vector<LightBar> lights;//存储灯条信息的vector，每个灯条是一个LightBar对象

    findContours(mask,contours,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);//在掩膜中查找轮廓，RETR_EXTERNAL表示只检索外部轮廓，CHAIN_APPROX_SIMPLE表示压缩水平、垂直和对角线段，只保留端点

    for(auto &c : contours)//遍历每个轮廓，进行灯条筛选
    {
        if (contourArea(c) < 5  || contourArea(c) > 5000)// 增加面积阈值
            continue;

        RotatedRect rect = minAreaRect(c);

        LightBar bar(rect);

        float ratio = bar.length / bar.width;

        if (ratio < 1.2 || ratio > 15) // 提高长宽比阈值
            continue;

        if (bar.length < 5) // 提高最小长度
            continue;

        if (abs(bar.angle) > 60) // 缩小角度范围
            continue;

        lights.push_back(bar);//就将这个灯条添加到输出的vector中
    }

    return lights;//返回包含所有灯条信息的vector
}