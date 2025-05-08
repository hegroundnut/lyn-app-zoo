# python示例

## 目录

- [python示例](#python示例)
  - [目录](#目录)
  - [1. 运行环境](#1-运行环境)
  - [2. 运行](#2-运行)
    - [2.1 参数说明](#21-参数说明)
  - [3. 测试结果](#3-测试结果)

## 1. 运行环境

安装pylynchipsdk，此处以python3.9和lynsdk1.17.1为例，具体请查看/usr/local/lynxi/sdk/pysdk/whl/下.whl文件。

```bash
pip install /usr/local/lynxi/sdk/pysdk/whl/pylynchipsdk-1.17.1-py39-none-linux_x86_64.whl
```

## 2. 运行

### 2.1 参数说明

```bash
- 人脸入库
usage: face_lib_maker.py [-h] face_image_path config_file model_path device_id
face_lib_maker.py: error: the following arguments are required: face_image_path, config_file, model_path, device_id

- 人脸识别
usage: face_recog.py [-h] [--face_lib_config face_lib_config] [--face_detect_model face_detect_model] [--face_detect_post_plugin face_detect_post_plugin]
                     [--face_feature_model face_feature_model] [--osd_plugin osd_plugin]
                     input_image output_image device_id
```

在本sample的python目录中执行

```bash
- 人脸入库
python3 face_lib_maker.py ../../../data/face_images ../../../data/face_config.json ../../../model/w600k_mbf_b1_h112_w112_c3_iuint8_ofloat16_0000/Net_0 0

- 人脸识别
python3 face_recog.py ../../../data/test1.jpeg ./output.jpeg 0 --face_lib_config ../../../data/face_config.json --face_detect_model ../../../model/scrfd_500m_b1_h640_w640_c3_iuint8_ofloat16_0000/Net_0 --face_detect_post_plugin ../../../common/plugin/postprocess/cross_compiled_lib/libScrfdPostPlugin.so --face_feature_model ../../../model/w600k_mbf_b1_h112_w112_c3_iuint8_ofloat16_0000/Net_0 --osd_plugin ../../../common/plugin/osd/lib/libOsdPlugin.so

```

## 3. 测试结果

- 人脸入库
正确执行后会生成features.bin文件并打印如下信息
```bash
store in face lib ...
store over
```

- 人脸识别
正确执行后会保存osd后的图像，并打印如下信息
```bash
image decode
detect faces
get face features
match faces
25 is matched
save new image
process over
```
