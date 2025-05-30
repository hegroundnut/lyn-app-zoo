# python示例

## 目录

- [python示例](#python示例)
  - [目录](#目录)
  - [1. 运行环境](#1-运行环境)
  - [2. 运行](#2-运行)
    - [2.1 参数说明](#21-参数说明)
  - [3. 测试结果](#3-测试结果)

## 1. 运行环境

安装pylynchipsdk，此处以python3.9和lynsdk1.17.1为例，具体请查看/usr/local/lynxi/sdk/pysdk/whl/下.whl文件。

```bash
pip install /usr/local/lynxi/sdk/pysdk/whl/pylynchipsdk-1.17.1-py39-none-linux_x86_64.whl
```

## 2. 运行

### 2.1 参数说明

```bash
usage: main.py [-h] [--ocr_detect_model ocr_detect_model] [--ocr_detect_post_plugin ocr_detect_post_plugin] [--ocr_recog_model ocr_recog_model] [--ocr_cls_model ocr_cls_model]
               [--osd_plugin osd_plugin]
               input_image output_image device_id

OCR Detection and Recognition

positional arguments:
  input_image           input jpeg file path
  output_image          output jpeg file path
  device_id             lynxi device id

optional arguments:
  -h, --help            show this help message and exit
  -m1, --ocr_detect_model ocr_detect_model
                        ocr detect model path
  -p, --ocr_detect_post_plugin ocr_detect_post_plugin
                        ocr detect post process plugin path
  -m2, --ocr_recog_model ocr_recog_model
                        ocr recog model path
  -m3, --ocr_cls_model ocr_cls_model
                        ocr cls model path
  -o, --osd_plugin osd_plugin
                        osd plugin path
  -k, --keys_file_path keys_file_path
                        ppocr keys file path
```

在本sample的python目录中执行

```bash
python3 main.py ../../../data/pp_ocr_sample/ocr_sample.jpeg ../../../data/pp_ocr_sample/output_ocr.jpeg 0 -m1 ../../../model/paddleOCRv3_det_b1_h736_w1280_c3_iuint8_ofloat16_0000/Net_0/ -p ../../../common/plugin/postprocess/cross_compiled_lib/libPPOcrDetectPlugin.so -m2 ../../../model/paddleOCRv3_rec_b1_h48_w320_c3_iuint8_ofloat16_0000/Net_0 -m3 ../../../model/paddleOCR_cls_b1_h48_w320_c3_iuint8_ofloat16_0000/Net_0 -o ../../../common/plugin/osd/lib/libOsdPlugin.so -k ../../../data/pp_ocr_sample/ppocr_keys_v1.txt

```

## 3. 测试结果

正确运行后，会打印如下信息，并保存结果图片

```bash
image decode
detect ocr
osd
save new image
process over
```