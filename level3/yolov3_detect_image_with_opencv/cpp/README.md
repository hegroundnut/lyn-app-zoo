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

将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`yolov3_detect_image_with_opencv`

### 1.2 单示例编译

在本sample的cpp目录中执行

```bash
mkdir build && cd build && cmake .. && make
```

在bin目录生成`yolov3_detect_image_with_opencv`可执行文件

## 2. 运行

1 准备测试的JPEG文件(如data目录下的test.jpeg)

2 在bin目录下运行

该示例加载了yolov3模型后处理插件(libYolov3PostPlugin.so运行在HOST上,需要使用非交叉编译方式编译。[详细介绍](../../../common/plugin/postprocess/README.md))。

```bash
cd bin/
./yolov3_detect_image_with_opencv zidane.jpg ./output.jpg 0 1 --post_plugin=../common/plugin/postprocess/lib/libYolov3PostPlugin.so --label_file=../common/plugin/postprocess/yolox/label/label.v3.json --osd_plugin=../common/plugin/osd/lib/libOsdPlugin.so --yolov3_model=yolov3/Net_0

参数说明:
Usage: yolov3_detect_image_with_opencv [params] input_image output_image device_id encode_flag

        -?, -h, --help (value:true)
                print help information.
        -l, --label_file (value:../common/plugin/postprocess/yolox/label/label.v3.json)
                yolov3 label path
        -m, --yolov3_model (value:../model/yolov3_b1_h608_w608_c3_iuint8_ofloat16_0000_quant/Net_0)
                yolov3 model path
        --osd_plugin (value:../common/plugin/osd/lib/libOsdPlugin.so)
                osd plugin path
        --post_plugin (value:../common/plugin/postprocess/lib/libYolov3PostPlugin.so)
                yolov3 post process plugin path

        input_image (value:../data/test.jpeg)
                input jpeg file path
        output_image (value:../output.jpeg)
                output jpeg file path
        device_id (value:0)
                lynxi device id
        encode_flag (value:1)
                0: show test picture directly with opencv, 1:save test result to be a picture file
```

## 3. 测试结果

-encode_flag=0 正确执行后，终端窗口展示结果图像
-encode_flag=1 正确执行后，得到输出JPEG文件(如output.jpeg)
