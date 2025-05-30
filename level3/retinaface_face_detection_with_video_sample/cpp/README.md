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
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`retinaface_face_detection_with_video_sample`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`retinaface_face_detection_with_video_sample`可执行文件

## 2. 运行
1 准备测试的MP4文件(如data目录下的MOT16-09.mp4)

2 在bin目录下运行（retinaface模型）
```bash
cd bin/
./retinaface_face_detection_with_video_sample -i ../data/retinaface_face_detection_with_video_sample/humans_5x.mp4 -c 1

或者使用以下命令：

./retinaface_face_detection_with_video_sample -j ../data/retinaface_face_detection_with_video_sample/retinaface_face_detection_config.json
-j,--json_config 为运行程序的配置文件，设置了该参数之后，其它参数将被忽略。建议input_video为在线流时，使用此方式运行本sample。

参数说明:
./retinaface_face_detection_with_video_sample [OPTIONS]


OPTIONS:
  -h,     --help              Print this help message and exit 
  -i,     --input_video TEXT [../data/retinaface_face_detection_with_video_sample/humans_5x.mp4]  
                              input MP4 video file path 
  -d,     --device_id TEXT [0]  
                              test device number which can be 0~N-1 (N is device count). 
                              eg.:0,1,2 
  -c,     --channel_count UINT [1]  
                              channel count 
  -m,     --face_detect_model TEXT [../model/retinaface_mb.25_b1_h640_w640_c3_iuint8_ofloat16_0000/Net_0]  
                              face detect model path 
  -p,     --face_detect_post_plugin TEXT [../common/plugin/postprocess/cross_compiled_lib/libRetinafacePostPlugin.so]  
                              face detect post process plugin path 
  -o,     --osd_plugin TEXT [../common/plugin/osd/lib/libOsdPlugin.so]  
                              osd plugin path 
  -s,     --show_type INT [1]  
                              0: show test file directly, 1: save test result to be a file, 2: 
                              only save apu + postProcess 
          --print_stats INT [0]  
                              0: print frame rate only, 1: print more info 
  -j,     --json_config TEXT  json config path(eg: 
                              ../data/retinaface_face_detection_with_video_sample/retinaface_face_detection_config.json.If set this param, 
                              other params will be ignored 
```

该示例加载了retinaface模型后处理插件(face_detect_post_plugin,[详细介绍](../../../common/plugin/postprocess/face/retinaface_plugin.cpp))和osd插件(osd_plugin,[详细介绍](../../../common/plugin/osd))。

## 3. 测试结果
正确执行后，`show_type`设置为0时弹出视频窗口查看叠加目标信息的视频，设置为1时在设置的输出路径或者默认的输入源路径生成H.264文件(如../data/device0_channel0.264)，设置为2时在输入源路径生成json文件(如../data/device0_channel0_BoxInfo.json)