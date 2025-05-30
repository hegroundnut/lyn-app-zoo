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
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`lenet_classify_ipeapu_time`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`lenet_classify_ipeapu_time`可执行文件

## 2. 运行
在bin目录下运行
```bash
./lenet_classify_ipeapu_time [OPTIONS] [input_video]


POSITIONALS:
  input_video TEXT [../data/lenet_classify_ipeapu_time/Number.mp4] 
                              input MP4 video file path 

OPTIONS:
  -h,     --help              Print this help message and exit 
  -m,     --modelPath TEXT [../model/lenet/Net_0]  
                              lenet model path 
  -p,     --postPlugPath TEXT [../common/plugin/postprocess/cross_compiled_lib/libLenetPlugin.so]  
                              lenet post process plugin path 
  -d,     --device_id TEXT [0]  
                              test device number which can be 0~N-1 (N is device count), 
                              eg.:0,1,2 
  -c,     --channelCount INT [1]  
                              process channel count 
  -s,     --showType INT [1]  0: show test file directly, 1: save test result to be a file

cd bin/
./lenet_classify_ipeapu_time ../data/lenet_classify_ipeapu_time/Number.mp4 -m ../model/lenet/Net_0 -d 0 -p ../common/plugin/postprocess/cross_compiled_lib/libLenetPlugin.so -s 1 -c 1
```
参数说明：
```
input file 为输入视频文件
-m --modelPath 为lenet模型文件
-p --postPlugPath 为插件路径
-d --device_id 默认值：0 选择运行在哪个device上
-s --showType 默认值：0 0表示在安装有opencv的环境中可直接显示视频(如果未安装opencv，则不会显示视频也不会保存文件), 1表示存储成文件
-c --channelCount 默认值：1 表示运行几路解码
```

## 3. 测试结果
运行后可直接显示视频，并且识别结果叠加在视频左上角，终端会打印输出每帧视频的IPE和APU处理时间。