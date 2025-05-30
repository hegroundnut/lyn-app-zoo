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
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`videoDecodeFFmpeg`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`videoDecodeFFmpeg`可执行文件

## 2. 运行
在bin目录下运行
```bash
./videoDecodeFFmpeg [OPTIONS]


OPTIONS:
  -h,     --help              Print this help message and exit 
  -i TEXT [../data/video_decode_ffmpeg/MOT16-09.mp4]  
                              input MP4 video file path 
  -o TEXT [../data/]          output file path 
  -n TEXT [1,10]              output frame num, eg: num_min,num_max 
  -d UINT [0]                 lynxi device id 
  -c UINT [1]                 process channel count 
  -r UINT [1]                 repeat count 

cd bin/
./videoDecodeFFmpeg -i ../data/video_decode_ffmpeg/MOT16-09.mp4 -o ../data -d 0
```
参数说明：
```
-i input file 输入文件
-o output path 输出文件路径，默认不输出
-n frameNum 默认值 ：1,10 表示输出第一帧到第10帧，num_min,num_max 中间用，隔开
-d device_id 默认值：0 选择运行在哪个device上
-c channelCount 默认值：1 表示运行几路解码
-r repeatCount 默认值：1 表示每路解码运行几遍
```

## 3. 测试结果
yuv数据保存到用户指定的buf或文件中