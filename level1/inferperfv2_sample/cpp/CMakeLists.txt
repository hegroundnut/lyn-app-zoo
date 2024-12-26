cmake_minimum_required(VERSION 3.5.1)
project(inferperfv2_sample)
MESSAGE(${CMAKE_HOST_SYSTEM_PROCESSOR})
set(CMAKE_CXX_STANDARD 11)

add_compile_options(-std=c++11 -g -Wall)
add_compile_options(-Wno-unused-variable -Wno-unused-function -Wno-reorder)

include_directories(${PROJECT_SOURCE_DIR}/../../../common/cpp)
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/../../../bin)

link_libraries(-lLYNCHIPSDKCLIENT -lLYNCHIPSDKCLIENTCOMM -lLYNSMICLIENTCOMM)

add_executable(inferperfv2_sample main.cpp)