# python示例

## 目录

- [python示例](#python示例)
  - [目录](#目录)
  - [1. 运行环境](#1-运行环境)
  - [2. 运行](#2-运行)
    - [2.1 参数说明](#21-参数说明)
  - [3. 测试结果](#3-测试结果)

## 1. 运行环境

安装pylynchipsdk，此处以python3.6和lynsdk1.17.0为例，具体请查看/usr/local/lynxi/sdk/pysdk/whl/下.whl文件。

```bash
pip install /usr/local/lynxi/sdk/pysdk/whl/pylynchipsdk-1.17.0-py36-none-linux_x86_64.whl
```

## 2. 运行

### 2.1 参数说明

```bash
usage: main.py [-h] [--model model] [--post_plugin post_plugin] [--osd_plugin osd_plugin] [-l LABEL_FILE] input_image output_image device_id

yolov5s6

positional arguments:
  input_image           input jpeg file path
  output_image          output jpeg file path
  device_id             lynxi device id

optional arguments:
  -h, --help            show this help message and exit
  --model model         yolov5s6 model path
  --post_plugin post_plugin
                        post process plugin path
  --osd_plugin osd_plugin
                        osd plugin path
  -l LABEL_FILE, --label_file LABEL_FILE
                        label file
```

## 3. 测试结果
```bash
python3 main.py ../../../data/yolov5s6_detect_with_image_sample/test.jpeg ./out.jpeg 0 --post_plugin ../../../common/plugin/postprocess/cross_compiled_lib/libYolov5n6X7PostPlugin.so --model ../../../model/yolov5s6_b1_h1280_w1280_c3_iuint8_ofloat16_0000_x7_quant/Net_0 -l ../../../common/plugin/postprocess/yolox/label/label.v5x7.json --osd_plugin ../../../common/plugin/osd/lib/libOsdPlugin.so

正确运行后将识别结果叠加在图片上，并保存到output