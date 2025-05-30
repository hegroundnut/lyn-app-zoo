# C++示例

## 目录

- [C++示例](#c示例)
  - [目录](#目录)
  - [1. 程序编译](#1-程序编译)
    - [1.1 整体编译](#11-整体编译)
    - [1.2 依赖](#12-依赖)
    - [1.3 单示例编译](#13-单示例编译)
  - [2. 运行](#2-运行)

## 1. 程序编译

### 1.1 整体编译

在LynAppZoo根目录下，执行

```bash
./build.sh
```

将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`stop_yolov5_video_sample`

### 1.2 依赖

opencv

### 1.3 单示例编译

在本sample的cpp目录中执行

```bash
mkdir build && cd build && cmake .. && make
```

在lynappzoo/bin目录生成`stop_yolov5_video_sample`可执行文件

## 2. 运行

在bin目录下运行

```bash
 ./stop_yolov5_video_sample [OPTIONS]


OPTIONS:
  -h,     --help              Print this help message and exit 
  -i TEXT [../data/stop_yolov5_video_sample/MOT16-09.mp4]  
                              input MP4 video file path 
  -m TEXT [../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_quant/Net_0]  
                              yolov5s model path 
  -p TEXT [../common/plugin/postprocess/cross_compiled_lib/libYolov5PostPlugin.so]  
                              yolov5s post process plugin path 
  -o TEXT [../common/plugin/osd/lib/libOsdPlugin.so]  
                              osd process plugin path 
  -d TEXT [0]                 lynxi device id 0~N-1 (N is device count), eg.:0,1,2 
  -c UINT [1]                 process channel count 
  -s INT [1]                  0: show test file directly, 1: save test result to be a file, 2: 
                              only apu + postProcess. 

cd bin/
./stop_yolov5_video_sample -i input -m modelPath -d deviceNum -p postpluginPath -o osdpluginPath  -s showType -c channelCount
```

比如

``` bash
./stop_yolov5_video_sample -i ../data/stop_yolov5_video_sample/MOT16-09.mp4 -m ../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_quant/Net_0 -d 0 -p ../common/plugin/postprocess/cross_compiled_lib/libYolov5PostPlugin.so -o ../common/plugin/osd/lib/libOsdPlugin.so -s 0 -c 1
```

运行后可直接显示视频，并且识别结果叠加在视频上。
```

中途停止功能：
showType>0 程序执行时,输入q再回车，即可停止。
showType=0 需在终端ctrl+c

## 3. 测试结果

正确执行后，在控制台上会打印如下类似的信息。

```bash
device0_channel0 frame rate is: 144
device0_channel0 frame rate is: 157
device0_channel0 frame rate is: 157
```

- showType=0，终端会弹窗展示检测结果。
- showType=1，264视频文件保存在输入视频路径目录中，控制台输入'q'可中途停止程序。
- showType=2，BoxInfo.json结果文件保存在输入视频路径目录中，控制台输入'q'可中途停止程序。
