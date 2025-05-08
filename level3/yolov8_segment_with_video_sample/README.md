# yolov8s_segment_with_video_sample

## 功能描述

使用LynSDK接口，将输入MP4视频逐帧解码成NV12图像，经过ipe图像预处理后，使用KA200芯片进行yolov8s-seg模型的目标检测推理，并将识别结果叠加到图像上，最后显示视频或者保存。

## 示例测试

- [C++例程](./cpp)
- [Python例程](./python)

## 类别数说明
示例中模型和后处理类别数为80，如果使用的是非80类别的模型，需要修改后处理配置，lynappzoo/common/plugin/postprocess/segment/yolov8s_segment_plugin.cpp中的CLASS_NUM与default_segment_config