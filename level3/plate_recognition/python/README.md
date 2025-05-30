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
sage: main.py [-h] [-m1 MODEL_PATH] [-m2 ANOTHER_MODEL_PATH] [-i INPUT_PATH] [-p PLUGIN_PATH] [-d DEVICE_ID] [-s SHOW_TYPE] [-c CHANNEL_NUM] [-j CONFIG_FILE]

python3 ./main.py -i {rtsp_url or local file path} -d {device number} -p {plugin_path} -m1 {plate detect model path} -m2 {plate recognize model path} -s {show or save} -o {savepath} -c {channel num} python3 ./infer_yolov5.py -j {json path}

optional arguments:
  -h, --help            show this help message and exit
  -m1 MODEL_PATH, --model_path MODEL_PATH
                        model file path
  -m2 ANOTHER_MODEL_PATH, --another_model_path ANOTHER_MODEL_PATH
                        model file path
  -i INPUT_PATH, --input_path INPUT_PATH
                        input video path or stream url
  -p PLUGIN_PATH, --plugin_path PLUGIN_PATH
                        plugin path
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
python3 main.py -m1 ../../../model/platedet_b1_h384_w640_c3_iuint8_ofloat16_quant_lyngor171/Net_0 -m2 ../../../model/carplat_cls/Net_0 -i ../../../data/plate_recognition/carplate.mp4 -p ../../../common/plugin/postprocess/cross_compiled_lib/libCarPlatePostPlugin.so -o ../../../common/plugin/osd/lib/libOsdPlugin.so -d 0 -c 1 -s 1

```

## 3. 测试结果

正确运行后，会打印如下信息

```bash
channel 0_0, fps 51
channel 0_0, fps 87
channel 0_0, fps 88
channel 0_0, fps 120
channel 0_0, fps 122
channel 0_0, fps 100
```

- SHOW_TYPE=1,会在INPUT_PATH目录下生成h264结果文件
- SHOW_TYPE=0,会在终端直接显示结果视频

