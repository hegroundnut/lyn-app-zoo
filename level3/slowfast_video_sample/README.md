# slowfast_video_sample

## 功能描述

使用LynSDK接口，将输入MP4视频逐帧解码成NV12图像，然后缓存64帧数据，针对第32帧数据，经过ipe图像预处理后，使用KA200芯片进行yolov8 pose模型的推理，接着使用slowfast模型推理这64帧数据和一帧检测结果，最后将识别结果叠加到图像上，最后显示视频或者保存。

## 示例测试

- [Python例程](./python)