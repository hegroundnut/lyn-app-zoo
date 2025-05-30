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

注意：本示例后处理so是host侧运行

### 2.1 参数说明
 
```bash
usage: main.py [-h] [--model model] [--post_plugin post_plugin] [--osd_plugin osd_plugin] input_image output_image device_id

yolov8 segment

positional arguments:
  input_image           input jpeg file path
  output_image          output jpeg file path
  device_id             lynxi device id

optional arguments:
  -h, --help            show this help message and exit
  --model model         yolov8 model path
  --post_plugin post_plugin
                        yolov8 seg post process plugin path
  --osd_plugin osd_plugin
                        osd plugin path
```

## 3. 测试结果
```bash
python3 main.py ../../../data/yolov8_segment_with_image_sample/test.jpeg ./o.jpeg 0 --post_plugin ../../../common/plugin/postprocess/lib/libYolov8SegmentPostPlugin.so --osd_plugin ../../../common/plugin/osd-opencv/lib/libOsdPlugin.so --model ../../../model/yolov8s-seg_b1_h640_w640_c3_iuint8_ofloat32_0000/Net_0

正确运行后将识别结果叠加在图片上，并保存