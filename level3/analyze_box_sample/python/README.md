# python示例

## 目录

- [python示例](#python示例)
  - [目录](#目录)
  - [analyze\_box\_sample](#analyze_box_sample)
    - [功能描述](#功能描述)
    - [原理介绍](#原理介绍)
    - [说明](#说明)
    - [运行](#运行)

## analyze_box_sample

### 功能描述

sample 演示如何使用 APU 完成一个推理分类任务,使用 yolov5 模型推理视频数据，并将分类检测结果叠加到视频上。

### 原理介绍

本 sample 中，使用接口加载 yolov5 模型，读取视频进行解码，并将解码数据拷贝到 device 侧，然后使用 SDK 接口完成 IPE 处理、模型推理，并通过 plugin 对推理结果进行分类检测，并将最后的分类检测结果叠加到视频上。


### 说明

本 sample 需要 mnist 输入图像数据和模型文件，图片在工程目录 `data/MOT16-09.mp4`。本 sample 需要使用 lyngor 编译器编译出来的 yolov5 模型，模型位于 `model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_x7_quant/Net_0`。本 sample 需要编译好的 plugin 动态库，如何使用 Plugin 详见《LynARMPlugin开发指南》。

### 运行

使用命令：

```sh
usage: main.py [-h] [-m model_path] [-v video_path] [-p plugin_path] [-o osd_plugin] [-l LABEL_FILE] [-d DEVICE_ID]

sample for usage of infer module

optional arguments:
  -h, --help            show this help message and exit
  -m model_path, --model_path model_path
                        model path
  -v video_path, --video_path video_path
                        video file path
  -p plugin_path, --plugin_path plugin_path
                        post process plugin path
  -o osd_plugin, --osd_plugin osd_plugin
                        osd plugin path
  -l LABEL_FILE, --label_file LABEL_FILE
                        label file
  -d DEVICE_ID, --device_id DEVICE_ID
                        device_id
```

比如

```
python3 main.py -m ../../../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_x7_quant/Net_0 -v ../../../data/analyze_box_sample/humans_5x.mp4 -p  ../../../common/plugin/postprocess/cross_compiled_lib/libYolov5X7PostPlugin.so -o ../../../common/plugin/osd/lib/libOsdPlugin.so -l ../../../common/plugin/postprocess/yolox/label/label.v5x7.json -d 0
```

运行后将识别结果叠加在视频上，并保存文件到 ../../../data/MOT16-09_py_result.264。


添加功能：

1、将box数据拷贝到host侧

2、筛选前3个

3、筛选后的box拷贝到Device侧

4、画框
