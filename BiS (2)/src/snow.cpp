#include "../include/snow.hpp"

void drawDebugInfo(Mat& frame, const DebugInfo& info)
{
    int line_height = 25;
    int x_offset = 10;
    int y_start = 25;
    Scalar text_color(0, 255, 0);
    Scalar warn_color(0, 0, 255);

    // 帧信息
    putText(frame, format("Frame: %d", info.frame_count),
            Point(x_offset, y_start), FONT_HERSHEY_SIMPLEX, 0.5, text_color, 1);
    putText(frame, format("FPS: %.1f", info.fps),
            Point(x_offset, y_start + line_height), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 255, 255), 1);

    // 检测信息
    putText(frame, format("Lights: %d", info.light_count),
            Point(x_offset, y_start + 2*line_height), FONT_HERSHEY_SIMPLEX, 0.5, text_color, 1);
    putText(frame, format("Armors: %d", info.armor_count),
            Point(x_offset, y_start + 3*line_height), FONT_HERSHEY_SIMPLEX, 0.5, text_color, 1);

    // 跟踪状态
    Scalar status_color = info.found ? text_color : warn_color;
    putText(frame, format("Found: %s", info.found ? "YES" : "NO"),
            Point(x_offset, y_start + 4*line_height), FONT_HERSHEY_SIMPLEX, 0.5, status_color, 1);

    // 卡尔曼状态
    putText(frame, format("Kalman Init: %s", info.kalman_init ? "YES" : "NO"),
            Point(x_offset, y_start + 5*line_height), FONT_HERSHEY_SIMPLEX, 0.5, text_color, 1);

    // 目标信息
    if (info.found) {
        putText(frame, format("Yaw: %.2f", info.yaw),
                Point(x_offset, y_start + 7*line_height), FONT_HERSHEY_SIMPLEX, 0.5, text_color, 1);
        putText(frame, format("Pitch: %.2f", info.pitch),
                Point(x_offset, y_start + 8*line_height), FONT_HERSHEY_SIMPLEX, 0.5, text_color, 1);
        putText(frame, format("Dist: %.2f", info.dist),
                Point(x_offset, y_start + 9*line_height), FONT_HERSHEY_SIMPLEX, 0.5, text_color, 1);

        // 预测vs实际
        if (info.kalman_init && info.has_prediction) {
            putText(frame, format("Pred: (%.0f, %.0f)", info.predict_pt.x, info.predict_pt.y),
                    Point(x_offset, y_start + 10*line_height), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(255, 255, 0), 1);
            putText(frame, format("Real: (%.0f, %.0f)", info.real_pt.x, info.real_pt.y),
                    Point(x_offset, y_start + 11*line_height), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 0, 255), 1);
        }
    }

    // 丢失计数
    if (!info.found && info.lost_count > 0) {
        putText(frame, format("Lost: %d/%d", info.lost_count, info.max_lost),
                Point(x_offset, y_start + 7*line_height), FONT_HERSHEY_SIMPLEX, 0.5, warn_color, 1);
    }
}
