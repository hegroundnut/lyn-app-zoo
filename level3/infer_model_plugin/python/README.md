# sample_model_plugin示例

## 目录

- [python示例](#python示例)
  - [目录](#目录)
  - [1. 功能描述](#1-功能描述)
  - [2. 原理介绍](#2-原理介绍)
  - [3. 说明](#3-说明)
  - [4. 运行](#4-运行)


## 功能描述
sample 演示如何使用 APU 完成一个推理分类任务,使用 yolov5和resent50 模型推理视频数据，并将分类检测结果叠加到视频上。

## 原理介绍
sample 演示如何使用 APU 完成一个推理任务，展示了yolov5和resent50的模型推理使用示例，通过指定参数，可以完成使用 yolov5 模型推理视频数据，
并将识别结果叠加到视频上的任务; 或者完成使用 resnet50 模型推理视频数据,并将分类结果叠加到视频上的任务。

原理介绍


## 说明
本 sample 需要输入视频数据和模型文件，视频在工程目录 `data/MOT16-09.mp4`。本 sample 需要使用 lyngor 编译器编译出来的 yolov5 模型，模型位于 `models/yolov5s/Net_0`。本 sample 需要编译好的 plugin 动态库，如何使用 Plugin 详见《LynARMPlugin开发指南》。

## 运行
使用命令：
```sh
 python3 main.py -m model_path -i input_path -p post_plugin -o osd_plugin -l label_file -d device_num -s show_type -c channel_num  -n class_name
 或者python3 infer_yolov5.py -j config_file
```
- model_path 为 yolov5 模型文件
- input_path 为输入视频文件或在线流地址
- post_plugin 为post插件路径
- osd_plugin 为osd插件路径
- label_file 为label文件路径
- device_num 表示该示例指定了哪块设备
- show_type 表示存储还是显示，0代表显示，1代表存储为文件, 2代表存储box的信息到文件
- channel_num 每块设备使用几条通道，仅在show_type为1的时候生效
- config_file json 配置文件，无需使用以上其他参数
- class_name 用户自定义的分类名称配置文件
- 在保存为文件（-s 1或者-s 2）时，文件的输出路径同视频的输入路径相同，并以input_path_{device_id}_{channel_id}的方式命名
比如
```
在线显示：
python3 ./main.py -i ../../../data/MOT16-09.mp4 -d 0 -p ../../../common/plugin/postprocess/cross_compiled_lib/libYolov5X7PostPlugin.so -o ../../../common/plugin/osd/lib/libOsdPlugin.so  -l ../../../common/plugin/postprocess/yolox/label/label.v5x7.json -m ../models/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_x7_quant/Net_0 -s 1 -c 2
存储为文件：
python3 ./main.py -i ../../../data/MOT16-09.mp4 -d 0 -p ../../../common/plugin/postprocess/cross_compiled_lib/libYolov5X7PostPlugin.so -o ../../../common/plugin/osd/lib/libOsdPlugin.so  -l ../../../common/plugin/postprocess/yolox/label/label.v5x7.json -m ../models/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_x7_quant/Net_0 -s 1 -c 1
保存推理的box信息到json文件：
python3 ./main.py -i ../../../data/MOT16-09.mp4 -d 0 -p ../../../common/plugin/postprocess/cross_compiled_lib/libYolov5X7PostPlugin.so -o ../../../common/plugin/osd/lib/libOsdPlugin.so  -l ../../../common/plugin/postprocess/yolox/label/label.v5x7.json -m ../models/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_x7_quant/Net_0 -s 2 -c 1
```
