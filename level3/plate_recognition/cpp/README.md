# C++示例

## 目录

* [1. 程序编译](#1-程序编译)
    * [1.1 整体编译](#11-整体编译)
    * [1.2 单示例编译](#12-单示例编译)
* [2. 运行](#2-运行)
* [3. 测试结果](#3-测试结果)

## 1. 程序编译
### 1.1 整体编译
在LynAppZoo根目录下，执行
```bash
./build.sh
```
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`carPlateRecognition`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`carPlateRecognition`可执行文件

## 2. 运行
在bin目录下运行
```bash
Usage: carPlateRecognition [params] input_video

        -?, -h, --help (value:true)
                print help information.
        -c, --channelCount (value:1)
                process channel count
        -d, --device_id (value:0)
                test device number which can be 0~N-1 (N is device count), eg.:0,1,2
        --detectModelPath, --m1 (value:../model/platedet_b1_h384_w640_c3_iuint8_ofloat16_quant_lyngor171/Net_0)
                detect model path
        --detectPostPlugPath, -p (value:../common/plugin/postprocess/cross_compiled_lib/libCarPlatePostPlugin.so)
                detect post process plugin path
        --m2, --ocrModelPath (value:../model/carplat_cls/Net_0)
                plate ocr model path
        -o, --osdPlugPath (value:../common/plugin/osd/lib/libOsdPlugin.so)
                osd plugin path
        -s, --showType (value:1)
                0: show test file directly, 1: save test result to be a file

        input_video (value:../data/carplate.mp4)
                input MP4 video file path

cd bin/
./carPlateRecognition ../data/carplate.mp4 --m1=../model/platedet_b1_h384_w640_c3_iuint8_ofloat16_quant_lyngor171/Net_0 --m2=../model/carplat_cls/Net_0 -d=0 -p=../common/plugin/postprocess/cross_compiled_lib/libCarPlatePostPlugin.so -o=../common/plugin/osd/lib/libOsdPlugin.so -s=1 -c=1
```
参数说明：
```
input file 为输入视频文件
--m1 --detectModelPath 为车牌检测模型文件
--m2 --ocrModelPath 为车牌号识别模型文件
-p --detectPostPlugPath  为车牌检测后处理插件路径
-d --device_id 默认值：0 选择运行在哪个device上
-s --showType 默认值：0 0表示在安装有opencv的环境中可直接显示视频(如果未安装opencv，则不会显示视频也不会保存文件), 1表示存储成文件
-c --channelCount 默认值：1 表示运行几路解码
```

## 3. 测试结果
运行后可直接显示视频，并且识别结果叠加在视频左上角。