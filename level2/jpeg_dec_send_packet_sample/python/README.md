<!--
 * @Author: shaosong.hu@qq.com
 * @Date: 2024-04-17 17:02:12
 * @LastEditors: Do not edit
 * @LastEditTime: 2024-04-18 16:06:19
 * @FilePath: \lynappzoo\level1\jpeg_dec_send_packet\python\README.md
-->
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
         -i    input file, eg: ../../../data/jpeg_dec_send_packet_sample/test.jpeg
         -n    output frame num, default 1,10 eg: num_min,num_max
         -d    device id, default 0
         -c    channel count, default 1
         -r    repeat count, default 1
         -h    show help
         -?    show help
```

在本sample的python目录中执行

## 3. 测试结果
```bash
python3 main.py -i ../../../data/jpeg_dec_send_packet_sample/test.jpeg -r 200
```

正确运行后，会打印如下信息

```bash
self.__send_thread close
self.__recv_thread close
decode num  200 frame_rate  268.06  fps
```
