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
usage: main.py [-h] [-m1 MODEL_PATH] [-m2 ANOTHER_MODEL_PATH] [-i INPUT_PATH] [-p1 POST_PLUGIN_PATH1] [-p2 POST_PLUGIN_PATH2] [-o OSD_PLUGIN] [-l LABEL_FILE] [-d DEVICE_ID] [-s SHOW_TYPE]
               [-c CHANNEL_NUM] [-j CONFIG_FILE]

python3 ./main.py

optional arguments:
  -h, --help            show this help message and exit
  -m1 MODEL_PATH, --model_path MODEL_PATH
                        model file path
  -m2 ANOTHER_MODEL_PATH, --another_model_path ANOTHER_MODEL_PATH
                        model file path
  -i INPUT_PATH, --input_path INPUT_PATH
                        input video path or stream url
  -p1 POST_PLUGIN_PATH1, --post_plugin_path1 POST_PLUGIN_PATH1
                        post plugin path
  -p2 POST_PLUGIN_PATH2, --post_plugin_path2 POST_PLUGIN_PATH2
                        post plugin path
  -o OSD_PLUGIN, --osd_plugin OSD_PLUGIN
                        osd plugin path
  -l LABEL_FILE, --label_file LABEL_FILE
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
python3 main.py -i ../../../data/object_track_sample/cars_10s.mp4 -m1 ../../../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_quant/Net_0 -m2 ../../../model/model_deepsort_12864_1150_b20/Net_0 -p1 ../../../common/plugin/postprocess/cross_compiled_lib/libYolov5PostPlugin.so -p2 ../../../common/plugin/postprocess/cross_compiled_lib/libDeepsortPlugin.so -o ../../../common/plugin/osd/lib/libOsdPlugin.so -l ../../../common/plugin/postprocess/yolox/label/label.v5.json -d 0 -c 2 -s 1

```

## 3. 测试结果

正确运行后，会打印如下信息

```bash
channel 0_0, fps 37
channel 0_0, fps 42
channel 0_0, fps 41
channel 0_0, fps 41
channel 0_0, fps 41
channel 0_0, fps 42
channel 0_0, fps 41
```

- SHOW_TYPE=1,会在INPUT_PATH目录下生成h264结果文件
- SHOW_TYPE=0,会在终端直接显示结果视频

