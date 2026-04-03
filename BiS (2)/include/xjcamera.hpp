#ifndef XJCAMERA_HPP
#define XJCAMERA_HPP

#include <opencv2/opencv.hpp>

class XJCamera {
public:
    XJCamera();
    ~XJCamera();

    bool init();
    bool getFrame(cv::Mat& frame);
    void release();

private:
    int hCamera;
    unsigned char* rgbBuffer;
    int width;
    int height;
    bool initialized;
};

#endif // XJCAMERA_HPP
