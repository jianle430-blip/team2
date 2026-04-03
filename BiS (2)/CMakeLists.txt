cmake_minimum_required(VERSION 3.10)
project(main_project)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 查找OpenCV
find_package(OpenCV REQUIRED)

# MindVision SDK
set(MINDVISION_ROOT /opt/MVS)

# 包含头文件目录
include_directories(${OpenCV_INCLUDE_DIRS})
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${MINDVISION_ROOT}/include)

link_directories(${MINDVISION_ROOT}/lib/64)

add_executable(main_project
    src/main2.cpp
    src/light.cpp
    src/zjb.cpp
    src/tiaoshi.cpp
    src/pnp.cpp
    src/ck.cpp
    src/kalman.cpp
    src/snow.cpp
    src/xjcamera.cpp
)

target_include_directories(main_project
    PRIVATE ${PROJECT_SOURCE_DIR}/include
    PRIVATE ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(main_project
    PRIVATE ${OpenCV_LIBS}
    PRIVATE MVSDK
    PRIVATE pthread
)