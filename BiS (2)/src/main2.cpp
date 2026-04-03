#include <opencv2/opencv.hpp>

#include "tiaoshi.hpp"
#include "light.hpp"
#include "zjb.hpp"
#include "pnp.hpp"
#include "ck.hpp"
#include "kalman.hpp"
#include "snow.hpp"
#include "xjcamera.hpp"

using namespace cv;
using namespace std;

void onTrackbar(int, void*) {
    // 回调函数为空，实际参数在主循环中更新
}

int main()
{
    XJCamera camera;
    if(!camera.init())
    {
        printf("camera init failed\n");
        return -1;
    }

    namedWindow("mask");

    // 创建滑动条 - 蓝色阈值和核大小
    createTrackbar("Blue Threshold", "mask", NULL, 255, onTrackbar);
    setTrackbarPos("Blue Threshold", "mask", blue_threshold);

    createTrackbar("Kernel Size", "mask", NULL, 15, onTrackbar);
    setTrackbarPos("Kernel Size", "mask", kernel_size);

    PnPSolver solver;
    ArmorKalman kalman(0.05f);

    Serial serial("/dev/ttyUSB0",115200);

    Mat frame;

    // 调试变量
    int frame_count = 0;
    int lost_count = 0;
    const int MAX_LOST = 10;
    double current_yaw = 0, current_pitch = 0, current_dist = 0;

    // FPS计算
    TickMeter tm;
    tm.start();

    while(true)
    {
        Mat frame;
        if(!camera.getFrame(frame))
        {
            continue;
        }

        frame_count++;
        bool found = false;
        Point2f final_pt;

        // 从滑动条获取当前参数值
        blue_threshold = getTrackbarPos("Blue Threshold", "mask");
        kernel_size = getTrackbarPos("Kernel Size", "mask");

        // 调用 getMask 函数生成mask（蓝色通道阈值检测）
        Mat mask = getMask(frame);
        auto lights = findLightBars(mask);
        auto armors = matchArmor(lights);

        Armor* bestArmor = nullptr;
        float minDist = 1e9;

        // ===== 预测（仅一次）=====
        Point2f predict_pt;
        if(kalman.isInitialized())
            predict_pt = kalman.predict();

        // ===== 选择目标 =====
        for(auto &a : armors)
        {
            Point2f center =
                (a.pts[0]+a.pts[1]+a.pts[2]+a.pts[3])/4.f;

            float d;

            if(kalman.isInitialized())
                d = norm(center - predict_pt);
            else
                d = norm(center -
                    Point2f(frame.cols/2,frame.rows/2));

            if(d < minDist)
            {
                minDist = d;
                bestArmor = &a;
            }
        }

        // ================= 找到装甲 =================
        if(bestArmor)
        {
            auto &a = *bestArmor;

            // 只要检测到就画框
            for(int i=0;i<4;i++)
            {
                line(frame,
                     a.pts[i],
                     a.pts[(i+1)%4],
                     Scalar(0,255,0),
                     2);
            }

            Point2f center =
                (a.pts[0]+a.pts[1]+a.pts[2]+a.pts[3])/4.f;

            // ===== Kalman更新 =====
            kalman.update(center);

            final_pt = center;   // 紧跟中心

            Vec3d rvec,tvec;
            if(solver.solve(a.pts,rvec,tvec))
            {
                double yaw =
                    atan2(tvec[0],tvec[2])*180/CV_PI;
                double pitch =
                    atan2(tvec[1],tvec[2])*180/CV_PI;
                double dist = norm(tvec);

                // 保存用于显示
                current_yaw = yaw;
                current_pitch = pitch;
                current_dist = dist;

                printf("[PnP] Yaw: %.2f, Pitch: %.2f, Dist: %.2f\n", yaw, pitch, dist);
                serial.send(yaw,pitch,dist,true);
            }

            found = true;
            lost_count = 0;  // 重置丢失计数
        }

        // ================= Kalman显示 =================
        // ⭐ 只有检测到才画十字
        if(found && kalman.isInitialized())
        {
            int s=10;

            line(frame,
                 Point(final_pt.x-s,final_pt.y),
                 Point(final_pt.x+s,final_pt.y),
                 Scalar(255,255,0),2);

            line(frame,
                 Point(final_pt.x,final_pt.y-s),
                 Point(final_pt.x,final_pt.y+s),
                 Scalar(255,255,0),2);
        }
        else
        {
            printf("[LOST] Target not found, lost_count: %d\n", lost_count);
            serial.send(0,0,0,false);
            lost_count++;
        }

        // ================= 调试信息显示 =================
        DebugInfo info;
        info.frame_count = frame_count;
        info.light_count = lights.size();
        info.armor_count = armors.size();
        info.found = found;
        info.kalman_init = kalman.isInitialized();
        info.yaw = current_yaw;
        info.pitch = current_pitch;
        info.dist = current_dist;
        info.lost_count = lost_count;
        info.max_lost = MAX_LOST;
        info.has_prediction = kalman.isInitialized();

        if (found && kalman.isInitialized()) {
            info.predict_pt = predict_pt;
            info.real_pt = final_pt;
        }

        // 计算FPS
        tm.stop();
        info.fps = tm.getFPS();
        tm.reset();
        tm.start();

        drawDebugInfo(frame, info);

        imshow("frame",frame);
        imshow("mask",mask);

        if(waitKey(8)==27) break;
    }

    destroyAllWindows();
    camera.release();
    return 0;
}