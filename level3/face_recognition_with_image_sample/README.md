# face_recognition_with_image_sample

## 功能描述

该示例提供`人脸信息库录入`程序和`图片输入输出的人脸识别`示例，使用`scrfd或retinaface模型`进行人脸检测，`w600k_mbf模型`进行人脸特征分析。

在运行人脸识别程序前，先要使用`人脸信息库录入`程序生成人脸信息库。`人脸信息库录入`程序依次从人脸图片集读取图片，将输入图片解码成NV12图像，经过ipe图像预处理后，使用KA200芯片进行w600k_mbf模型的人脸特征推理，将人脸特征保存在features.bin人脸信息库中。

`图片输入输出的人脸识别`示例使用LynSDK接口，将输入JPG/PNG图片解码成NV12图像，经过ipe图像预处理后，使用KA200芯片进行`scrfd或retinaface模型`的人脸检测推理，再根据人脸检测结果进行`w600k_mbf模型`的人脸特征推理，并遍历人脸信息库进行匹配，并将匹配结果叠加到图像上，最后保存成JPG图片。

## 模型列表
scrfd_500m_b1_h640_w640_c3_iuint8_ofloat16_0000(或retinaface_mb.25_b1_h640_w640_c3_iuint8_ofloat16_0000，两种人脸检测模型)
w600k_mbf_b1_h112_w112_c3_iuint8_ofloat16_0000

## 数据准备
1 下载`lynxi网盘`的data下face_recognition_with_image_sample目录；
2 在工程根目录创建data目录，将下载的目录放到data目录下。
3 从网盘的model目录中下载模型列表里的模型zip压缩包；
4 在工程根目录创建model目录，将下载的模型压缩包解压到model目录下。

## 人脸库说明
人脸库生成要求的图片要求是人脸局部图片，这样提取的人脸特征才有效，最终比对结果才准确。本示例使用的人脸库是基于data/face_recognition_with_image_sample/face_images目录下的图片生成，基于人脸图制作成本考虑，仅将12.jpeg制作成了人脸图，其他图片用于对比，将原12.jpeg作为示例提供的测试图片。

## 示例测试

- [C++例程](./cpp)
- [Python例程](./python)