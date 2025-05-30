# infer_yolov5_image_sample

## 功能描述

使用 APU 通过 yolov5 模型推理图片数据，并将分类检测结果叠加到图片上。

## 模型列表
yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_x7_quant

## 数据准备
1 下载`lynxi网盘`的data下infer_yolov5_image_sample目录；
2 在工程根目录创建data目录，将下载的目录放到data目录下。
3 从网盘的model目录中下载模型列表里的模型zip压缩包；
4 在工程根目录创建model目录，将下载的模型压缩包解压到model目录下。

## 示例测试

- [Python例程](./python)
