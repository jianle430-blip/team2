#include "tiaosp.hpp"

extern int Hmin,Hmax,Smin,Smax,Vmin,Vmax;

Mat Tian (Mat &img)
{
    Mat imgHXV,mask;
    cvtColor(img,imgHXV,COLOR_BGR2HSV);
    
    Scalar lower(Hmin,Smin,Vmin);
    Scalar upper(Hmax,Smax,Vmax);

    inRange(imgHXV,lower,upper,mask);

    // Mat kernel = getStructuringElement(MORPH_RECT, Size(3,3));
    // morphologyEx(mask, mask, MORPH_CLOSE, kernel);

    // vector<vector<Point>> contours;
    // findContours(mask,contours,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
    
    // for (auto &c : contours)
    // {
    //     if (contourArea(c) < 50) //过滤噪声
    //         continue;

    //     RotatedRect rect = minAreaRect(c);

    //     Point2f pts[4];
    //     rect.points(pts);

    //     for (int i = 0; i < 4; i++)
    //     {
    //         line(img, pts[i], pts[(i+1)%4], Scalar(0,255,0), 2);
    //     }
    // }

    // drawContours(mask,contours,-1,Scalar(255,0,255),2);

    imshow("imge",img);
    imshow("HSV",imgHXV);
    imshow("Mask",mask);
    
    return mask;
}