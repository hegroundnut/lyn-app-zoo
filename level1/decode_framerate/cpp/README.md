# C++示例

## 目录

- [C++示例](#c示例)
  - [目录](#目录)
  - [1. 程序编译](#1-程序编译)
    - [1.1 整体编译](#11-整体编译)
    - [1.2 单示例编译](#12-单示例编译)
  - [2. 运行](#2-运行)
  - [3. 测试结果](#3-测试结果)

## 1. 程序编译

### 1.1 整体编译

在LynAppZoo根目录下，执行

```bash
./build.sh
```

将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`decode_framerate`

### 1.2 单示例编译

在本sample的cpp目录中执行

```bash
mkdir build && cd build && cmake .. && make
```

在lynappzoo/bin目录生成`decode_framerate`可执行文件

## 2. 运行

在bin目录下运行

```bash
Usage: decode_framerate [params] inputFile outputPath

        -?, -h, --help (value:true)
                print help information.
        -c, --channelCount (value:1)
                process channel count
        -d, --device_id (value:0)
                lynxi device id, eg.:0,1,2
        --frameNum, -n (value:1,10)
                output frame num, eg: num_min,num_max
        -r, --repeatCount (value:1)
                repeat count

        inputFile (value:../data/MOT16-09.mp4)
                input MP4 video file path
        outputPath (value:../data/)
                output file path

cd bin/
mkdir ./out/
./decode_framerate ../data/MOT16-09.mp4 ./out/ -d=0
```

## 3. 测试结果

正确执行后，在控制台上会打印如下类似的信息。

```bash
device0  channel_0../data/MOT16-09.mp4 frame rate is: 300
```
