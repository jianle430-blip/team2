#ifndef CK_HPP
#define CK_HPP

#include <iostream>
#include <vector>
#include <string>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

class Serial
{
public:
    Serial(const std::string& device, int baudrate);
    ~Serial();

    bool send(float yaw, float pitch, float dist, bool found);

private:
    int fd;
};

#endif