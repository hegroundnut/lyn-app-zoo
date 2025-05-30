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
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`yolov8s_segment_with_video_sample`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`yolov8s_segment_with_video_sample`可执行文件

## 2. 运行

注意：本示例后处理so是host侧运行

1 准备测试的MP4文件(如data目录下的MOT16-09.mp4)

2 在bin目录下运行
```bash
cd bin/
./yolov8s_segment_with_video_sample -i ../data/yolov8_segment_with_video_sample/MOT16-09.mp4 -c 1 -d 0 -m ../model/yolov8s-seg_b1_h640_w640_c3_iuint8_ofloat32_0000/Net_0 -o ../common/plugin/osd-opencv/lib/libOsdPlugin.so -p ../common/plugin/postprocess/lib/libYolov8SegmentPostPlugin.so --print_stats 0 -s 0

参数说明:
./yolov8s_segment_with_video_sample [OPTIONS]


OPTIONS:
  -h,     --help              Print this help message and exit 
  -i,     --input_video TEXT [../data/yolov8_segment_with_video_sample/MOT16-09.mp4]  
                              input MP4 video file path 
  -d,     --device_id TEXT [0]  
                              test device number which can be 0~N-1 (N is device count). 
                              eg.:0,1,2 
  -c,     --channel_count UINT [1]  
                              channel count 
  -p,     --post_plugin TEXT [../common/plugin/postprocess/lib/libYolov8SegmentPostPlugin.so]  
                              yolov8s-seg post process plugin path 
  -m,     --yolov8s-seg_model TEXT [../model/yolov8s-seg_b1_h640_w640_c3_iuint8_ofloat32_0000/Net_0]  
                              yolov8s-seg model path 
  -o,     --osd_plugin TEXT [../common/plugin/osd-opencv/lib/libOsdPlugin.so]  
                              osd plugin path 
  -s,     --show_type INT [0]  
                              0: show test file directly, 1: save test result to be a file 
          --print_stats INT [0]  
                              0: print frame rate only, 1: print more info 
```

该示例加载了yolov8s-seg模型后处理插件(post_plugin,[详细介绍](../../../common/plugin/postprocess/segment))和osd插件(osd_plugin,[详细介绍](../../../common/plugin/osd-opencv))。

## 3. 测试结果
正确执行后，`show_type`设置为0时弹出视频窗口查看叠加目标信息的视频，设置为1时在设置的输出路径或者默认的输入源路径生成H.264文件(如../data/device0_channel0.264)