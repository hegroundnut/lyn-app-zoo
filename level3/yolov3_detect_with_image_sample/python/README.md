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

### 2.1 参数说明

```bash
usage: python3 main.py
         -i    image path, eg: ../../../../data/1.JPEG
         -p    plugin path, eg: ../../../common/plugin/postprocess/cross_compiled_lib/libYolov3PostPlugin.so
         -o    osd plugin path, eg: ../../../common/plugin/osd/lib/libOsdPlugin.so
         -l    label file path, eg: ../../../common/plugin/postprocess/yolox/label/label.v3.json
         -m    model path, eg: ../../../../../../../../xiang.li/data/project/lynappzoo/model/yolov3_b1_h608_w608_c3_iuint8_ofloat16_0000_quant/Net_0
         -d    device id, default 0
         -h    show help
         -?    show help
```

## 3. 测试结果
```bash
python3 main.py -i ../../../data/1.JPEG -p ../../../common/plugin/postprocess/cross_compiled_lib/libYolov3PostPlugin.so  -o ../../../common/plugin/osd/lib/libOsdPlugin.so -l ../../../common/plugin/postprocess/yolox/label/label.v3.json -m ../../../../../../../../xiang.li/data/project/lynappzoo/model/yolov3_b1_h608_w608_c3_iuint8_ofloat16_0000_quant/Net_0

正确运行后将识别结果叠加在图片上，并保存到 image path 同级目录的 [image name]_py_result.264 文件。