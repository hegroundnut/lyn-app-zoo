# inferyolov5示例

## 目录

- [inferyolov5示例](#inferyolov5示例)
  - [目录](#目录)
  - [功能描述](#功能描述)
  - [原理介绍](#原理介绍)
  - [说明](#说明)
  - [运行（多进程）](#运行多进程)
  - [注意事项](#注意事项)

## 功能描述

sample 演示如何使用 APU 完成一个推理分类任务,使用 yolov5 模型推理视频数据，并将分类检测结果叠加到视频上。

## 原理介绍

本 sample 使用多进程，使用接口加载 yolov5 模型，读取视频进行解码，并将解码数据拷贝到 device 侧，然后使用 SDK 接口完成 IPE 处理、模型推理，并通过 plugin 对推理结果进行分类检测，并将最后的分类检测结果叠加到视频上。

## 说明

本 sample 需要 mnist 输入图像数据和模型文件，视频文件在工程目录 `data/multi_channel_infer_yolov5_sample/MOT16-09.mp4`。本 sample 需要使用 lyngor 编译器编译出来的 yolov5 模型，模型位于 `model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_x7_quant/Net_0`。本 sample 需要编译好的 plugin 动态库，如何使用 Plugin 详见《LynARMPlugin开发指南》。

## 运行（多进程）

使用命令：

```sh
 python3 main.py -m modelPath -v input -p pluginPath -o osdPlugin -l labelFile -d deviceNum -c channelNum


- modelPath 为 yolov5 模型文件
- input 为输入视频文件
- pluginPath 为post插件路径
- osdPlugin 为osd插件路径
- labelFile 为label文件路径
- deviceNum 表示该示例指定了几块设备
- channelNum 表示该示例指定了几路

比如
python3 main.py -m ../../../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_x7_quant/Net_0 -v ../../../data/multi_channel_infer_yolov5_sample/MOT16-09.mp4  -p ../../../common/plugin/postprocess/cross_compiled_lib/libYolov5X7PostPlugin.so -o ../../../common/plugin/osd/lib/libOsdPlugin.so -l ../../../common/plugin/postprocess/yolox/label/label.v5x7.json -d 2 -c 3
```

## 注意事项

  当遇到ERROR: lyn_create_context condition: 108007错误时，可能是-c参数设置超过15，请修改-c参数值小于等于15。108007错误码表示Context中进程打开数量超过限制，每个Context打开的进程最大数量是16个。