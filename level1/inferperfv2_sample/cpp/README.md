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

将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`inferperfv2_sample`

### 1.2 单示例编译

在本sample的cpp目录中执行

```bash
mkdir build && cd build && cmake .. && make
```

在lynappzoo/bin目录生成`inferperfv2_sample`可执行文件

## 2. 运行

在bin目录下运行

```bash
./inferperfv2_sample [OPTIONS]


OPTIONS:
  -h,     --help              Print this help message and exit 
  -m TEXT REQUIRED            model path 
  -f INT REQUIRED             frame count 
  -i TEXT                     input MP4 video file path 
  -o TEXT                     output file path 
  -b INT [1]                  batch size 
  -d INT [0]                  lynxi device id. eg.:0 
  -w INT [0]                  width 
  -y INT [0]                  height 


cd bin/
./inferperfv2_sample -m ../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_quant/Net_0 -f 1000
```

## 3. 测试结果

正确执行后，在控制台上会打印如下类似的信息。

```bash
TK_Info: =========== execute 100 times start...
  start_time 2024-04-19 14:49:55:056430
    end_time 2024-04-19 14:49:55:562742
TK_Info: =========== execute 100 times end
TK_Info: FPS = 197.680542
TK_Info: chipid = 0 duration 0.505867s, FPS = 197
```
