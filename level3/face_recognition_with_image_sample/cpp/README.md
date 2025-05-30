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
./face_lib_maker -i ../data/face_recognition_with_image_sample/face_images -c ../data/face_recognition_with_image_sample/face_config.json -m ../model/w600k_mbf_b1_h112_w112_c3_iuint8_ofloat16_0000/Net_0 -d 0

参数说明:
./face_lib_maker [OPTIONS]


OPTIONS:
  -h,     --help              Print this help message and exit 
  -i,     --face_image_path TEXT [../data/face_recognition_with_image_sample/face_images]  
                              input face image path 
  -c,     --config_file TEXT [../data/face_recognition_with_image_sample/face_config.json]  
                              input face config file 
  -m,     --model_path TEXT [../model/w600k_mbf_b1_h112_w112_c3_iuint8_ofloat16_0000/Net_0]  
                              face feature model path 
  -d,     --device_id INT [0]  
                              lynxi device id 
```

3 在bin目录下运行人脸识别测试程序（使用scrfd模型）
```bash
cd bin/
./face_recognition_with_image_sample -i ../data/face_recognition_with_image_sample/test.jpeg -o ../output.jpeg

参数说明:
./face_recognition_with_image_sample [OPTIONS]


OPTIONS:
  -h,     --help              Print this help message and exit 
  -i TEXT [../data/face_recognition_with_image_sample/test.jpeg]  
                              input jpeg file path 
  -o TEXT [../output.jpeg]    output jpeg file path 
  -d INT [0]                  lynxi device id 
          --face_lib_config TEXT [../data/face_recognition_with_image_sample/face_config.json]  
                              input face lib config file 
          --m1, --face_detect_model TEXT [../model/scrfd_500m_b1_h640_w640_c3_iuint8_ofloat16_0000/Net_0]  
                              face detect model path 
  -p,     --face_detect_post_plugin TEXT [../common/plugin/postprocess/cross_compiled_lib/libScrfdPostPlugin.so]  
                              face detect post process plugin path 
          --m2, --face_feature_model TEXT [../model/w600k_mbf_b1_h112_w112_c3_iuint8_ofloat16_0000/Net_0]  
                              face detect model path 
          --osd_plugin TEXT [../common/plugin/osd/lib/libOsdPlugin.so]  
                              osd plugin path 
```

该示例加载了scrfd人脸检测模型后处理插件(post_plugin,[详细介绍](../../../common/plugin/postprocess/face/scrfd_plugin.cpp))和osd插件(osd_plugin,[详细介绍](../../../common/plugin/osd))。

4 在bin目录下运行人脸识别测试程序（使用retinaface模型）
```bash
cd bin/
./face_recognition_with_image_sample -i ../data/face_recognition_with_image_sample/test.jpeg -o ../output.jpeg --face_detect_model ../model/retinaface_mb.25_b1_h640_w640_c3_iuint8_ofloat16_0000/Net_0/ --face_detect_post_plugin ../common/plugin/postprocess/cross_compiled_lib/libRetinafacePostPlugin.so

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
12 is matched
save new image
process over
```

运行结束后得到输出JPEG文件(如output.jpeg)