#include "../include/pnp.hpp"

PnPSolver::PnPSolver()
{
    cameraMatrix = (Mat_<double>(3,3) <<
        1765.058015174329,0,631.7913186205518,
        0,1764.856279981145,481.4101036894196,
        0,0,1);

    distCoeffs = (Mat_<double>(5,1) <<
        -0.06800182321074738,
         0.1887479689685331,
         4.056092407514405e-05,
         0.0001113419379028049,
         0.8137759790541468);
}
static void sortPoints(std::vector<cv::Point2f>& pts)
{
    // 按 y 排序（上面两个、下面两个）
    std::sort(pts.begin(), pts.end(),
        [](const cv::Point2f& a,const cv::Point2f& b)
        { return a.y < b.y; });

    // 上面两个
    if(pts[0].x > pts[1].x)
        std::swap(pts[0],pts[1]);

    // 下面两个
    if(pts[2].x < pts[3].x)
        std::swap(pts[2],pts[3]);

    // 最终顺序：
    // 0 左上
    // 1 右上
    // 2 右下
    // 3 左下
}
bool PnPSolver::solve(std::vector<Point2f> imagePoints,
                      Vec3d &rvec,
                      Vec3d &tvec)
{
    sortPoints(imagePoints);
    std::vector<Point3f> objectPoints =
    {
        {-65,-27,0},//  左上
        {65,-27,0},//右上
        {65,27,0},//右下
        {-65,27,0}//左下
    };

    return solvePnP(objectPoints,
                    imagePoints,
                    cameraMatrix,
                    distCoeffs,
                    rvec,
                    tvec);
}
