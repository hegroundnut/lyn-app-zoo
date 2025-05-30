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
         -i    input file, default: ../../../data/stop_decode_demo/MOT16-09.mp4
         -o    output path, eg: ./output/
         -n    output frame num, default 1,10 eg: num_min,num_max
         -d    device id, default 0
         -c    channel count, default 1
         -r    repeat count, default 1
         -h    show help
         -?    show help
```

在本sample的python目录中执行

```bash
mkdir ./out/
python3 main.py -o ./out/
```

停止功能：
  当输入为rtsp流时，在命令端输入任意字母，按回车，即可停止解码

## 3. 测试结果

正确运行后，会打印如下信息

```bash
Press 'Enter' key to exit: 

decode num  525 frame_rate  354.07  fps
```

./out/目录下会生成 dump_0_0001.yuv ~ dump_0_0010.yuv文件
