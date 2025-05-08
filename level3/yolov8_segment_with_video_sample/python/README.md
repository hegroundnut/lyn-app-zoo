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

在本sample的python目录中执行

```bash
python3 main.py -m ../../../model/yolov8s-seg_b1_h640_w640_c3_iuint8_ofloat32_0000/Net_0 -p ../../../common/plugin/postprocess/lib/libYolov8SegmentPostPlugin.so -o ../../../common/plugin/osd-opencv/lib/libOsdPlugin.so -d 2 -s 1 -i ../../../data/MOT16-09.mp4
```

## 3. 测试结果
正确执行后会保存osd后的图像，并打印如下信息
```bash
channel 0_0, fps 20
channel 0_0, fps 20
channel 0_0, fps 20
channel 0_0, fps 20
channel 0_0, fps 20
channel 0_0, fps 20
```
- showType=0，终端会弹窗展示检测结果。
- showType=1，264视频文件保存在输入视频路径目录中。