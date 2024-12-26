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
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`face_lib_maker`和`face_recognition_with_image_sample`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`face_lib_maker`和`face_recognition_with_image_sample`可执行文件

## 2. 运行
1 准备生成人脸信息库的人脸图片集和人脸信息配置文件，人脸检测scrfd或retinaface模型和人脸特征w600k_mbf模型，测试图片等

2 在bin目录下运行人脸信息库录入程序
```bash
cd bin/
./face_lib_maker ../data/face_images ../data/face_config.json ../model/w600k_mbf_b1_h112_w112_c3_iuint8_ofloat16_0000/Net_0 0

参数说明:
Usage: face_lib_maker [params] face_image_path config_file model_path device_id

        -?, -h, --help (value:true)
                print help information.

        face_image_path (value:../data/face_images)
                input face image path
        config_file (value:../data/face_config.json)
                input face config file
        model_path (value:../model/w600k_mbf_b1_h112_w112_c3_iuint8_ofloat16_0000/Net_0)
                face feature model path
        device_id (value:0)
                lynxi device id
```

3 在bin目录下运行人脸识别测试程序（使用scrfd模型）
```bash
cd bin/
./face_recognition_with_image_sample ../data/test.jpeg ../output.jpeg

参数说明:
Usage: face_recognition_with_image_sample [params] input_image output_image device_id

        -?, -h, --help (value:true)
                print help information.
        --face_detect_model, --m1 (value:../model/scrfd_500m_b1_h640_w640_c3_iuint8_ofloat16_0000/Net_0)
                face detect model path
        --face_detect_post_plugin, -p (value:../common/plugin/postprocess/cross_compiled_lib/libScrfdPostPlugin.so)
                face detect post process plugin path
        --face_feature_model, --m2 (value:../model/w600k_mbf_b1_h112_w112_c3_iuint8_ofloat16_0000/Net_0)
                face detect model path
        --face_lib_config (value:../data/face_config.json)
                input face lib config file
        --osd_plugin (value:../common/plugin/osd/lib/libOsdPlugin.so)
                osd plugin path

        input_image (value:../data/test.jpeg)
                input jpeg file path
        output_image (value:../output.jpeg)
                output jpeg file path
        device_id (value:0)
                lynxi device id
```

该示例加载了scrfd人脸检测模型后处理插件(post_plugin,[详细介绍](../../../common/plugin/postprocess/face/scrfd_plugin.cpp))和osd插件(osd_plugin,[详细介绍](../../../common/plugin/osd))。

4 在bin目录下运行人脸识别测试程序（使用retinaface模型）
```bash
cd bin/
./face_recognition_with_image_sample ../data/test.jpeg ../output.jpeg --face_detect_model=../model/retinaface_mb.25_b1_h640_w640_c3_iuint8_ofloat16_0000/Net_0/ --face_detect_post_plugin=../common/plugin/postprocess/cross_compiled_lib/libRetinafacePostPlugin.so

```

该示例加载了retinaface人脸检测模型后处理插件(post_plugin,[详细介绍](../../../common/plugin/postprocess/face/retinaface_plugin.cpp))和osd插件(osd_plugin,[详细介绍](../../../common/plugin/osd))。

## 3. 测试结果
1 人脸信息库录入程序正确执行后，在控制台上会打印如下类似的信息。
```bash
store in face lib ...
store over
```

运行结束后得到输出人脸库bin文件(如data目录下的features.bin)

2 人脸识别测试程序正确执行后，在控制台上会打印如下类似的信息。
```bash
image decode
detect faces
get face features
match faces
25 is matched
save new image
process over
```

运行结束后得到输出JPEG文件(如output.jpeg)