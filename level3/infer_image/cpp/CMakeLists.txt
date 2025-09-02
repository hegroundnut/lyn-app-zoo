cmake_minimum_required(VERSION 3.5.1)
project(infer_image)
MESSAGE(${CMAKE_HOST_SYSTEM_PROCESSOR})
set(CMAKE_CXX_STANDARD 11)
add_compile_options(-std=c++11 -g -Wall)
add_compile_options(-Wno-unused-variable -Wno-unused-function -Wno-reorder)

set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/../../../bin)
include_directories(../../../common/cpp
    ../../../common/plugin/postprocess/resnet50)



link_libraries(-lLYNCHIPSDKCLIENT -lLYNCHIPSDKCLIENTCOMM -lpthread)

add_executable(infer_image
    main.cpp 
)
