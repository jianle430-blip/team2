#include <iostream>
#include <opencv2/opencv.hpp>
#include "tiaosp.hpp"
#include <string>

using namespace std;
using namespace cv;


// /// 红色
// int Hmin=0,Smin=0,Vmin=240;
// int Hmax=60,Smax=255,Vmax=255;

/// 蓝色
int Hmin = 72;
int Smin = 37;
int Vmin = 149;

int Hmax = 101;
int Smax = 255;
int Vmax = 255;

int main()
{
    VideoCapture cap("/home/zjl/桌面/BiS/sp/sp3.mp4");
      if(!cap.isOpened())
    {
        cout << "视频打开失败!" << endl;
        return -1;
    }


       //添加一个界面
    namedWindow("tian",(640,480));
    createTrackbar("Hmin","tian",&Hmin,179);
    createTrackbar("Hmax","tian",&Hmax,179);
    createTrackbar("Smin","tian",&Smin,255);
    createTrackbar("Smax","tian",&Smax,255);
    createTrackbar("Vmin","tian",&Vmin,255);
    createTrackbar("Vmax","tian",&Vmax,255);

    Mat img;

    while(true )
    {
    if(!cap.read(img))
    {
        cout<<"视频播放结束"<<endl;
        break;
    }
        Tian(img);
         if(waitKey(1)==27)
             break;
        waitKey(200);
    }


    
    destroyAllWindows();
    return 0;
}        