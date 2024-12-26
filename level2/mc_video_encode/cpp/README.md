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
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`mc_video_encode`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`mc_video_encode`可执行文件

## 2. 运行
在bin目录下运行
```bash
Usage: mc_video_encode [params] inputFile outputPath

        -?, -h, --help (value:true)
                print help information.
        -c, --channelCount (value:1)
                process channel count
        -d, --device_id (value:0)
                lynxi device id
        --height (value:1080)
                input yuv image height
        --isTest, -t (value:1)
                is Copy or not.
        --width (value:1920)
                input yuv image width

        inputFile (value:../data/1080p_30frms.yuv)
                input yuv file path
        outputPath (value:../data)
                output file path

cd bin/
./mc_video_encode ../data/1080p_30frms.yuv ../data/ --width=1920 --height=1080 -d=0 -c=2
```
参数说明：
```
input file 为输入YUV源文件
output path 为输出h264编码码流存放文件, 默认为：../data/
--width  为源yuv宽, 默认为：1920
--height 为源yuv高, 默认为：1080
-d --device id 默认值：0 选择运行在哪个device上
-c --channel 默认值：1 表示运行几路解码
-t --isTest 表示该示例是否进行client端到server端的数据拷贝, 默认为：1
```

## 3. 测试结果
yuv数据保存到用户指定的buf或文件中