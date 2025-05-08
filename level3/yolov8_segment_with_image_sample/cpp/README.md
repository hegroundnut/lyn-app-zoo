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
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`yolov8_segment_with_image_sample`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`yolov8_segment_with_image_sample`可执行文件

## 2. 运行

注意：本示例后处理so是host侧运行

1 准备测试的JPEG文件(如data目录下的test.jpeg)

2 在bin目录下运行
```bash
cd bin/
./yolov8_segment_with_image_sample ../data/test.jpeg ../output.jpeg 0 --post_plugin=../common/plugin/postprocess/lib/libYolov8SegmentPostPlugin.so -yolov8seg_model=../model/yolov8s-seg_b1_h640_w640_c3_iuint8_ofloat32_0000/Net_0 --osd_plugin=../common/plugin/osd-opencv/lib/libOsdPlugin.so

参数说明:
Usage: yolov8_segment_with_image_sample [params] input_image output_image device_id

        -?, -h, --help (value:true)
                print help information.
        -m, --yolov8seg_model (value:../model/yolov8s-seg_b1_h640_w640_c3_iuint8_ofloat32_0000/Net_0)
                yolov8 seg model path
        --osd_plugin (value:../common/plugin/osd-opencv/lib/libOsdPlugin.so)
                osd plugin path
        --post_plugin (value:../common/plugin/postprocess/lib/libYolov8SegmentPostPlugin.so)
                yolov3 post process plugin path

        input_image (value:../data/test.jpeg)
                input jpeg file path
        output_image (value:../output.jpeg)
                output jpeg file path
        device_id (value:0)
                lynxi device id
```

该示例加载了yolov8s-seg模型后处理插件(post_plugin,[详细介绍](../../../common/plugin/postprocess/segment))和osd插件(osd_plugin,[详细介绍](../../../common/plugin/osd-opencv))。

## 3. 测试结果
正确执行后，得到输出JPEG文件(如output.jpeg)