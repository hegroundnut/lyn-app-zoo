/**
 * @file faceRecognitionParams.h
 * @author lynxi
 * @brief
 * @version 1.0
 * @date 2024-05-09
 *
 * Copyright:
 * © 2024 北京灵汐科技有限公司 版权所有。
 * 注意：以下内容均为北京灵汐科技有限公司原创，未经本公司允许，不得转载，否则将视为侵权；对于不遵守此声明或者其他违法使用以下内容者，本公司依法保留追究权。
 * © 2024 Lynxi Technologies Co., Ltd. All rights reserved.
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
#include "CLI/CLI11.hpp" // 引入 CLI11 头文件

#define MAX_CHANNEL_NUM 32

using namespace std;

bool argUsingJson = false;
static std::string argJsonPath;
static std::string argInputVideo;
static std::string argFaceLibConfig;            // 人脸库配置文件
static std::string argFaceDetectModelPath;      // 人脸检测模型路径
static std::string argFaceDetectPostPluginPath; // 人脸检测后处理插件库的路径
static std::string argFaceFeatureModelPath;     // 人脸特征模型路径
static std::string argOsdPluginPath;            // osd插件库的路径
static std::uint32_t argChannel = 1;            // 期望在每颗芯片上运行几个通道
static std::vector<int> argChipsVec;            // 期望在哪些芯片上运行
static ShowType argShowType = ShowType::DirectShow;
static int argPrintStats;

bool setChips(const char *str, char delim, std::vector<int> &chipsVec)
{
  std::stringstream sStream(str);
  std::string token;
  chipsVec.clear();
  try
  {
    while (getline(sStream, token, delim))
    {
      chipsVec.emplace_back(stoi(token));
    }
  }
  catch (...)
  {
    std::cout << " ERROR! " << token << " is not number!" << std::endl;
    return false;
  }
  if (ArgsParse::checkChips(chipsVec) == false)
  {
    return false;
  }
  return true;
}

bool faceRecognitionArgsParser(int argc, char *argv[])
{
  string strIds;
  int showType;
  CLI::App app;
  // 添加选项
  app.add_option("-i", argInputVideo, "input MP4 video file path")->default_val("../data/face_recognition_with_video_sample/humans_5x.mp4");
  app.add_option("--face_lib_config", argFaceLibConfig, "input face lib config file")->default_val("../data/face_recognition_with_video_sample/face_config.json");
  app.add_option("-d", strIds, "test device number which can be 0~N-1 (N is device count). eg.:0,1,2")->default_val("0");
  app.add_option("-c", argChannel, "channel count")->default_val(1);
  app.add_option("--m1,--face_detect_model", argFaceDetectModelPath, "face detect model path")->default_val("../model/scrfd_500m_b1_h640_w640_c3_iuint8_ofloat16_0000/Net_0");
  app.add_option("-p,--face_detect_post_plugin", argFaceDetectPostPluginPath, "face detect post process plugin path")->default_val("../common/plugin/postprocess/cross_compiled_lib/libScrfdPostPlugin.so");
  app.add_option("--m2,--face_feature_model", argFaceFeatureModelPath, "face detect model path")->default_val("../model/w600k_mbf_b1_h112_w112_c3_iuint8_ofloat16_0000/Net_0");
  app.add_option("--osd_plugin", argOsdPluginPath, "osd plugin path")->default_val("../common/plugin/osd/lib/libOsdPlugin.so");

  app.add_option("--show_type", showType, "0: show test file directly, 1: save test result to be a file, 2: only save apu + postProcess")->default_val(0);
  app.add_option("--print_stats", argPrintStats, "0: print frame rate only, 1: print more info")->default_val(0);
  app.add_option("--json_config", argJsonPath, "json config path(eg: ../data/face_recognition_with_video_sample/scrfd_face_recognition_config.json).If set this param, other params will be ignored");

  // 解析命令行参数
  CLI11_PARSE(app, argc, argv);

  // get params
  // const char *keys =
  //     "{input_video i | ../data/humans_5x.mp4 | input MP4 video file path}"
  //     "{face_lib l | ../data/face_config.json | input face lib config file path}"
  //     "{device_id d | 0 | test device number which can be 0~N-1 (N is device count). eg.:0,1,2}"
  //     "{channel_count c | 1 | channel count}"
  //     "{face_detect_model m1 | ../model/scrfd_500m_b1_h640_w640_c3_iuint8_ofloat16_0000/Net_0 | face detect model path}"
  //     "{face_detect_post_plugin | ../common/plugin/postprocess/cross_compiled_lib/libScrfdPostPlugin.so | face detect post process plugin path}"
  //     "{face_feature_model m2 | ../model/w600k_mbf_b1_h112_w112_c3_iuint8_ofloat16_0000/Net_0 | face feature model path}"
  //     "{osd_plugin | ../common/plugin/osd/lib/libOsdPlugin.so | osd plugin path}"
  //     "{show_type | 0 | 0: show test file directly, 1: save test result to be a file, 2: only save apu + postProcess}"
  //     "{print_stats | 0 | 0: print frame rate only, 1: print more info}"
  //     "{json_config | | json config path(eg: ../data/scrfd_face_recognition_config.json).If set this param, other params will be ignored}"
  //     "{help h ? |  | print help information.}";
  // cv::CommandLineParser parser(argc, argv, keys);
  // if (parser.has("help")) {
  //   parser.printMessage();
  //   return false;
  // }

  if (!argJsonPath.empty())
  {
    argUsingJson = true;

    if (!IsFileExist(argJsonPath))
    {
      cout << "error : config file is not exsit." << endl;
      return false;
    }
  }
  else
  {
    argUsingJson = false;
    if (!setChips(strIds.c_str(), ',', argChipsVec))
    {
      cout << "error : device id is not valid." << endl;
      return false;
    }

    if (!IsFileExist(argFaceLibConfig))
    {
      cout << "error : face lib config file is not exsit." << endl;
      return false;
    }

    if (!IsFileExist(argFaceDetectModelPath))
    {
      cout << "error : face detect model is not exsit." << endl;
      return false;
    }

    if (!IsFileExist(argFaceDetectPostPluginPath))
    {
      cout << "error : face detect post plugin is not exsit." << endl;
      return false;
    }

    if (!IsFileExist(argFaceFeatureModelPath))
    {
      cout << "error : face feature model is not exsit." << endl;
      return false;
    }

    if (!IsFileExist(argOsdPluginPath))
    {
      cout << "error : osd plugin is not exsit." << endl;
      return false;
    }

    if (showType < DirectShow || showType >= UnknowType)
    {
      cout << "error : show type is invalid." << endl;
      return false;
    }

    argShowType = (ShowType)showType;

    if (argChannel > MAX_CHANNEL_NUM)
    {
      argChannel = MAX_CHANNEL_NUM;
      cout << "info : channel is not more than " << MAX_CHANNEL_NUM
           << ", it is set to " << MAX_CHANNEL_NUM << endl;
    }
    else if (argChannel < 1)
    {
      argChannel = 1;
      cout << "info : channel is less than 1, it is set to 1" << endl;
    }
  }

  return true;
}
