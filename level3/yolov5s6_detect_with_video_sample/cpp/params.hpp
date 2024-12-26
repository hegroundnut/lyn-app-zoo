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
#include "opencv2/opencv.hpp"
#include "util.hpp"

#define MAX_CHANNEL_NUM 32

using namespace std;

bool argUsingJson = false;
static std::string argJsonPath;
static std::string argInputVideo;
static std::string argModelPath;       // 模型路径
static std::string argLabelFile;       // label文件路径
static std::string argPostPluginPath;  // 后处理插件库的路径
static std::string argOsdPluginPath;   // osd插件库的路径
static std::uint32_t argChannel = 1;  // 期望在每颗芯片上运行几个通道
static std::vector<int> argChipsVec;  // 期望在哪些芯片上运行
static ShowType argShowType = ShowType::DirectShow;
static int argPrintStats;

bool setChips(const char *str, char delim, std::vector<int> &chipsVec) {
  std::stringstream sStream(str);
  std::string token;
  chipsVec.clear();
  try {
    while (getline(sStream, token, delim)) {
      chipsVec.emplace_back(stoi(token));
    }
  } catch (...) {
    std::cout << " ERROR! " << token << " is not number!" << std::endl;
    return false;
  }
  if (ArgsParse::checkChips(chipsVec) == false) {
    return false;
  }
  return true;
}

bool yolov3ArgsParser(int argc, char *argv[]) {
  // get params
  const char *keys =
    "{input_video i | ../data/MOT16-09.mp4 | input MP4 video file path}"
    "{device_id d | 0 | test device number which can be 0~N-1 (N is device count). eg.:0,1,2}"
    "{channel_count c | 1 | channel count}"
    "{post_plugin | ../common/plugin/postprocess/cross_compiled_lib/libYolov5n6X7PostPlugin.so | yolov5s6 post process plugin path}"
    "{yolov5s6_model m |  ../model/yolov5s6_b1_h1280_w1280_c3_iuint8_ofloat16_0000_x7_quant/Net_0 | yolov5s6 model path}"
    "{label_file l | ../common/plugin/postprocess/yolox/label/label.v5x7.json | yolov5s6 label path}"
    "{osd_plugin | ../common/plugin/osd/lib/libOsdPlugin.so | osd plugin path}"
    "{show_type | 0 | 0: show test file directly, 1: save test result to be a file, 2: only save apu + postProcess}"
    "{print_stats | 0 | 0: print frame rate only, 1: print more info}"
    "{json_config | | json config path(eg: ../data/yolov5s6_config.json).If set this param, other params will be ignored}"
    "{help h ? |  | print help information.}";

  cv::CommandLineParser parser(argc, argv, keys);

  if (parser.has("help")) {
    parser.printMessage();
    return false;
  }

  argJsonPath = parser.get<string>("json_config");
  if (!argJsonPath.empty()) {
    argUsingJson = true;

    if (!IsFileExist(argJsonPath)) {
      cout << "error : config file is not exsit." << endl;
      return false;
    }
  } else {
    argUsingJson = false;
    argInputVideo = parser.get<string>("input_video");
    string strIds = parser.get<string>("device_id");
    if (!setChips(strIds.c_str(), ',', argChipsVec)) {
      cout << "error : device id is not valid." << endl;
      return false;
    }
    argChannel = parser.get<std::uint32_t>("channel_count");
    argPostPluginPath = parser.get<string>("post_plugin");
    argModelPath = parser.get<string>("yolov5s6_model");
    argLabelFile = parser.get<string>("label_file");
    argOsdPluginPath = parser.get<string>("osd_plugin");
    int showType = parser.get<int>("show_type");
    argPrintStats = parser.get<int>("print_stats");

    if (!parser.check()) {
      parser.printErrors();
      return false;
    }

    if (!IsFileExist(argModelPath)) {
      cout << "error : yolov5s6 model is not exsit." << endl;
      return false;
    }

    if (!IsFileExist(argLabelFile)) {
      cout << "error : label file is not exsit." << endl;
      return false;
    }

    if (!IsFileExist(argPostPluginPath)) {
      cout << "error : post plugin is not exsit." << endl;
      return false;
    }

    if (!IsFileExist(argOsdPluginPath)) {
      cout << "error : osd plugin is not exsit." << endl;
      return false;
    }

    if (showType < DirectShow || showType >= UnknowType) {
      cout << "error : show type is invalid." << endl;
      return false;
    }

    argShowType = (ShowType)showType;

    if (argChannel > MAX_CHANNEL_NUM) {
      argChannel = MAX_CHANNEL_NUM;
      cout << "info : channel is not more than " << MAX_CHANNEL_NUM << ", it is set to "
           << MAX_CHANNEL_NUM << endl;
    } else if (argChannel < 1) {
      argChannel = 1;
      cout << "info : channel is less than 1, it is set to 1" << endl;
    }
  }

  return true;
}
