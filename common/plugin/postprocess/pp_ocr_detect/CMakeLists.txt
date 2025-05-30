cmake_minimum_required(VERSION 3.5.1)
project(pp_ocr_post_plugin)
set(CMAKE_CXX_STANDARD 11)

add_compile_options(-std=c++11 -O3 -Wall)

option(WITH_CROSS_COMPILE "cross compile" OFF)

if (WITH_CROSS_COMPILE)
    set(OpenCV_DIR ../../osd-opencv/depends/install/lib/cmake/opencv4)
    set(OpenCV_STATIC_INCLUDE_DIR ../../osd-opencv/depends/install/include/opencv4)
    find_package(OpenCV REQUIRED)

    message("cross compile")
    set(CMAKE_CXX_COMPILER "aarch64-linux-gnu-g++")
    set(LIBRARY_OUTPUT_PATH ../../cross_compiled_lib)
    include_directories(/usr/local/lynxi/include ../../../cpp)
    add_definitions(-DLYNXI_PLUGIN=1)
else()
    find_package(OpenCV REQUIRED)
    set(CMAKE_CXX_COMPILER "g++")
    set(LIBRARY_OUTPUT_PATH ../../lib)
    include_directories(../../../cpp)
endif()

add_library(PPOcrDetectPlugin SHARED nn_utils.cpp clipper.cpp paddleocr_plugin.cpp)
TARGET_LINK_LIBRARIES(PPOcrDetectPlugin PRIVATE ${OpenCV_LIBS})