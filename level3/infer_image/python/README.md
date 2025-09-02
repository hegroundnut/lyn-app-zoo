# infer_image示例

## 目录

- [infer\_image示例](#infer_image示例)
  - [目录](#目录)
  - [功能描述](#功能描述)
  - [原理介绍](#原理介绍)
  - [说明](#说明)
  - [运行环境](#运行环境)
  - [运行](#运行)


## 功能描述
sample 演示如何使用 APU 完成一个推理分类任务,使用resent50 模型推理同一分辨率图像数据，并将分类检测结果叠加到图像上。

## 原理介绍
sample 演示如何使用 APU 完成一个推理任务，展示了resent50的模型推理使用示例，通过指定参数，可以完成完成使用 resnet50 模型推理图像数据,并将分类结果叠加到图像上的任务。

原理介绍


## 说明
本 sample 需要输入图像数据和模型文件，图像在工程目录 `data/infer_image/`。本 sample 需要使用 lyngor 编译器编译出来的 resent50 模型，模型位于 `model/resnet50_b1_h224_w224_c3_iuint8_ofloat16_0000/Net_0`。本 sample 需要编译好的 plugin 动态库，如何使用 Plugin 详见《LynARMPlugin开发指南》。


## 运行环境

安装pylynchipsdk，此处以python3.6和lynsdk1.17.0为例，具体请查看/usr/local/lynxi/sdk/pysdk/whl/下.whl文件。

```bash
pip install /usr/local/lynxi/sdk/pysdk/whl/pylynchipsdk-1.17.0-py36-none-linux_x86_64.whl
```


## 运行
使用命令：
```sh
 python3 main.py -m model_path -i input_path -p post_plugin -o output -d device_num  -c channel_num 
```
- model_path 为 resent50 模型文件
- input_path 为输入图像目录
- post_plugin 为post插件路径
- output  输出保存路径
- device_num 表示该示例指定了哪块设备
- channel_num 每块设备使用几条通道
- config_file json 配置文件，无需使用以上其他参数


```
resent50:
python3 ./main.py -i ../../../data/infer_image/ -d 0 -p ../../../common/plugin/postprocess/cross_compiled_lib/libResNet50Plugin.so -m ../../../model/resnet50_b1_h224_w224_c3_iuint8_ofloat16_0000/Net_0 -o ../../../data/ -c 1
```

