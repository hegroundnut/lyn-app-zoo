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
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`yolov3_detect_with_image_sample`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`yolov3_detect_with_image_sample`可执行文件

## 2. 运行
1 准备测试的JPEG文件(如data目录下的test.jpeg)

2 在bin目录下运行
```bash
cd bin/
./yolov3_detect_with_image_sample ../data/yolov3_detect_with_image_sample/test.jpeg ../output.jpeg 0 -p ../common/plugin/postprocess/cross_compiled_lib/libYolov3PostPlugin.so -t 1

-t,--plugin_type 设置为0时，需要先使用非交叉编译方式编译后处理库，-p参数对应传入编译出的后处理库路径。编译后处理库[详细介绍](../../../common/plugin/postprocess/README.md)

参数说明:
./yolov3_detect_with_image_sample [OPTIONS] [input_image] [output_image] [device_id]


POSITIONALS:
  input_image TEXT [../data/yolov3_detect_with_image_sample/test.jpeg] 
                              input jpeg file path 
  output_image TEXT [../output.jpeg] 
                              output jpeg file path 
  device_id INT [0]           lynxi device id 

OPTIONS:
  -h,     --help              Print this help message and exit 
  -p,     --post_plugin TEXT [../common/plugin/postprocess/lib/libYolov3PostPlugin.so]  
                              yolov3 post process plugin path 
  -t,     --plugin_type INT [1]  
                              post process plugin compile type, 0: not cross compile, 1: cross 
                              compile 
  -m,     --yolov3_model TEXT [../model/yolov3_b1_h608_w608_c3_iuint8_ofloat16_0000_quant/Net_0]  
                              yolov3 model path 
  -l,     --label_file TEXT [../common/plugin/postprocess/yolox/label/label.v3.json]  
                              yolov3 label path 
  -o,     --osd_plugin TEXT [../common/plugin/osd/lib/libOsdPlugin.so]  
                              osd plugin path 
```

该示例加载了yolov3模型后处理插件(post_plugin,[详细介绍](../../../common/plugin/postprocess/yolox))和osd插件(osd_plugin,[详细介绍](../../../common/plugin/osd))。

## 3. 测试结果
正确执行后，得到输出JPEG文件(如output.jpeg)