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
pip install -r ./requirements.txt
```

## 2. 运行

### 2.1 参数说明

```bash
usage: main.py [-h] [-m MODEL_PATH] [-i INPUT_PATH] [-p POST_PLUGIN] [-o OSD_PLUGIN] [-l LABEL_FILE] [-d DEVICE_ID] [-s SHOW_TYPE] [-c CHANNEL_NUM] [-j CONFIG_FILE]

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
  -l LABEL_FILE, --label_file LABEL_FILE
                        label file
  -d DEVICE_ID, --device_id DEVICE_ID
                        Comma-separated list of device ids, e.g., "0,1"
  -s SHOW_TYPE, --show_type SHOW_TYPE
                        show type
  -c CHANNEL_NUM, --channel_num CHANNEL_NUM
                        channel_num
  -j CONFIG_FILE, --config_file CONFIG_FILE
                        config path
```

在本sample的python目录中执行

```bash
python3 main.py -m ../../../model/yolov6m/Net_0 -i ../../../data/yolov6m_bytetrack_with_video_sample/MOT16-09.mp4 -p ../../../common/plugin/postprocess/cross_compiled_lib/libYolov5X7PostPlugin.so -o ../../../common/plugin/osd/lib/libOsdPlugin.so -l ../../../common/plugin/postprocess/yolox/label/label.v5.json -d 0 -c 1 -s 1

```

## 3. 测试结果

正确运行后，会打印如下信息

```bash
channel 0_0, fps 70 
channel 0_0, fps 71 
channel 0_0, fps 69 
channel 0_0, fps 70 
channel 0_0, fps 70 
channel 0_0, fps 70 
channel 0_0, fps 70
```

- SHOW_TYPE=2,会在INPUT_PATH目录下生成json结果文件
- SHOW_TYPE=1,会在INPUT_PATH目录下生成h264结果文件
- SHOW_TYPE=0,会在终端直接显示结果视频

