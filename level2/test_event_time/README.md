# test_event_time

## 功能描述

通过event计算打印IPE、apu、后处理各个部分每帧执行时间。

## 模型列表
yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_quant

## 数据准备
1 下载`lynxi网盘`的data下test_event_time目录；
2 在工程根目录创建data目录，将下载的目录放到data目录下。
3 从网盘的model目录中下载模型列表里的模型zip压缩包；
4 在工程根目录创建model目录，将下载的模型压缩包解压到model目录下。

## 示例测试

- [C++例程](./cpp)