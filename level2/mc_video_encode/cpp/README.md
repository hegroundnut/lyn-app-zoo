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
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`mc_video_encode`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`mc_video_encode`可执行文件

## 2. 运行
在bin目录下运行
```bash
./mc_video_encode [OPTIONS]


OPTIONS:
  -h,     --help              Print this help message and exit 
  -i TEXT [../data/mc_video_encode/1080p_30frms.yuv]  
                              input yuv file path 
  -o TEXT [../data/]          output file path 
  -w UINT [1920]              input yuv image width 
  -y UINT [1080]              input yuv image height 
  -d TEXT [0]                 lynxi device id 
  -c UINT [1]                 process channel count 

cd bin/
./mc_video_encode -i ../data/mc_video_encode/1080p_30frms.yuv -o ../data/ -w 1920 -y 1080 -d 0 -c 2
```
参数说明：
```
-i input file 为输入YUV源文件
-o output path 为输出h264编码码流存放文件, 默认为：../data/
-w width  为源yuv宽, 默认为：1920
-y height 为源yuv高, 默认为：1080
-d device id 默认值：0 选择运行在哪个device上
-c channel 默认值：1 表示运行几路解码
```

## 3. 测试结果
yuv数据保存到用户指定的buf或文件中