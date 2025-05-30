# yolov3_detect_image_with_opencv

## 功能描述

使用LynSDK接口，将输入JPG/PNG图片解码成NV12图像，经过ipe图像预处理后，使用KA200芯片进行yolov3模型的目标检测推理，然后调用HOST的后处理动态库，并使用opencv将识别结果叠加到图像上，最后保存成JPG图片或用opencv展示。

## 模型列表
yolov3_b1_h608_w608_c3_iuint8_ofloat16_0000_quant

## 数据准备
1 下载`lynxi网盘`的data下yolov3_detect_image_with_opencv目录；
2 在工程根目录创建data目录，将下载的目录放到data目录下。
3 从网盘的model目录中下载模型列表里的模型zip压缩包；
4 在工程根目录创建model目录，将下载的模型压缩包解压到model目录下。

## 示例测试

- [C++例程](./cpp)