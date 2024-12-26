cmake_minimum_required(VERSION 3.5.1)
project(yolov5s6_detect_with_video_sample)
MESSAGE(${CMAKE_HOST_SYSTEM_PROCESSOR})
set(CMAKE_CXX_STANDARD 11)

add_compile_options(-std=c++11 -Wall)
add_compile_options(-Wno-unused-variable -Wno-unused-function -Wno-reorder)

# opencv
find_package(PkgConfig REQUIRED)
pkg_check_modules(OPENCV opencv)
if(OPENCV_FOUND)
    include_directories(${OPENCV_INCLUDE_DIRS})
    link_directories(${OPENCV_LIBRARY_DIRS})
    link_libraries(${OPENCV_LIBRARIES})
    add_compile_options(${OPENCV_CFLAGS_OTHER})
    add_definitions(-DHAVE_OPENCV)
else(OPENCV_FOUND)
    pkg_check_modules(OPENCV4 opencv4)
    if(OPENCV4_FOUND)
        include_directories(${OPENCV4_INCLUDE_DIRS})
        link_directories(${OPENCV4_LIBRARY_DIRS})
        link_libraries(${OPENCV4_LIBRARIES})
        add_compile_options(${OPENCV4_CFLAGS_OTHER})
        add_definitions(-DHAVE_OPENCV)
    else(OPENCV4_FOUND)
        MESSAGE("Don't have opencv, You can install opencv!")
    endif(OPENCV4_FOUND)
endif(OPENCV_FOUND)

include_directories(../../../common/cpp
    ./ByteTrack/
    ../../../common/plugin/postprocess/yolox
    ../../../common/plugin/osd)

set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/../../../bin)

link_libraries(-lLYNCHIPSDKCLIENT -lLYNCHIPSDKCLIENTCOMM -lpthread -ldl)

find_package(Eigen3 3.3 REQUIRED NO_MODULE)
include_directories(${EIGEN3_INCLUDE_DIR})

file(GLOB BYTETRACK_SRCS ByteTrack/*.cpp)

add_executable(yolov6m_bytetrack_with_video_sample main.cpp ${BYTETRACK_SRCS})
target_link_libraries(yolov6m_bytetrack_with_video_sample PRIVATE Eigen3::Eigen)
