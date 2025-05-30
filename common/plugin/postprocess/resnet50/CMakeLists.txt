cmake_minimum_required(VERSION 3.5.1)
project(resnet50_post_plugin)
set(CMAKE_CXX_STANDARD 11)

add_compile_options(-std=c++11 -O3 -Wall)

option(WITH_CROSS_COMPILE "cross compile" OFF)

if (WITH_CROSS_COMPILE)
    message("cross compile")
    set(CMAKE_CXX_COMPILER "aarch64-linux-gnu-g++")
    set(LIBRARY_OUTPUT_PATH ../../cross_compiled_lib)
    include_directories(/usr/local/lynxi/sdk/include/lyn_api/)
    include_directories(/usr/local/lynxi/include ../../../cpp ./util)
    add_definitions(-DLYNXI_PLUGIN=1)
else()
    set(CMAKE_CXX_COMPILER "g++")
    set(LIBRARY_OUTPUT_PATH ../../lib)
    include_directories(../../../cpp ./util)
endif()

add_library(ResNet50Plugin SHARED resnet50Lib.cpp ./util/drawTool.cpp)
