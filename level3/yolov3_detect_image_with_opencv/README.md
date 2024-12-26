# yolov3_detect_image_with_opencv

## 功能描述

使用LynSDK接口，将输入JPG/PNG图片解码成NV12图像，经过ipe图像预处理后，使用KA200芯片进行yolov3模型的目标检测推理，然后调用HOST的后处理动态库，并使用opencv将识别结果叠加到图像上，最后保存成JPG图片或用opencv展示。

## 示例测试

- [C++例程](./cpp)