# inferyolov5示例

## 目录

- [python示例](#python示例)
  - [目录](#目录)
  - [1. 功能描述](#1-功能描述)
  - [2. 原理介绍](#2-原理介绍)
  - [3. 说明](#3-说明)
  - [4. 运行](#4-运行)

## 功能描述

sample 演示如何使用 APU 完成一个推理分类任务,使用 yolov5 模型推理视频数据，并将分类检测结果叠加到视频上。

## 原理介绍

本 sample 使用多进程，使用接口加载 yolov5 模型，读取视频进行解码，并将解码数据拷贝到 device 侧，然后使用 SDK 接口完成 IPE 处理、模型推理，并通过 plugin 对推理结果进行分类检测，并将最后的分类检测结果叠加到视频上。

## 说明

本 sample 需要 mnist 输入图像数据和模型文件，图片在工程目录 `data/MOT16-09.mp4`。本 sample 需要使用 lyngor 编译器编译出来的 yolov5 模型，模型位于 `models/yolov5s/Net_0`。本 sample 需要编译好的 plugin 动态库，如何使用 Plugin 详见《LynARMPlugin开发指南》。

## 运行（多进程）

使用命令：

```sh
 python3 main.py -m modelPath -v input -p pluginPath -o osdPlugin -l labelFile -d deviceNum -c channelNum
```

- modelPath 为 yolov5 模型文件
- input 为输入视频文件
- pluginPath 为post插件路径
- osdPlugin 为osd插件路径
- labelFile 为label文件路径
- deviceNum 表示该示例指定了几块设备
- channelNum 表示该示例指定了几路

比如

```
python3 main.py -m /usr/local/lynxi/sdk/sdk-samples/models/yolov5s/Net_0 -v ../../../data/MOT16-09.mp4  -p ../../../common/plugin/postprocess/cross_compiled_lib/libYolov5X7PostPlugin.so -o ../../../common/plugin/osd/lib/libOsdPlugin.so -l ../../../common/plugin/postprocess/yolox/label/label.v5x7.json -d 2 -c 3
```
