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

#include "getopt.h"
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <lyn_api.h>
#include <sstream>
#include <stdlib.h>
#include <string>
#include <vector>
#include "util.hpp"

namespace ArgsParse
{

bool argUsingJson = false;
std::string argJsonPath;
std::string argOutputPath="";   

bool mulModelArgsParser(int argc, char *argv[])
{
    int ch;
    int flag = 0;
    bool result = true;
    argChipsVec.clear();
    argChipsVec.emplace_back(0);  // 如果没有设置芯片，默认使用芯片 0
    while ((ch = getopt(argc, argv, "m:d:i:c:p:j:o:h")) != -1) {
        switch (ch) {
        case 'm': {
            argModelPath = optarg;
            ++flag;
            break;
        }
        case 'i': {
            argInputFilePath = optarg;
            ++flag;
            break;
        }
        case 'p': {
            argPostPluginPath = optarg;
            ++flag;
            break;
        }
        case 'd': {
            if (setChips(optarg, ',') == false) {
                result = false;
            }
            break;
        }
        case 'c': {
            argChannel = atoi(optarg);
            break;
        }
        case 'o': {
            argOutputPath = optarg;
            break;
        }
        case 'j': {
            argUsingJson = true;
            argJsonPath = optarg;
        }
        case 'h':
        case '?': {
            result = false;
            break;
        }
        }
    }
    const int mustParam = 3;
    if (flag != mustParam) {
        result = false;
    }
    if (argUsingJson) {
        result = true;
    }
    return result;
}

void printUsage()
{
    std::cout << "\n needed params: \n"
              << std::setiosflags(std::ios::left) << std::setw(20) << " -m [modelPath] "
              << "\t\tMust be set. eg.: ../models/resnet50_b1_h224_w224_c3_iuint8_ofloat16_0000/Net_0/\n"
              << std::setw(20) << " -i [input] "
              << "\t\tMust be set. eg.: ../data/infer_image/ \n"
              << std::setw(20) << " -o [output] "
              << "\t\tMust be set. eg.: ../data/res \n"
              << std::setw(20) << " -p [pluginPath]"
              << "\t\tMust be set. eg.: ../common/plugin/postprocess/cross_compiled_lib/libResNet50Plugin.so\n"
              << std::setw(20) << " -d [deviceNum] "
              << "\t\ttest device number which can be 0~N-1 (N is device count). eg.:0,1,2  "
                 "Default is 0\n"
              << std::setw(20) << " -c [channelCount] "
              << "\t\tchannel count. Default is 1\n"
              << std::setw(20) << " -j [jsonPath]"
              << "\t\tjson config path.If set this param, other params will be ignored!\n"
              << std::endl;
}

bool argsParser(int argc, char *argv[])
{
    if (ArgsParse::mulModelArgsParser(argc, argv) == false) {
        printUsage();
        return false;
    }
    return true;
}

}  // namespace ArgsParse
