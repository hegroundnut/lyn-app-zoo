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

std::string argJsonPath;

bool yolov5ArgsParser(int argc, char *argv[]) {
  // get params
  const char *keys =
      "{@input_video | ../data/MOT16-09.mp4 | input MP4 video file path}"
      "{modelPath m | ../model/yolov5s_b1_h640_w640_c3_iuint8_ofloat16_0000_quant/Net_0 | yolov5s model path}"
      "{postPlugPath p | ../common/plugin/postprocess/cross_compiled_lib/libYolov5PostPlugin.so | yolov5s post process plugin path}"
      "{osdPlugPath o | ../common/plugin/osd/lib/libOsdPlugin.so | osd process plugin path}"
      "{device_id d | 0 | test device number which can be 0~N-1 (N is device count), eg.:0,1,2}"
      "{channelCount c | 1 | process channel count}"
      "{showType s | 1 | 0: show test file directly, 1: save test result to be a file, 2: only apu + postProcess.}"
      "{jsonPath j |  | json config path.If set this param, other params will be ignored!}"
      "{help h ? |  | print help information.}";

  cv::CommandLineParser parser(argc, argv, keys);

  if (parser.has("help")) {
    parser.printMessage();
    exit(0);
  }

  argInputFilePath = parser.get<std::string>(0);
  std::string argChips = parser.get<std::string>("device_id");
  argModelPath = parser.get<std::string>("modelPath");
  argPostPluginPath = parser.get<std::string>("postPlugPath");
  argOsdPluginPath = parser.get<std::string>("osdPlugPath");
  argChannel = parser.get<int>("channelCount");
  int showType = parser.get<int>("showType");
  argJsonPath = parser.get<std::string>("jsonPath");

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
