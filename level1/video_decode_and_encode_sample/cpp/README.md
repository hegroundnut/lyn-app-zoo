# C++示例

## 目录

- [C++示例](#c示例)
  - [目录](#目录)
  - [1. 程序编译](#1-程序编译)
    - [1.1 整体编译](#11-整体编译)
    - [1.2 单示例编译](#12-单示例编译)
  - [2. 运行](#2-运行)
  - [3. 测试结果](#3-测试结果)

## 1. 程序编译
### 1.1 整体编译
在LynAppZoo根目录下，执行
```bash
./build.sh
```
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`video_decode_and_encode_sample`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`video_decode_and_encode_sample`可执行文件

## 2. 运行
1 准备测试的视频文件(如data目录下的MOT16-09.mp4)

2 在bin目录下运行
```bash
cd bin/
./video_decode_and_encode_sample -i ../data/video_decode_and_encode_sample/MOT16-09.mp4 -o ../output.h264 -d 0 -c 500

参数说明:
./video_decode_and_encode_sample [OPTIONS]


OPTIONS:
  -h,     --help              Print this help message and exit 
  -i TEXT [../data/video_decode_and_encode_sample/MOT16-09.mp4]  
                              input MP4 video file path 
  -o TEXT [../output.h264]    output H.264 video file path 
  -d INT [0]                  lynxi device id 
  -c INT [500]                count of video encode frames
```

## 3. 测试结果
正确执行后，在控制台上会打印如下类似的信息。
```bash
frame num : 0
frame num : 1
frame num : 2
frame num : 3
frame num : 4
frame num : 5
frame num : 6
frame num : 7
frame num : 8
frame num : 9
frame num : 10
...

运行结束后得到输出视频文件(如output.h264)
```