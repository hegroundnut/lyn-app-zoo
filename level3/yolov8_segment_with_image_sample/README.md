# yolov8_segment_with_image_sample

## 功能描述

使用LynSDK接口，将输入JPG/PNG图片解码成NV12图像，经过ipe图像预处理后，使用KA200芯片进行yolov8s-seg模型的目标检测推理，并将识别结果叠加到图像上，最后保存成JPG图片。图片分辨率不超过3840×2160，在原图叠加，否则等比缩放到3840×2160以内，在缩放图上叠加。

## 模型列表
yolov8s-seg_b1_h640_w640_c3_iuint8_ofloat32_0000

## 数据准备
1 下载`lynxi网盘`的data下yolov8_segment_with_image_sample目录；
2 在工程根目录创建data目录，将下载的目录放到data目录下。
3 从网盘的model目录中下载模型列表里的模型zip压缩包；
4 在工程根目录创建model目录，将下载的模型压缩包解压到model目录下。
5 编译yolov8s-seg模型后处理插件(post_plugin,[详细介绍](../../common/plugin/postprocess/segment))

## 示例测试

- [C++例程](./cpp)
- [Python例程](./python)

## 类别数说明
示例中模型和后处理类别数为80，如果使用的是非80类别的模型，需要修改后处理配置，lynappzoo/common/plugin/postprocess/segment/yolov8s_segment_plugin.cpp中的CLASS_NUM与default_segment_config