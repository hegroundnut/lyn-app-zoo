## LynAppZoo介绍


## 简介
LynAppZoo基于LynSDK接口进行开发，提供一系列主流算法的移植示例。

LynSDK是北京lynxi科技基于其自主研发的深度学习处理器所定制的深度学习SDK，涵盖了神经网络推理阶段所需的模型优化、高效运行时支持等能力，为深度学习应用开发和部署提供易用、高效的全栈式解决方案。

## 目录结构与说明
LynAppZoo提供的例子从易到难分为`level1`、`level2`、`level3`三个模块，`level1`模块存放一些基础接口的使用示例，`level2`模块存放一些功能模块如编解码等稍复杂的示例，`level3`模块存放一些典型场景的典型应用。

| level1                                                                              | 说明                        | 编程语言 |
| ----------------------------------------------------------------------------------- | --------------------------- | -------- |
| [decode_framerate](./level1/decode_framerate/README.md)                             | 获取视频解码帧率            | C++      |
| [inferperfv2_sample](./level1/inferperfv2_sample/README.md)                         | 获取模型运行帧率            | C++      |
| [smi_sample](./level1/smi_sample/README.md)                                         | smi接口测试                 | C++      |
| [stop_decode_demo](./level1/stop_decode_demo/README.md)                             | 视频解码过程中停止功能      | Python   |
| [stop_yolov5_video_sample](./level1/stop_yolov5_video_sample/README.md)             | yolov5s全流程过程中停止功能 | C++      |
| [video_decode_and_encode_sample](./level1/video_decode_and_encode_sample/README.md) | 视频编解码                  | C++      |
| [video_decode_gdr](./level1/video_decode_gdr/README.md)                             | gdr格式视频解码             | C++      |

| level2                                                                        | 说明                                        | 编程语言 |
| ----------------------------------------------------------------------------- | ------------------------------------------- | -------- |
| [add_time_stamp](./level2/add_time_stamp/README.md)                           | 通过视频解码接口userPtr传自定义数据(如时间) | C++      |
| [fetch_ipe_data](./level2/fetch_ipe_data/README.md)                           | 大尺寸图像如何使用ipe模块进行图像转换       | C++      |
| [jpeg_dec_send_packet_sample](./level2/jpeg_dec_send_packet_sample/README.md) | 图片解码                                    | Python   |
| [mc_video_encode](./level2/mc_video_encode/README.md)                         | 多路视频编码                                | C++      |
| [resize_before_enc_yolov5](./level2/resize_before_enc_yolov5/README.md)       | 变换尺寸再进行视频编码                      | C++      |
| [test_event_time](./level2/test_event_time/README.md)                         | 通过event计算模块执行时间                   | C++      |
| [video_decode_ffmpeg](./level2/video_decode_ffmpeg/README.md)                 | 使用ffmpeg解封装后通过LynSDK编码            | C++      |

| level3                                                                                                        | 说明                                   | 编程语言   | 使用模型                                          |
| ------------------------------------------------------------------------------------------------------------- | -------------------------------------- | ---------- | ------------------------------------------------- |
| [analyze_box_sample](./level3/analyze_box_sample/README.md)                                                   | yolov5全流程，读取和筛选box            | Python     | yolov5                                            |
| [face_recognition_with_image_sample](./level3/face_recognition_with_image_sample/README.md)                   | 图片输入输出的人脸识别 + 人脸库生成    | C++/Python | scrfd或retinaface模型 + w600k_mbf模型             |
| [face_recognition_with_video_sample](./level3/face_recognition_with_video_sample/README.md)                   | 视频输入输出的人脸识别                 | C++/Python | scrfd或retinaface模型 + w600k_mbf模型             |
| [infer_classifywithvideo](./level3/infer_classifywithvideo/README.md)                                         | 视频输入的分类检测全流程示例           | C++        | lenet                                             |
| [infer_model_plugin](./level3/infer_model_plugin/README.md)                                                   | 视频输入的分类/目标检测全流程示例      | C++/Python | yolov5或resent50                                  |
| [infer_yolov5_image_sample](./level3/infer_yolov5_image_sample/README.md)                                     | 图片输入的目标检测全流程示例           | Python     | yolov5                                            |
| [infer_yolov5_mp4_sample](./level3/infer_yolov5_mp4_sample/README.md)                                         | 视频输入的目标检测全流程示例           | Python     | yolov5                                            |
| [lenet_classify_ipeapu_time](./level3/lenet_classify_ipeapu_time/README.md)                                   | 测试分类全流程中的IPE和APU的运行时间   | C++        | lenet                                             |
| [mulchan_yolo5s_thread_sample](./level3/mulchan_yolo5s_thread_sample/README.md)                               | python多线程目标检测全流程示例         | Python     | yolov5                                            |
| [multi_channel_infer_yolov5_sample](./level3/multi_channel_infer_yolov5_sample/README.md)                     | python多进程目标检测全流程示例         | Python     | yolov5                                            |
| [multiple_input_output_model_infer_sample](./level3/multiple_input_output_model_infer_sample/README.md)       | python多输入多输出模型的推理示例       | Python     | pspnet_hrnet                                      |
| [object_track_sample](./level3/object_track_sample/README.md)                                                 | 多目标跟踪示例                         | C++/Python | yolov5 + deepsort                                 |
| [opencv_yolov5_detect_with_image_sample](./level3/opencv_yolov5_detect_with_image_sample/README.md)           | 使用opencv进行图片解码的目标检测全流程 | C++        | yolov5                                            |
| [plate_recognition](./level3/plate_recognition/README.md)                                                     | 车牌检测和车牌号识别                   | C++/Python | platedet + carplat_cls                            |
| [pp_ocr_sample](./level3/pp_ocr_sample/README.md)                                                             | ocr                                    | C++/Python | paddleOCRv3_det + paddleOCR_cls + paddleOCRv3_rec |
| [retinaface_face_detection_with_image_sample](./level3/retinaface_face_detection_with_image_sample/README.md) | 图片输入输出的人脸检测                 | C++/Python | retinaface                                        |
| [retinaface_face_detection_with_video_sample](./level3/retinaface_face_detection_with_video_sample/README.md) | 视频输入输出的人脸检测                 | C++/Python | retinaface                                        |
| [two_yolov5s_with_video](./level3/two_yolov5s_with_video/README.md)                                           | 存在两种目标检测模型的示例             | C++        | yolov5                                            |
| [yolov3_detect_image_with_opencv](./level3/yolov3_detect_image_with_opencv/README.md)                         | 使用opencv将检测目标框叠加在图像上     | C++        | yolov3                                            |
| [yolov3_detect_with_image_sample](./level3/yolov3_detect_with_image_sample/README.md)                         | 图片输入输出的目标检测                 | C++/Python | yolov3                                            |
| [yolov3_detect_with_video_sample](./level3/yolov3_detect_with_video_sample/README.md)                         | 视频输入输出的目标检测                 | C++/Python | yolov3                                            |
| [yolov5_detect_with_image_sample](./level3/yolov5_detect_with_image_sample/README.md)                         | 图片输入输出的目标检测                 | C++        | yolov5                                            |
| [yolov5s6_detect_with_image_sample](./level3/yolov5s6_detect_with_image_sample/README.md)                     | 图片输入输出的目标检测(大分辨率模型)   | C++/Python | yolov5s6                                          |
| [yolov5s6_detect_with_video_sample](./level3/yolov5s6_detect_with_video_sample/README.md)                     | 视频输入输出的目标检测(大分辨率模型)   | C++/Python | yolov5s6                                          |
| [yolov6m_bytetrack_with_video_sample](./level3/yolov6m_bytetrack_with_video_sample/README.md)                 | 多目标跟踪                             | C++/Python | yolov6m + bytetrack                               |
| [yolov8_detect_with_video_sample](./level3/yolov8_detect_with_video_sample/README.md)                         | 视频输入输出的目标检测                 | C++/Python | yolov8                                            |
| [yolov8_segment_with_image_sample](./level3/yolov8_segment_with_image_sample/README.md)                       | 图片输入输出的图像分割                 | C++/Python | yolov8s-seg                                       |
| [yolov8_segment_with_video_sample](./level3/yolov8_segment_with_video_sample/README.md)                       | 视频输入输出的图像分割                 | C++/Python | yolov8s-seg                                       |
| [yolox_detect_with_video_sample](./level3/yolox_detect_with_video_sample/README.md)                           | 视频输入输出的目标检测                 | C++/Python | yolox_s                                           |
| [slowfast_video_sample](./level3/slowfast_video_sample/README.md)                                             | 视频输入输出的动作识别                 | Python     | yolov8-pose+slowfast                              |
| [yowov2_video_sample](./level3/yowov2_video_sample/README.md)                                                 | 视频输入输出的动作识别                 | Python     | yowov2                                            |
| [yolov8_pose_with_video_sample](./level3/yolov8_pose_with_video_sample/README.md)                             | 视频输入输出的行人特征点检测           | Python     | yolov8-pose                                       |

## 环境依赖
LynAppZoo主要依赖LynDriver、LynSDK，其版本要求如下：
| LynAppZoo | LynDriver | LynSDK   | 发布日期   |
| --------- | --------- | -------- | ---------- |
| 1.0.4     | >=1.19.0  | >=1.19.0 | >=24.06.15 |
| 1.0.5     | >=1.19.0  | >=1.19.0 | >=24.06.15 |
| 1.0.6     | >=1.19.0  | >=1.19.0 | >=24.06.15 |

## C++编译环境
| CMake     | gcc/g++   | 交叉编译器 |
| --------- | --------- | --------  |
| >=3.5.1   | >=4.8     | =7.4.1    |

> **注意**：
> 1. 不同示例对版本的要求可能存在差异，具体以示例的README为准，可能需要安装其他第三方库(如OpenCV)。
> 2. 交叉编译器主要用于编译运行于芯片侧的后处理库，详细信息请参考《LynARMPlugin开发指南》。

## 数据准备
`lynxi网盘`(请联系技术支持获取链接)存放了LynAppZoo示例需要的数据和模型。在运行示例前，用户需要先将网盘中的数据和模型下载并导入到工程中。具体过程如下：
1 从网盘的data目录中下载想要运行示例的对应目录(内含视频/图片等测试数据，配置文件)；
2 在工程根目录创建data目录，将下载的目录放到data目录下；
3 查看想要运行示例的readme中需要使用的模型，从网盘的model目录中下载对应的模型zip压缩包；
4 在工程根目录创建model目录，将下载的模型压缩包解压到model目录下。

## 技术资料

请联系技术人员获取相关文档、资料。

## 贡献

欢迎参与贡献。更多详情，请参阅我们的[贡献者Wiki](./CONTRIBUTING.md)。

## 许可证
[Apache License 2.0](./LICENSE)
