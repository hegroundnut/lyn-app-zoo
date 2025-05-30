# pp_ocr_sample

## 功能描述

图片上的文字识别

## 模型列表
paddleOCRv3_det_b1_h736_w1280_c3_iuint8_ofloat16_0000
paddleOCR_cls_b1_h48_w320_c3_iuint8_ofloat16_0000
paddleOCRv3_rec_b1_h48_w320_c3_iuint8_ofloat16_0000

## 数据准备
1 下载`lynxi网盘`的data下pp_ocr_sample目录；
2 在工程根目录创建data目录，将下载的目录放到data目录下。
3 从网盘的model目录中下载模型列表里的模型zip压缩包；
4 在工程根目录创建model目录，将下载的模型压缩包解压到model目录下。

## 示例测试

- [C++例程](./cpp)
- [Python例程](./python)