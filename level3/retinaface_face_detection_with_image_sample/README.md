# retinaface_face_detection_with_image_sample

## 功能描述

该示例提供`图片输入输出的人脸检测`示例，使用`retinaface模型`进行人脸检测。

`图片输入输出的人脸检测`示例使用LynSDK接口，将输入JPG/PNG图片解码成NV12图像，经过ipe图像预处理后，使用KA200芯片进行`retinaface模型`的人脸检测推理，并将检测结果叠加到图像上，最后保存成JPG图片。

## 模型列表
retinaface_mb.25_b1_h640_w640_c3_iuint8_ofloat16_0000

## 数据准备
1 下载`lynxi网盘`的data下retinaface_face_detection_with_image_sample目录；
2 在工程根目录创建data目录，将下载的目录放到data目录下。
3 从网盘的model目录中下载模型列表里的模型zip压缩包；
4 在工程根目录创建model目录，将下载的模型压缩包解压到model目录下。

## 示例测试

- [C++例程](./cpp)
- [Python例程](./python)