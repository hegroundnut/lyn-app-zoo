# add_time_stamp

## 功能描述

在视频检测流程基础上，增加时间戳功能，记录每一帧的解码时间(显示类型设置为2时)，到推理完成时获取该时间。

## 模型列表
yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_quant

## 数据准备
1 下载`lynxi网盘`的data下add_time_stamp目录；
2 在工程根目录创建data目录，将下载的目录放到data目录下。
3 从网盘的model目录中下载模型列表里的模型zip压缩包；
4 在工程根目录创建model目录，将下载的模型压缩包解压到model目录下。

## 示例测试

- [C++例程](./cpp)