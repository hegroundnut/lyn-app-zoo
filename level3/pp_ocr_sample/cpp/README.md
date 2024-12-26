# C++示例

## 目录

- [C++示例](#c示例)
  - [目录](#目录)
  - [1. 程序编译](#1-程序编译)
    - [1.1 整体编译](#11-整体编译)
    - [1.2 依赖](#12-依赖)
    - [1.3 单示例编译](#13-单示例编译)
  - [2. 运行](#2-运行)
  - [3. 测试结果](#3-测试结果)

## 1. 程序编译

### 1.1 整体编译

在LynAppZoo根目录下，执行

```bash
./build.sh
```

将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`pp_ocr_sample`

### 1.2 依赖

opencv

### 1.3 单示例编译

在本sample的cpp目录中执行

```bash
mkdir build && cd build && cmake .. && make
```

在lynappzoo/bin目录生成`pp_ocr_sample`可执行文件

## 2. 运行

在bin目录下运行

```bash
Usage: pp_ocr_sample [params] input_video

        -?, -h, --help (value:true)
                print help information.
        --clsModelPath, --m2 (value:../model/paddleOCR_cls_b1_h48_w320_c3_iuint8_ofloat16_0000/Net_0)
                cls ocr model path
        -d, --device_id (value:0)
                test device number which can be 0~N-1 (N is device count), eg.:0,1,2
        --detectModelPath, --m1 (value:../model/paddleOCRv3_det_b1_h736_w1280_c3_iuint8_ofloat16_0000/Net_0)
                detect model path
        --detectPostPlugPath, -p (value:../common/plugin/postprocess/cross_compiled_lib/libPPOcrDetectPlugin.so)
                detect post process plugin path
        -k, --keysFilePath (value:../data/ppocr_keys_v1.txt)
                ppocr keys file path
        --m3, --recModelPath (value:../model/paddleOCRv3_rec_b1_h48_w320_c3_iuint8_ofloat16_0000/Net_0)
                rec ocr model path
        -o, --osdPlugPath (value:../common/plugin/osd/lib/libOsdPlugin.so)
                osd plugin path

        input_video (value:../data/carplate.mp4)
                input MP4 video file path

cd bin/
./pp_ocr_sample input --m1=detModelPath --m2=clsModelPath --m3=recModelPath -d=deviceNum -p=postpluginPath -o=osdpluginPath -k=ppocr_keys_v1.txt
```

比如

``` bash
./pp_ocr_sample ../data/ocr_sample.jpeg --m1=../model/paddleOCRv3_det_b1_h736_w1280_c3_iuint8_ofloat16_0000/Net_0 --m2=../model/paddleOCR_cls_b1_h48_w320_c3_iuint8_ofloat16_0000/Net_0 --m3=../model/paddleOCRv3_rec_b1_h48_w320_c3_iuint8_ofloat16_0000/Net_0 -d=0 -p=../common/plugin/postprocess/cross_compiled_lib/libPPOcrDetectPlugin.so -o=../common/plugin/osd/lib/libOsdPlugin.so -k=../data/ppocr_keys_v1.txt
```

运行后可直接显示图片，并且识别结果叠加在图片上。

## 3. 测试结果

- 图片文件保存在输入图片路径目录中。
