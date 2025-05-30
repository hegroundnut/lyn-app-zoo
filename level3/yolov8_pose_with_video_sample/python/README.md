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
注意：本实例只支持后处理so运行在设备侧

```bash
交叉编译后处理库
cd lynappzoo/common/plugin/postprocess
修改 build.sh 第三行 cmake .. -DWITH_CROSS_COMPILE=ON
执行 ./build.sh 编译完成后在./lib中

或者使用提供的 ./cross_compiled_lib/libYolov8PosePostPlugin.so
```

### 2.1 参数说明

```bash
usage: main.py [-h] [-m MODEL_PATH] [-i INPUT_PATH] [-p POST_PLUGIN] [-o OSD_PLUGIN] [-d DEVICE_ID] [-s SHOW_TYPE] [-c CHANNEL_NUM] [-j CONFIG_FILE]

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
  -j CONFIG_FILE, --config_file CONFIG_FILE
                        config path
```

在本sample的python目录中执行

```bash
python3 main.py -m ../../../model/yolov8s-pose_b1_h480_w640_c3_iuint8_ofloat16_0000/Net_0 -p ../../../common/plugin/postprocess/cross_compiled_lib/libYolov8PosePostPlugin.so -o ../../../common/plugin/osd-opencv/lib/libOsdPlugin.so -d 0 -s 1 -i ../../../data/yolov8_pose_with_video_sample/MOT16-09.mp4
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