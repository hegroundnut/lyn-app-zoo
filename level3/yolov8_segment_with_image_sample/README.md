# yolov8_segment_with_image_sample

## 功能描述

使用LynSDK接口，将输入JPG/PNG图片解码成NV12图像，经过ipe图像预处理后，使用KA200芯片进行yolov8s-seg模型的目标检测推理，并将识别结果叠加到图像上，最后保存成JPG图片。

## 示例测试

- [C++例程](./cpp)
- [Python例程](./python)