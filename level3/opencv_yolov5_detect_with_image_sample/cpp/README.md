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

将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`opencv_yolov5_detect_with_image_sample`

### 1.2 依赖

opencv

### 1.3 单示例编译

在本sample的cpp目录中执行

```bash
mkdir build && cd build && cmake .. && make
```

在lynappzoo/bin目录生成`opencv_yolov5_detect_with_image_sample`可执行文件

## 2. 运行

在bin目录下运行

```bash
./opencv_yolov5_detect_with_image_sample [OPTIONS] [inputFile]


POSITIONALS:
  inputFile TEXT [../data/opencv_yolov5_detect_with_image_sample/test.JPEG] 
                              input image file path 

OPTIONS:
  -h,     --help              Print this help message and exit 
  -m,     --modelPath TEXT [../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_quant/Net_0]  
                              yolov5s model path 
  -p,     --postPlugPath TEXT [../common/plugin/postprocess/cross_compiled_lib/libYolov5PostPlugin.so]  
                              yolov5s post process plugin path 
  -o,     --osdPlugPath TEXT [../common/plugin/osd/lib/libOsdPlugin.so]  
                              osd process plugin path 
  -d,     --device_id TEXT [0]  
                              test device number which can be 0~N-1 (N is device count), 
                              eg.:0,1,2 
  -c,     --channelCount UINT [1]  
                              process channel count 
  -s,     --showType INT [1]  0: show test file directly, 1: save test result to be a file  

cd bin/
./opencv_yolov5_detect_with_image_sample inputFile -m modelPath -d deviceNum -p postpluginPath -o osdpluginPath -s showType
```

比如

``` bash
./opencv_yolov5_detect_with_image_sample ../data/opencv_yolov5_detect_with_image_sample/test.JPEG -m ../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_quant/Net_0/ -d 0 -p ../common/plugin/postprocess/cross_compiled_lib/libYolov5PostPlugin.so -o ../common/plugin/osd/lib/libOsdPlugin.so -s 1
```

运行后可直接显示图片，并且识别结果叠加在图片上。

## 3. 测试结果

- showType=0，终端会弹窗展示检测结果图片。
- showType=1，图片文件保存在输入图片路径目录中。
