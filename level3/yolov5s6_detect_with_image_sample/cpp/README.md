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
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`yolov5s6_detect_with_image_sample`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`yolov5s6_detect_with_image_sample`可执行文件

## 2. 运行
1 准备测试的JPEG文件(如data目录下的test.jpeg)

2 在bin目录下运行
```bash
cd bin/
./yolov5s6_detect_with_image_sample ../data/yolov5s6_detect_with_image_sample/test.jpeg ../output.jpeg 0 --post_plugin ../common/plugin/postprocess/cross_compiled_lib/libYolov5n6X7PostPlugin.so --plugin_type 1

参数说明:
./yolov5s6_detect_with_image_sample [OPTIONS] [input_image] [output_image] [device_id]


POSITIONALS:
  input_image TEXT [../data/yolov5s6_detect_with_image_sample/test.jpeg] 
                              input jpeg file path 
  output_image TEXT [../output.jpeg] 
                              output jpeg file path 
  device_id INT [0]           lynxi device id 

OPTIONS:
  -h,     --help              Print this help message and exit 
  -p,     --post_plugin TEXT [../common/plugin/postprocess/cross_compiled_lib/libYolov5n6X7PostPlugin.so]  
                              yolov5s6 post process plugin path 
  -t,     --plugin_type INT [1]  
                              post process plugin compile type, 0: not cross compile, 1: cross 
                              compile 
  -m,     --yolov5s6_model TEXT [../model/yolov5s6_b1_h1280_w1280_c3_iuint8_ofloat16_0000_x7_quant/Net_0]  
                              yolov5s6 model path 
  -l,     --label_file TEXT [../common/plugin/postprocess/yolox/label/label.v5x7.json]  
                              yolov5s6 label path 
  -o,     --osd_plugin TEXT [../common/plugin/osd/lib/libOsdPlugin.so]  
                              osd plugin path 
```

该示例加载了yolov5s6模型后处理插件(post_plugin,[详细介绍](../../../common/plugin/postprocess/yolox))和osd插件(osd_plugin,[详细介绍](../../../common/plugin/osd))。

## 3. 测试结果
正确执行后，得到输出JPEG文件(如output.jpeg)