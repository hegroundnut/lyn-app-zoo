# object_track_sample

## 功能描述

使用yolov5s检测物体，使用deepsort模型提取物体特征，并将检测物体和追踪结果叠加到视频上

## 模型列表
yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_quant
model_deepsort_12864_1150_b20

## 数据准备
1 下载`lynxi网盘`的data下object_track_sample目录；
2 在工程根目录创建data目录，将下载的目录放到data目录下。
3 从网盘的model目录中下载模型列表里的模型zip压缩包；
4 在工程根目录创建model目录，将下载的模型压缩包解压到model目录下。

## 示例测试

- [C++例程](./cpp)
- [Python例程](./python)