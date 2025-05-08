# yolov8s_pose_with_video_sample

## 功能描述

使用LynSDK接口，将输入MP4视频逐帧解码成NV12图像，经过ipe图像预处理后，使用KA200芯片进行yolov8 pose模型的推理，并将特征点结果叠加到图像上，最后显示视频或者保存。

## 示例测试

- [Python例程](./python)

## 说明
points数量:17