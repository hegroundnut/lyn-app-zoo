# C++示例

## 目录

- [C++示例](#c示例)
  - [目录](#目录)
  - [1. 程序编译](#1-程序编译)
    - [1.1 整体编译](#11-整体编译)
    - [1.2 依赖](#12-依赖)
    - [1.3 单示例编译](#13-单示例编译)
  - [2. 运行](#2-运行)
  - [3. 测试结果](#3-测试结果)

## 1. 程序编译

### 1.1 整体编译

在LynAppZoo根目录下，执行

```bash
./build.sh
```

将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`object_track_sample`

### 1.2 依赖

opencv

### 1.3 单示例编译

在本sample的cpp目录中执行

```bash
mkdir build && cd build && cmake .. && make
```

在lynappzoo/bin目录生成`object_track_sample`可执行文件

## 2. 运行

在bin目录下运行

```bash
./object_track_sample [OPTIONS] [input_video]


POSITIONALS:
  input_video TEXT            input MP4 video file path 

OPTIONS:
  -h,     --help              Print this help message and exit 
          --m1, --detectModelPath TEXT [../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_quant/Net_0]  
                              detect model path 
          --p1, --detectPostPlugPath TEXT [../common/plugin/postprocess/cross_compiled_lib/libYolov5PostPlugin.so]  
                              detect post process plugin path 
          --m2, --trackModelPath TEXT [../model/model_deepsort_12864_1150_b20/Net_0]  
                              track model path 
          --p2, --trackPostPlugPath TEXT [../common/plugin/postprocess/cross_compiled_lib/libDeepsortPlugin.so]  
                              track post process plugin path 
  -o,     --osdPlugPath TEXT [../common/plugin/osd/lib/libOsdPlugin.so]  
                              osd plugin path 
  -d,     --device_id TEXT [0]  
                              test device number which can be 0~N-1 (N is device count), 
                              eg.:0,1,2 
  -c,     --channelCount UINT [1]  
                              process channel count 
  -s,     --showType INT [1]  0: show test file directly, 1: save test result to be a file

cd bin/
./object_track_sample input_video --m1 detectModelPath --m2 deepsortModelPath -d deviceNum --p1 yoloPostpluginPath --p2 deepsortPostpluginPath -o osdpluginPath -s showType -c channelCount
```

比如

``` bash
./object_track_sample ../data/object_track_sample/cars_10s.mp4 --m1 ../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_quant/Net_0 --m2 ../model/model_deepsort_12864_1150_b20/Net_0 -d 0 --p1 ../common/plugin/postprocess/cross_compiled_lib/libYolov5PostPlugin.so --p2 ../common/plugin/postprocess/cross_compiled_lib/libDeepsortPlugin.so -o ../common/plugin/osd/lib/libOsdPlugin.so -s 1
```

运行后可将识别结果叠加在视频上并存储为h264文件。

## 3. 测试结果

- showType=0，终端会弹窗展示检测结果视频。
- showType=1，视频文件保存在输入视频路径目录中。
