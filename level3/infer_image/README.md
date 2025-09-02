# infer_image

## 功能描述

使用 APU 完成一个推理任务，展示了resent50的模型推理使用示例，通过指定参数，可以完成使用 resnet50 模型推理同一分辨率图像数据并将分类结果叠加到图像上的任务。

## 模型列表
resnet50_b1_h224_w224_c3_iuint8_ofloat16_0000(图像分类) 

## 数据准备
1 下载`lynxi网盘`的data下infer_image目录；
2 在工程根目录创建data目录，将下载的目录放到data目录下。
3 从网盘的model目录中下载模型列表里的模型zip压缩包；
4 在工程根目录创建model目录，将下载的模型压缩包解压到model目录下。

## 示例测试

- [C++例程](./cpp)
- [Python例程](./python)
