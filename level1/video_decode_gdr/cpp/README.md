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
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`videoDecodeGdr`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`videoDecodeGdr`可执行文件

## 2. 运行
在bin目录下运行
```bash
Usage: videoDecodeGdr [params] inputFile outputPath

        -?, -h, --help (value:true)
                print help information.
        -c, --channelCount (value:1)
                process channel count
        -d, --device_id (value:0)
                lynxi device id
        --frameNum, -n (value:1,10)
                output frame num, eg: num_min,num_max
        -r, --repeatCount (value:1)
                repeat count

        inputFile (value:../data/MOT16-09.mp4)
                input MP4 video file path
        outputPath (value:../data/)
                output file path

cd bin/
./videoDecodeGdr ../data/sharp0-move-qp31.h265 -d=0
```
参数说明：
```
input file 输入文件
output path 输出文件路径，默认不输出
-n --frameNum 默认值 ：1,10 表示输出第一帧到第10帧，num_min,num_max 中间用，隔开
-d --device_id 默认值：0 选择运行在哪个device上
-c --channelCount 默认值：1 表示运行几路解码
-r --repeatCount 默认值：1 表示每路解码运行几遍
```

## 3. 测试结果
运行正确后，在用户指定的文件夹中会保存指定帧解码后的yuv数据，每帧数据一个单独文件。