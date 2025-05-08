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
usage: main.py [-h] [-i INPUT_VIDEO] [-l FACE_LIB] [-d DEVICE_ID] [-c CHANNEL_NUM] [-m1 FACE_DETECT_MODEL] [--face_detect_post_plugin FACE_DETECT_POST_PLUGIN]
               [-m2 FACE_FEATURE_MODEL] [--osd_plugin OSD_PLUGIN] [-s SHOW_TYPE] [--print_stats PRINT_STATS] [--config_file CONFIG_FILE]

参数帮助信息

optional arguments:
  -h, --help            show this help message and exit
  -i INPUT_VIDEO, --input_video INPUT_VIDEO
                        input MP4 video file path
  -l FACE_LIB, --face_lib FACE_LIB
                        input face lib config file path
  -d DEVICE_ID, --device_id DEVICE_ID
                        test device number which can be 0~N-1 (N is device count). eg.:0,1,2
  -c CHANNEL_NUM, --channel_num CHANNEL_NUM
                        channel count
  -m1 FACE_DETECT_MODEL, --face_detect_model FACE_DETECT_MODEL
                        face detect model path
  --face_detect_post_plugin FACE_DETECT_POST_PLUGIN
                        face detect post process plugin path
  -m2 FACE_FEATURE_MODEL, --face_feature_model FACE_FEATURE_MODEL
                        face feature model path
  --osd_plugin OSD_PLUGIN
                        osd plugin path
  -s SHOW_TYPE, --show_type SHOW_TYPE
                        0: show test file directly, 1: save test result to be a file, 2: only save apu + postProcess
  --print_stats PRINT_STATS
                        0: print frame rate only, 1: print more info
  --config_file CONFIG_FILE
                        json config path(eg: ../../../data/scrfd_face_recognition_config.json). If set this param, other params will be ignored
```

在本sample的python目录中执行

```bash
python3 main.py -c=1 -s=1 -i ../../../data/humans_5x.mp4 -l ../../../data/face_config.json -m1 ../../../model/scrfd_500m_b1_h640_w640_c3_iuint8_ofloat16_0000/Net_0 --face_detect_post_plugin ../../../common/plugin/postprocess/cross_compiled_lib/libScrfdPostPlugin.so -m2 ../../../model/w600k_mbf_b1_h112_w112_c3_iuint8_ofloat16_0000/Net_0 --osd_plugin ../../../common/plugin/osd/lib/libOsdPlugin.so -s 1

```

## 3. 测试结果
正确执行后会保存osd后的图像，并打印如下信息
```bash
channel 0_0, fps 34 
channel 0_0, fps 32 
channel 0_0, fps 37 
channel 0_0, fps 61 
channel 0_0, fps 52 
channel 0_0, fps 45 
channel 0_0, fps 34 
channel 0_0, fps 32 
channel 0_0, fps 42 
channel 0_0, fps 61
```
