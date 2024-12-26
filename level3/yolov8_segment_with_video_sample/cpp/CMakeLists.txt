cmake_minimum_required(VERSION 3.5.1)
project(yolov8s_segment_with_video_sample)
MESSAGE(${CMAKE_HOST_SYSTEM_PROCESSOR})
set(CMAKE_CXX_STANDARD 11)

add_compile_options(-std=c++11 -g -Wall)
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
    ../../../common/plugin/postprocess/segment
    ../../../common/plugin/osd-opencv
    ../../../common/plugin/osd-opencv/inc/osd)
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/../../../bin)

link_libraries(-lLYNCHIPSDKCLIENT -lLYNCHIPSDKCLIENTCOMM -lpthread -ldl)

add_executable(yolov8s_segment_with_video_sample main.cpp)
