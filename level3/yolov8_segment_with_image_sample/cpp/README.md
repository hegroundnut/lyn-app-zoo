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
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`yolov8_segment_with_image_sample`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`yolov8_segment_with_image_sample`可执行文件

## 2. 运行

注意：本示例后处理so是host侧运行

1 准备测试的JPEG文件(如data目录下的test.jpeg)

2 在bin目录下运行
```bash
cd bin/
./yolov8_segment_with_image_sample ../data/yolov8_segment_with_image_sample/test.jpeg ../output.jpeg 0 -p ../common/plugin/postprocess/lib/libYolov8SegmentPostPlugin.so -m ../model/yolov8s-seg_b1_h640_w640_c3_iuint8_ofloat32_0000/Net_0 -o ../common/plugin/osd-opencv/lib/libOsdPlugin.so

参数说明:
./yolov8_segment_with_image_sample [OPTIONS] [input_image] [output_image] [device_id]


POSITIONALS:
  input_image TEXT [../data/yolov8_segment_with_image_sample/test.jpeg] 
                              input jpeg file path 
  output_image TEXT [../output.jpeg] 
                              output jpeg file path 
  device_id INT [0]           lynxi device id 

OPTIONS:
  -h,     --help              Print this help message and exit 
  -m,     --yolov8_model TEXT [../model/yolov8s-seg_b1_h640_w640_c3_iuint8_ofloat32_0000/Net_0]  
                              yolov8 model path 
  -p,     --post_plugin TEXT [../common/plugin/postprocess/lib/libYolov8SegmentPostPlugin.so]  
                              yolov8 post process plugin path 
  -o,     --osd_plugin TEXT [../common/plugin/osd-opencv/lib/libOsdPlugin.so]  
                              osd process plugin path 
```

该示例加载了yolov8s-seg模型后处理插件(post_plugin,[详细介绍](../../../common/plugin/postprocess/segment))和osd插件(osd_plugin,[详细介绍](../../../common/plugin/osd-opencv))。

## 3. 测试结果
正确执行后，得到输出JPEG文件(如output.jpeg)