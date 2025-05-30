<!--
 * @Author: shaosong.hu@qq.com
 * @Date: 2024-04-17 17:02:12
 * @LastEditors: Do not edit
 * @LastEditTime: 2024-04-22 14:26:53
 * @FilePath: \lynappzoo\level1\jpeg_dec_send_packet\python\README.md
-->
# python示例

## 目录

- [python示例](#python示例)
  - [目录](#目录)
  - [1. 运行环境](#1-运行环境)
  - [2. 运行](#2-运行)
    - [2.1 参数说明](#21-参数说明)

## 1. 运行环境


```bash
/usr/local/lynxi/sdk/sdk-samples/models/yolov5s/Net_0
```

## 2. 运行

### 2.1 参数说明

```bash
usage: python3 main.py
         -m    model_path, eg: eg: ../../../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_x7_quant/Net_0
         -v    video_path, eg: ../../../data/mulchan_yolo5s_thread_sample/MOT16-09.mp4
         -p    post plugin_path, eg: ../../../common/plugin/postprocess/cross_compiled_lib/libYolov5X7PostPlugin.so
         -o    osd plugin_path, eg: ../../../common/plugin/osd/lib/libOsdPlugin.so
         -l    label_file, eg: ../../../common/plugin/postprocess/yolox/label/label.v5x7.json
         -d    device id, default 0
         -c    channel count, default 1
         -h    show help
         -?    show help
```

在本sample的python目录中执行

```bash
  python3 main.py -m ../../../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_x7_quant/Net_0 -v ../../../data/mulchan_yolo5s_thread_sample/MOT16-09.mp4  -p ../../../common/plugin/postprocess/cross_compiled_lib/libYolov5X7PostPlugin.so -o ../../../common/plugin/osd/lib/libOsdPlugin.so -l ../../../common/plugin/postprocess/yolox/label/label.v5x7.json -d 0 -c 3

- modelPath 为 yolov5 模型文件
- pluginPath 为插件路径
- videoPath 为输入视频文件
- deviceNum 表示该示例指定了几块设备
- channelNum 表示该示例指定了几路
```
