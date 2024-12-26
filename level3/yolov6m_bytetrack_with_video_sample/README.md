# yolov6m_bytetrack_with_video_sample

## 功能描述

使用LynSDK接口，将输入MP4视频逐帧解码成NV12图像，经过ipe图像预处理后，使用KA200芯片进行yolov6m模型的目标检测推理，通过bytetrack算法进行多目标的跟踪，并将识别结果叠加到图像上，最后显示视频或者保存。

## 示例测试

- [C++例程](./cpp)
- [Python例程](./python)