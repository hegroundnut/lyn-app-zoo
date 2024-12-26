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
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`retinaface_face_detection_with_image_sample`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`retinaface_face_detection_with_image_sample`可执行文件

## 2. 运行
1 在bin目录下运行人脸识别测试程序（retinaface）
```bash
cd bin/
./retinaface_face_detection_with_image_sample ../data/test.jpeg ../data/output.jpeg

参数说明:
Usage: retinaface_face_detection_with_image_sample [params] input_image output_image device_id

        -?, -h, --help (value:true)
                print help information.
        --face_detect_model, --m1 (value:../model/retinaface_mb.25_b1_h640_w640_c3_iuint8_ofloat16_0000/Net_0/)
                face detect model path
        --face_detect_post_plugin, -p (value:../common/plugin/postprocess/cross_compiled_lib/libRetinafacePostPlugin.so)
                face detect post process plugin path
        --osd_plugin (value:../common/plugin/osd/lib/libOsdPlugin.so)
                osd plugin path
        input_image (value:../data/test.jpeg)
                input jpeg file path
        output_image (value:../data/output.jpeg)
                output jpeg file path
        device_id (value:0)
                lynxi device id
```

该示例加载了retinaface人脸检测模型后处理插件(post_plugin,[详细介绍](../../../common/plugin/postprocess/face/retinaface_plugin.cpp))和osd插件(osd_plugin,[详细介绍](../../../common/plugin/osd))。

## 3. 测试结果
1 人脸识别测试程序正确执行后，在控制台上会打印如下类似的信息。
```bash
image decode
detect faces
save new image
process over
```

运行结束后得到输出JPEG文件(如output.jpeg)