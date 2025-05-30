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
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`face_recognition_with_video_sample`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`face_recognition_with_video_sample`可执行文件

## 2. 运行
1 将人脸图片集通过`人脸信息库录入`程序([详细说明](../face_recognition_with_image_sample/README.md))生成人脸信息库
```bash
cd bin/
./face_lib_maker -i ../data/face_recognition_with_video_sample/face_images -c ../data/face_recognition_with_video_sample/face_config.json -m ../model/w600k_mbf_b1_h112_w112_c3_iuint8_ofloat16_0000/Net_0 -d 0
```

2 准备测试的MP4文件(如data目录下的humans_5x.mp4)

3 在bin目录下运行（使用scrfd模型）
```bash
cd bin/
./face_recognition_with_video_sample -i ../data/face_recognition_with_video_sample/humans_5x.mp4 -c 1

或者使用以下命令：

./face_recognition_with_video_sample --json_config ../data/face_recognition_with_video_sample/scrfd_face_recognition_config.json
--json_config 为运行程序的配置文件，设置了该参数之后，其它参数将被忽略。建议input为在线流时，使用此方式运行本sample。

参数说明:
./face_recognition_with_video_sample [OPTIONS]


OPTIONS:
  -h,     --help              Print this help message and exit 
  -i TEXT [../data/face_recognition_with_video_sample/humans_5x.mp4]  
                              input MP4 video file path 
          --face_lib_config TEXT [../data/face_recognition_with_video_sample/face_config.json]  
                              input face lib config file 
  -d TEXT [0]                 test device number which can be 0~N-1 (N is device count). 
                              eg.:0,1,2 
  -c UINT [1]                 channel count 
          --m1, --face_detect_model TEXT [../model/scrfd_500m_b1_h640_w640_c3_iuint8_ofloat16_0000/Net_0]  
                              face detect model path 
  -p,     --face_detect_post_plugin TEXT [../common/plugin/postprocess/cross_compiled_lib/libScrfdPostPlugin.so]  
                              face detect post process plugin path 
          --m2, --face_feature_model TEXT [../model/w600k_mbf_b1_h112_w112_c3_iuint8_ofloat16_0000/Net_0]  
                              face detect model path 
          --osd_plugin TEXT [../common/plugin/osd/lib/libOsdPlugin.so]  
                              osd plugin path 
          --show_type INT [0]  
                              0: show test file directly, 1: save test result to be a file, 2: 
                              only save apu + postProcess 
          --print_stats INT [0]  
                              0: print frame rate only, 1: print more info 
          --json_config TEXT  json config path(eg: 
                              ../data/face_recognition_with_video_sample/scrfd_face_recognition_config.json).If set this param, 
                              other params will be ignored 
```

该示例加载了scrfd模型后处理插件(face_detect_post_plugin,[详细介绍](../../../common/plugin/postprocess/face/scrfd_plugin.cpp))和osd插件(osd_plugin,[详细介绍](../../../common/plugin/osd))。

4 在bin目录下运行（使用retinaface模型）
```bash
cd bin/
./face_recognition_with_video_sample --json_config ../data/face_recognition_with_video_sample/retinaface_face_recognition_config.json
--json_config 为运行程序的配置文件，设置了该参数之后，其它参数将被忽略。建议input为在线流时，使用此方式运行本sample。

或者

./face_recognition_with_video_sample --face_detect_model ../model/retinaface_mb.25_b1_h640_w640_c3_iuint8_ofloat16_0000/Net_0 --face_detect_post_plugin ../common/plugin/postprocess/cross_compiled_lib/libRetinafacePostPlugin.so
```

该示例加载了retinaface模型后处理插件(face_detect_post_plugin,[详细介绍](../../../common/plugin/postprocess/face/retinaface_plugin.cpp))和osd插件(osd_plugin,[详细介绍](../../../common/plugin/osd))。

## 3. 测试结果
正确执行后，`show_type`设置为0时弹出视频窗口查看叠加目标信息的视频，设置为1时在设置的输出路径或者默认的输入源路径生成H.264文件(如../data/device0_channel0.264)，设置为2时在输入源路径生成json文件(如../data/device0_channel0_BoxInfo.json)