#include "ck.hpp"
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#include <cstring>
#include <iostream>

#pragma pack(1)
struct SendPacket
{
    uint8_t header = 0xAA;

    float yaw;
    float pitch;
    float dist;

    uint8_t found;

    uint8_t tail = 0x55;
};
#pragma pack()

Serial::Serial(const std::string& device, int baudrate)
{
    fd = open(device.c_str(), O_RDWR | O_NOCTTY);

    if (fd < 0)
    {
        perror("open serial failed");
        return;
    }

    termios tty{};
    tcgetattr(fd, &tty);

    cfsetospeed(&tty, B115200);
    cfsetispeed(&tty, B115200);

    tty.c_cflag |= (CLOCAL | CREAD);
    tty.c_cflag &= ~CSIZE;
    tty.c_cflag |= CS8;
    tty.c_cflag &= ~PARENB;
    tty.c_cflag &= ~CSTOPB;
    tty.c_cflag &= ~CRTSCTS;

    tcsetattr(fd, TCSANOW, &tty);

    std::cout << "Serial opened\n";
}

Serial::~Serial()
{
    if(fd > 0)
        close(fd);
}

bool Serial::send(float yaw, float pitch, float dist, bool found)
{
    if(fd < 0) return false;

    SendPacket pkt;

    pkt.yaw = yaw;
    pkt.pitch = pitch;
    pkt.dist = dist;
    pkt.found = found ? 1 : 0;

    write(fd, &pkt, sizeof(pkt));

    return true;
}