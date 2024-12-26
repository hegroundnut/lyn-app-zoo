# plate_recognition

## 功能描述

本sample中，使用接口加载模型，读取视频进行解码，并将解码数据拷贝到device侧，然后使用SDK接口完成IPE处理，使用platedet检测到车牌位置和大小。依据车牌位置和大小，使用IPE提取车牌图像，使用提取到的车牌图像和carplat_cls模型，识别车牌号，并通过Plugin将最后的车牌检测和识别结果叠加到视频上。

## 示例测试

- [C++例程](./cpp)
- [Python例程](./python)