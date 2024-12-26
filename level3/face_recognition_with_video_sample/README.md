# face_recognition_with_video_sample

## 功能描述

该示例提供`视频输入输出的人脸识别`示例，使用`scrfd或retinaface模型`进行人脸检测，`w600k_mbf模型`进行人脸特征分析。

在运行人脸识别程序前，先要使用`人脸信息库录入`程序([详细说明](../face_recognition_with_image_sample/README.md))生成人脸信息库。

`视频输入输出的人脸识别`示例使用LynSDK接口，将输入MP4视频逐帧解码成NV12图像，经过ipe图像预处理后，使用KA200芯片进行scrfd或retinaface模型的人脸检测推理，再根据人脸检测结果进行w600k_mbf模型的人脸特征推理，并遍历人脸信息库进行匹配，并将匹配结果叠加到图像上，最后显示视频或者保存。

## 示例测试

- [C++例程](./cpp)
- [Python例程](./python)