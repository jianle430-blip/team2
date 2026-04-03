#ifndef SNOW_HPP
#define SNOW_HPP

#include <opencv2/opencv.hpp>
#include "kalman.hpp"

using namespace cv;
using namespace std;

struct DebugInfo {
    int frame_count;
    int light_count;
    int armor_count;
    bool found;
    bool kalman_init;
    double yaw;
    double pitch;
    double dist;
    int lost_count;
    int max_lost;
    Point2f predict_pt;
    Point2f real_pt;
    bool has_prediction;
    double fps;
};

void drawDebugInfo(Mat& frame, const DebugInfo& info);

#endif
