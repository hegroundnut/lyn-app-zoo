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

将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`infer_image`

### 1.2 依赖

lynsdk、lyndriver

### 1.3 单示例编译

在本sample的cpp目录中执行

```bash
mkdir build && cd build && cmake .. && make
```

在lynappzoo/bin目录生成`infer_image`可执行文件

## 2. 运行

在bin目录下运行

```bash
./infer_image [OPTIONS]


OPTIONS:
  -h,     --help              Print this help message and exit 
  -i TEXT [../data/infer_image/]  
                              input jpeg file path 
  -m TEXT [../model/resnet50_b1_h224_w224_c3_iuint8_ofloat16_0000/Net_0]  
                              resnet50 model path 
  -p TEXT [../common/plugin/postprocess/cross_compiled_lib/libResNet50Plugin.so]  
                              resnet50 post process plugin path 
  -o TEXT [../data/]  
                              output path 
  -d TEXT [0]                 lynxi device id 0~N-1 (N is device count), eg.:0,1,2 
  -c UINT [1]                 process channel count 


cd bin/
./infer_image -i input -m modelPath -d deviceNum -p postpluginPath -o output -c channelCount
```

比如

``` bash
resent50:
./infer_image -i ../data/infer_image/ -m ../model/resnet50_b1_h224_w224_c3_iuint8_ofloat16_0000/Net_0/ -d 0 -p ../common/plugin/postprocess/cross_compiled_lib/libResNet50Plugin.so -c 1 -o ../data/
```

## 3. 测试结果

正确执行后，在输出文件路径下保存有输出结果。



