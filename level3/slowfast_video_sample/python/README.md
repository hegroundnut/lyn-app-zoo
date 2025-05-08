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
usage: main.py [-h] [-i INPUT_VIDEO] [-d DEVICE_ID] [-c CHANNEL_NUM] [-m1 DETECT_MODEL] [--detect_post_plugin DETECT_POST_PLUGIN] [-m2 SLOWFAST_MODEL] [--osd_plugin OSD_PLUGIN]
               [-s SHOW_TYPE] [--config_file CONFIG_FILE]

参数帮助信息

optional arguments:
  -h, --help            show this help message and exit
  -i INPUT_VIDEO, --input_video INPUT_VIDEO
                        input MP4 video file path
  -d DEVICE_ID, --device_id DEVICE_ID
                        test device number which can be 0~N-1 (N is device count). eg.:0,1,2
  -c CHANNEL_NUM, --channel_num CHANNEL_NUM
                        channel count
  -m1 DETECT_MODEL, --detect_model DETECT_MODEL
                        detect model path
  --detect_post_plugin DETECT_POST_PLUGIN
                        detect post process plugin path
  -m2 SLOWFAST_MODEL, --slowfast_model SLOWFAST_MODEL
                        fslowfast model path
  --osd_plugin OSD_PLUGIN
                        osd plugin path
  -s SHOW_TYPE, --show_type SHOW_TYPE
                        0: show test file directly, 1: save test result to be a file, 2: only save apu + postProcess
  --config_file CONFIG_FILE
                        json config path(eg: ../../../data/config.json). If set this param, other params will be ignored
```

在本sample的python目录中执行

```bash
python3 main.py -i=../../../data/MOT16-09.mp4 -d=0 -m1=../../../model/yolov8s-pose_b1_h480_w640_c3_iuint8_ofloat16_0000/Net_0 --detect_post_plugin=../../../common/plugin/postprocess/cross_compiled_lib/libYolov8PosePostPlugin.so -m2=../../../model/model_slowfast_455256_pre_12100414/Net_0 --osd_plugin=../../../common/plugin/osd/lib/libOsdPlugin.so -s=1
```

## 3. 测试结果
正确执行后会保存osd后的图像，并打印如下信息
```bash
channel 0_0, fps 2 
channel 0_0, fps 1 
channel 0_0, fps 1 
channel 0_0, fps 1 
channel 0_0, fps 1 
channel 0_0, fps 1 
channel 0_0, fps 1
```
此处fps是64帧数据为一组，yolov8 pose只推理每组的第32帧，slowfast推理64帧