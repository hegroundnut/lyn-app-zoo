# C++示例

## 目录

- [C++示例](#c示例)
  - [目录](#目录)
  - [1. 程序编译](#1-程序编译)
    - [1.1 整体编译](#11-整体编译)
    - [1.2 依赖](#12-依赖)
    - [1.3 单示例编译](#13-单示例编译)
  - [2. 运行](#2-运行)
  - [3. 测试结果](#3-测试结果)

## 1. 程序编译

### 1.1 整体编译

在LynAppZoo根目录下，执行

```bash
./build.sh
```

将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`add_time_stamp`

### 1.2 依赖

opencv

### 1.3 单示例编译

在本sample的cpp目录中执行

```bash
mkdir build && cd build && cmake .. && make
```

在lynappzoo/bin目录生成`add_time_stamp`可执行文件

## 2. 运行

在bin目录下运行

```bash
Usage: add_time_stamp [params] input_video

        -?, -h, --help (value:true)
                print help information.
        -c, --channelCount (value:1)
                process channel count
        -d, --device_id (value:0)
                lynxi device id
        -j, --jsonPath
                json config path.If set this param, other params will be ignored!
        -m, --modelPath (value:../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_quant/Net_0)
                yolov5s model path
        -o, --osdPlugPath (value:../common/plugin/osd/lib/libOsdPlugin.so)
                osd process plugin path
        -p, --postPlugPath (value:../common/plugin/postprocess/cross_compiled_lib/libYolov5PostPlugin.so)
                yolov5s post process plugin path
        -s, --showType (value:1)
                0: show test file directly, 1: save test result to be a file, 2: only apu + postProcess.

        input_video (value:../data/MOT16-09.mp4)
                input MP4 video file path

cd bin/
./add_time_stamp -m=modelPath -i=input -d=deviceNum -p=pluginPath -s=showType -c=channelCount
```

- modelPath 为 yolov5 模型文件
- input 为输入视频文件
- deviceNum 表示该示例指定了哪块设备，可指定多块设备，中间使用 `,` 分割
- pluginPath 为插件路径(使用plugin/sdk目录下的插件)
- showType 0 表示在安装有opencv的环境中可直接显示视频(如果未安装opencv，则不会显示视频也不会保存文件), 1 表示存储成文件, 2 表示只进行 APU 推理，并将推理结果保存到 json 文件中
- channelCount 为单独一个设备的处理通道数(如指定了 3 块设备，并指定通道数为 2，则总共有 6 路通道同时处理)

比如
```
./add_time_stamp -m=../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_quant/Net_0 -i=../data/MOT16-09.mp4 -d=0,1 -p=../common/plugin/postprocess/cross_compiled_lib/libYolov5PostPlugin.so -s=0 -c=1
```
运行后可直接显示视频，并且识别结果叠加在视频上。

或者使用以下命令：
```sh
./add_time_stamp -j=jsonPath
```
- jsonPath 为运行程序的配置文件，设置了该参数之后，其它参数将被忽略。建议input为在线流时，使用此方式运行本sample。

比如
```
./add_time_stamp -j=../data/yolov5-config.json
```

## 3. 测试结果

正确执行后，在控制台上会打印如下类似的信息。

```bash
device0_channel0 frame rate is: 144
device0_channel0 frame rate is: 157
device0_channel0 frame rate is: 157
```

- showType=0，终端会弹窗展示检测结果。
- showType=1，264视频文件保存在输入视频路径目录中。
- showType=2，BoxInfo.json结果文件保存在输入视频路径目录中。
