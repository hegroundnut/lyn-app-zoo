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
python3 main.py

optional arguments:
  -h, --help            show this help message and exit
  -m MODEL_PATH, --model_path MODEL_PATH
                        model file path
  -i INPUT_PATH, --input_path INPUT_PATH
                        input video path or stream url
  -p POST_PLUGIN, --post_plugin POST_PLUGIN
                        plugin path
  -o OSD_PLUGIN, --osd_plugin OSD_PLUGIN
                        plugin path
  -d DEVICE_ID, --device_id DEVICE_ID
                        Comma-separated list of device ids, e.g., "0,1"
  -s SHOW_TYPE, --show_type SHOW_TYPE
                        show type
  -c CHANNEL_NUM, --channel_num CHANNEL_NUM
                        channel_num
```

在本sample的python目录中执行

```bash
python3 main.py -m ../../../model/yolov8s-seg_b1_h640_w640_c3_iuint8_ofloat32_0000/Net_0 -p ../../../common/plugin/postprocess/lib/libYolov8SegmentPostPlugin.so -o ../../../common/plugin/osd-opencv/lib/libOsdPlugin.so -d 2 -s 1 -i ../../../data/yolov8_segment_with_video_sample/MOT16-09.mp4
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