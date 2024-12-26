cmake_minimum_required(VERSION 3.5.1)
project(yolox_post_plugin)
set(CMAKE_CXX_STANDARD 11)

add_compile_options(-std=c++11 -O3 -Wall)

set(LIBRARY_OUTPUT_PATH ../../lib)

option(WITH_CROSS_COMPILE "cross compile" OFF)

if (WITH_CROSS_COMPILE)
    message("cross compile")
    set(CMAKE_CXX_COMPILER "aarch64-linux-gnu-g++")
    include_directories(/usr/local/lynxi/include ../../../cpp)
    add_definitions(-DLYNXI_PLUGIN=1)
else()
    set(CMAKE_CXX_COMPILER "g++")
    include_directories(../../../cpp)
endif()

add_library(Yolov3PostPlugin SHARED yolov3_plugin.cpp common.cpp)
add_library(Yolov5PostPlugin SHARED yolov5_plugin.cpp common.cpp)
add_library(Yolov5X7PostPlugin SHARED yolov5_x7_plugin.cpp common.cpp)
add_library(Yolov8PostPlugin SHARED yolov8_plugin.cpp common.cpp)
add_library(Yolov8X6PostPlugin SHARED yolov8_x6_plugin.cpp common.cpp)
add_library(YoloXPostPlugin SHARED yolox_s_plugin.cpp common.cpp)
add_library(Yolov5n6PostPlugin SHARED yolo5n6_plugin.cpp common.cpp)
add_library(Yolov5n6X7PostPlugin SHARED yolo5n6_x7_plugin.cpp common.cpp)
