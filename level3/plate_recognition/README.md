# plate_recognition

## 功能描述

本sample中，使用接口加载模型，读取视频进行解码，并将解码数据拷贝到device侧，然后使用SDK接口完成IPE处理，使用platedet检测到车牌位置和大小。依据车牌位置和大小，使用IPE提取车牌图像，使用提取到的车牌图像和carplat_cls模型，识别车牌号，并通过Plugin将最后的车牌检测和识别结果叠加到视频上。

## 模型列表
platedet_b1_h384_w640_c3_iuint8_ofloat16_quant_lyngor171
carplat_cls

## 数据准备
1 下载`lynxi网盘`的data下plate_recognition目录；
2 在工程根目录创建data目录，将下载的目录放到data目录下。
3 从网盘的model目录中下载模型列表里的模型zip压缩包；
4 在工程根目录创建model目录，将下载的模型压缩包解压到model目录下。

## 示例测试

- [C++例程](./cpp)
- [Python例程](./python)