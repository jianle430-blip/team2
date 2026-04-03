#include "xjcamera.hpp"
#include "CameraApi.h"
#include <iostream>

using namespace std;
using namespace cv;

XJCamera::XJCamera()
    : hCamera(-1),
      rgbBuffer(nullptr),
      width(0),
      height(0),
      initialized(false)
{}

XJCamera::~XJCamera()
{
    release();
}

bool XJCamera::init()
{
    int cameraCounts = 1;
    tSdkCameraDevInfo cameraList[1];

    // =============================
    // 枚举相机
    // =============================
    CameraEnumerateDevice(cameraList, &cameraCounts);

    if(cameraCounts == 0)
    {
        cout << "No camera found!" << endl;
        return false;
    }

    // =============================
    // 初始化
    // =============================
    if(CameraInit(&cameraList[0], -1, -1, &hCamera)
        != CAMERA_STATUS_SUCCESS)
    {
        cout << "CameraInit failed!" << endl;
        return false;
    }

    // 获取能力
    tSdkCameraCapbility cap;
    CameraGetCapability(hCamera, &cap);

    width  = cap.sResolutionRange.iWidthMax;
    height = cap.sResolutionRange.iHeightMax;

    // =============================
    // 开始采集
    // =============================
    CameraPlay(hCamera);

    // =============================
    // ISP 输出格式（OpenCV必须BGR）
    // =============================
    CameraSetIspOutFormat(hCamera, CAMERA_MEDIA_TYPE_BGR8);

    // ===================================================
    // ⭐⭐⭐ RoboMaster 稳定ISP设置（核心）
    // ===================================================

    // 1️⃣ 关闭自动曝光（否则颜色乱变）
    CameraSetAeState(hCamera, FALSE);

    // 曝光时间（微秒）
    CameraSetExposureTime(hCamera, 8000);

    // 模拟增益（过大会发白）
    CameraSetAnalogGain(hCamera, 4);

    // 2️⃣ 关闭自动白平衡（红色变白的根本原因）
    CameraSetWbMode(hCamera, FALSE);

    // 手动RGB增益（R,G,B）
    CameraSetGain(hCamera, 150, 100, 100);

    // 3️⃣ 固定帧率（减少亮度跳变）
    CameraSetFrameSpeed(hCamera, 2);

    // ===================================================

    // 分配RGB缓存
    rgbBuffer = (unsigned char*)malloc(width * height * 3);

    if(!rgbBuffer)
    {
        cout << "malloc failed!" << endl;
        CameraUnInit(hCamera);
        hCamera = -1;
        return false;
    }

    initialized = true;

    cout << "Camera init success: "
         << width << "x" << height << endl;

    return true;
}

bool XJCamera::getFrame(Mat& frame)
{
    if(!initialized) return false;

    tSdkFrameHead frameHead;
    BYTE* rawBuffer;

    if(CameraGetImageBuffer(
            hCamera,
            &frameHead,
            &rawBuffer,
            1000) == CAMERA_STATUS_SUCCESS)
    {
        // ISP处理 → RGB
        CameraImageProcess(
            hCamera,
            rawBuffer,
            rgbBuffer,
            &frameHead);

        // 转OpenCV Mat
        frame = Mat(
            frameHead.iHeight,
            frameHead.iWidth,
            CV_8UC3,
            rgbBuffer).clone();

        CameraReleaseImageBuffer(hCamera, rawBuffer);

        return true;
    }

    return false;
}

void XJCamera::release()
{
    if(rgbBuffer)
    {
        free(rgbBuffer);
        rgbBuffer = nullptr;
    }

    if(hCamera != -1)
    {
        CameraUnInit(hCamera);
        hCamera = -1;
    }

    initialized = false;
}