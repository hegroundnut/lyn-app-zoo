# slowfast_video_sample

## 功能描述

使用LynSDK接口，将输入MP4视频逐帧解码成NV12图像，然后缓存64帧数据，针对第32帧数据，经过ipe图像预处理后，使用KA200芯片进行yolov8 pose模型的推理，接着使用slowfast模型推理这64帧数据和一帧检测结果，最后将识别结果叠加到图像上，最后显示视频或者保存。

## 模型列表
yolov8s-pose_b1_h480_w640_c3_iuint8_ofloat16_0000
model_slowfast_455256_pre_12100414

## 数据准备
1 下载`lynxi网盘`的data下slowfast_video_sample目录；
2 在工程根目录创建data目录，将下载的目录放到data目录下。
3 从网盘的model目录中下载模型列表里的模型zip压缩包；
4 在工程根目录创建model目录，将下载的模型压缩包解压到model目录下。

## 示例测试

- [Python例程](./python)