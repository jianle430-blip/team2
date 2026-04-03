#include "tiaoshi.hpp"

int blue_threshold = 254;
int kernel_size = 15;

Mat getMask(Mat img)
{
    // 分离BGR通道
    vector<Mat> channels;
    split(img, channels);
    Mat b_channel = channels[2];//2是蓝色通道

    // 蓝色通道阈值化
    Mat mask;
    threshold(b_channel, mask, blue_threshold, 255, THRESH_BINARY);

    // 形态学处理（闭运算）
    int ksize = max(1, kernel_size);
    Mat kernel = getStructuringElement(MORPH_RECT, Size(ksize, ksize));
    morphologyEx(mask, mask, MORPH_CLOSE, kernel);

    return mask;
} 