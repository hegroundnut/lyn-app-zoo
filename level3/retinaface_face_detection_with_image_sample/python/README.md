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
usage: main.py [-h] [--face_detect_model face_detect_model] [--face_detect_post_plugin face_detect_post_plugin] [--osd_plugin osd_plugin] input_image output_image device_id

Face Detection and Recognition

positional arguments:
  input_image           input jpeg file path
  output_image          output jpeg file path
  device_id             lynxi device id

optional arguments:
  -h, --help            show this help message and exit
  --face_detect_model face_detect_model
                        face detect model path
  --face_detect_post_plugin face_detect_post_plugin
                        face detect post process plugin path
  --osd_plugin osd_plugin
                        osd plugin path
```

在本sample的python目录中执行

```bash

python3 main.py ../../../data/retinaface_face_detection_with_image_sample/test.jpeg ./output.jpeg 0

```

## 3. 测试结果

正确执行后会保存osd后的图像，并打印如下信息
```bash
image decode
detect faces
save new image
process over
```