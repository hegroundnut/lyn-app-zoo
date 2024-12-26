/**
 * @file argsParser.h
 * @author SDK_TEAM
 * @brief
 * @version 0.1
 * @date 2022-10-26
 *
 * Copyright:
 * © 2018 北京灵汐科技有限公司 版权所有。
 * 注意：以下内容均为北京灵汐科技有限公司原创，未经本公司允许，不得转载，否则将视为侵权；对于不遵守此声明或者其他违法使用以下内容者，本公司依法保留追究权。
 * © 2018 Lynxi Technologies Co., Ltd. All rights reserved.
 * NOTICE: All information contained here is, and remains the property of Lynxi.
 * This file can not be copied or distributed without the permission of Lynxi
 * Technologies Co., Ltd.
 *
 */
#pragma once

#include <lyn_api.h>
#include <stdlib.h>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "util.hpp"
#include "opencv2/opencv.hpp"

namespace ArgsParse {

static std::string argDetModelPath;  // 模型路径
static std::string argClsModelPath;  // 模型路径
static std::string argRecModelPath;  // 模型路径
static std::string argKeysFilePath;  // Keys文件路径

bool argsParser(int argc, char *argv[]) {
  // get params
  const char *keys =
      "{@input_video | ../data/carplate.mp4 | input MP4 video file path}"
      "{detectModelPath m1 | ../model/paddleOCRv3_det_b1_h736_w1280_c3_iuint8_ofloat16_0000/Net_0 | detect model path}"
      "{detectPostPlugPath p | ../common/plugin/postprocess/cross_compiled_lib/libPPOcrDetectPlugin.so | detect post process plugin path}"
      "{clsModelPath m2 | ../model/paddleOCR_cls_b1_h48_w320_c3_iuint8_ofloat16_0000/Net_0 | cls ocr model path}"
      "{recModelPath m3 | ../model/paddleOCRv3_rec_b1_h48_w320_c3_iuint8_ofloat16_0000/Net_0 | rec ocr model path}"
      "{keysFilePath k | ../data/ppocr_keys_v1.txt | ppocr keys file path}"
      "{osdPlugPath o | ../common/plugin/osd/lib/libOsdPlugin.so | osd plugin path}"
      "{device_id d | 0 | test device number which can be 0~N-1 (N is device count), eg.:0,1,2}"
      "{help h ? |  | print help information.}";

  cv::CommandLineParser parser(argc, argv, keys);

  if (parser.has("help")) {
    parser.printMessage();
    exit(0);
  }

  argInputFilePath = parser.get<std::string>(0);
  std::string argChips = parser.get<std::string>("device_id");
  argDetModelPath = parser.get<std::string>("detectModelPath");
  argClsModelPath = parser.get<std::string>("clsModelPath");
  argRecModelPath = parser.get<std::string>("recModelPath");
  argKeysFilePath = parser.get<std::string>("keysFilePath");
  argPostPluginPath = parser.get<std::string>("detectPostPlugPath");
  argOsdPluginPath = parser.get<std::string>("osdPlugPath");

  if (!parser.check()) {
    parser.printErrors();
    return false;
  }

  if (!setChips(argChips.c_str(), ',')) {
    return false;
  }

  return true;
}

}  // namespace ArgsParse
