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

将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`decode_framerate`

### 1.2 单示例编译

在本sample的cpp目录中执行

```bash
mkdir build && cd build && cmake .. && make
```

在lynappzoo/bin目录生成`decode_framerate`可执行文件

## 2. 运行

在bin目录下运行

```bash
./decode_framerate [OPTIONS]


OPTIONS:
  -h,     --help              Print this help message and exit 
  -i TEXT [../data/decode_framerate/MOT16-09.mp4]  
                              input MP4 video file path 
  -o TEXT [../data/]          output file path 
  -n TEXT [1,10]              output frame num, eg: num_min,num_max 
  -d TEXT [0]                 lynxi device id 0~N-1 (N is device count), eg.:0,1,2 
  -c UINT [1]                 process channel count 
  -r UINT [1]                 repeat count 

cd bin/
mkdir ./out/
./decode_framerate -i ../data/decode_framerate/MOT16-09.mp4 -o ./out/ -d 0
```

## 3. 测试结果

正确执行后，在控制台上会打印如下类似的信息。

```bash
device0  channel_0../data/decode_framerate/MOT16-09.mp4 frame rate is: 300
```
