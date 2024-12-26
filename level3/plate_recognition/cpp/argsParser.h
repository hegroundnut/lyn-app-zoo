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
 * NOTICE: All information contained here is, and remains the property of Lynxi. This file can not
 * be copied or distributed without the permission of Lynxi Technologies Co., Ltd.
 *
 */

#pragma once

#include <iomanip>
#include <iostream>
#include <lyn_api.h>
#include <cstdlib>
#include <string>
#include <vector>
#include "util.hpp"
#include "opencv2/opencv.hpp"

namespace ArgsParse
{
std::string argPlateDetectionModelPath;
std::string argPlateRecognitionModelPath;

bool plateRecognitioArgsParse(int argc, char *argv[])
{
  // get params
  const char *keys =
      "{@input_video | ../data/carplate.mp4 | input MP4 video file path}"
      "{detectModelPath m1 | ../model/platedet_b1_h384_w640_c3_iuint8_ofloat16_quant_lyngor171/Net_0 | detect model path}"
      "{detectPostPlugPath p | ../common/plugin/postprocess/cross_compiled_lib/libCarPlatePostPlugin.so | detect post process plugin path}"
      "{ocrModelPath m2 | ../model/carplat_cls/Net_0 | plate ocr model path}"
      "{osdPlugPath o | ../common/plugin/osd/lib/libOsdPlugin.so | osd plugin path}"
      "{device_id d | 0 | test device number which can be 0~N-1 (N is device count), eg.:0,1,2}"
      "{channelCount c | 1 | process channel count}"
      "{showType s | 1 | 0: show test file directly, 1: save test result to be a file}"
      "{help h ? |  | print help information.}";

  cv::CommandLineParser parser(argc, argv, keys);

  if (parser.has("help")) {
    parser.printMessage();
    exit(0);
  }

  argInputFilePath = parser.get<std::string>(0);
  std::string argChips = parser.get<std::string>("device_id");
  argPlateDetectionModelPath = parser.get<std::string>("detectModelPath");
  argPlateRecognitionModelPath = parser.get<std::string>("ocrModelPath");
  argPostPluginPath = parser.get<std::string>("detectPostPlugPath");
  argOsdPluginPath = parser.get<std::string>("osdPlugPath");
  argChannel = parser.get<int>("channelCount");
  int showType = parser.get<int>("showType");

  if (!parser.check()) {
    parser.printErrors();
    return false;
  }

  if (!setChips(argChips.c_str(), ',')) {
    return false;
  }

  setShowType(showType);
  return true;
}

}  // namespace ArgsParse
