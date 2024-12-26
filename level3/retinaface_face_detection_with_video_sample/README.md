# retinaface_face_detection_with_video_sample

## 功能描述

该示例提供`视频输入输出的人脸检测`示例，使用`retinaface模型`进行人脸检测。

`视频输入输出的人脸检测`示例使用LynSDK接口，将输入MP4视频逐帧解码成NV12图像，经过ipe图像预处理后，使用KA200芯片进行retinaface模型的人脸检测推理，并将检测结果叠加到图像上，最后显示视频或者保存。

## 示例测试

- [C++例程](./cpp)
- [Python例程](./python)