/**
 * @file main.cpp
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

#include "blockQueue.hpp"
#include "bufferPool.hpp"
#include "framePool.hpp"
#include "frameRater.h"
#include "ipeParamModel.h"
#include "sys/time.h"
#include "util.hpp"
#include "argsParser.h"
#include "jpegDecoder.hpp"
#include "jpegEncoder.hpp"
#include <iostream>
#include <lyn_api.h>
#include <lyn_plugin.h>
#include <unistd.h>
#include "Channel.hpp"
#include "nlohmann/json.hpp"
using namespace std;
using json = nlohmann::json;

// 用来记录每个芯片上运行了几个 channel
static std::map<uint16_t, uint16_t> g_chipChannlMap;

bool parseConfigJson(std::vector<lynContext_t*> &contextVec,
                     std::vector<ChannelInfo> &channelInfoVec)
{
    std::ifstream f(ArgsParse::argJsonPath);
    json j = json::parse(f);
    try {
        auto configJson = j["config"];
        for (auto &config : configJson) {
            int devicesID = config["devicesID"].get<int>();
            if(ArgsParse::checkChip(devicesID) == false) {
                return false;
            }
            uint16_t channelSize = 0;
            lynContext_t* context = new lynContext_t;
            CHECK_ERR(lynCreateContext(context, devicesID));
            CHECK_ERR(lynRegisterErrorHandler(StreamErrorHandler, nullptr));
            auto channelJson = config["channels"];
            for (auto &channel : channelJson) {
                int channelNumber = channel["channel"].get<int>();
                channelSize += channelNumber;
                for(int number = 0; number < channelNumber; ++number) {
                    ChannelInfo channelInfo;
                    channelInfo.context = context;
                    channelInfo.deviceID = devicesID;
                    std::string s = channel["output"].get<std::string>();
                    channelInfo.channelName = s + "_device" + std::to_string(devicesID) +
                                                        "_channel" + std::to_string(number);
                    channelInfo.inputPath = channel["input"].get<std::string>();
                    channelInfo.outputPath = s + "/" + channelInfo.channelName;
                    channelInfo.modelPath = channel["modelPath"].get<std::string>();
                    ArgsParse::argPostPluginPath = channelInfo.pluginPath =  channel["pluginPath"].get<std::string>();
                    channelInfoVec.emplace_back(std::move(channelInfo));
                }
            }
            contextVec.emplace_back(context);
            g_chipChannlMap.emplace(devicesID, channelSize);

        }
    }
    catch (...)
    {
        loge("parse json fail!!!\n");
        return false;
    }
    return true;
}

int main(int argc, char *argv[])
{
    // 1. 命令行解析
    if (ArgsParse::argsParser(argc, argv) == false) {
        return -1;
    }

    // 2. 创建 context 与生成 channelInfo
    std::vector<lynContext_t*> contextVec;
    std::vector<ChannelInfo> channelInfoVec;
    if (ArgsParse::argUsingJson == false) { // 直接根据命令行设置的参数进行配置
        std::string strInputPath = ArgsParse::argInputFilePath;
        std::string strOutputPath = ArgsParse::argOutputPath;
        for (uint32_t i = 0; i < ArgsParse::argChipsVec.size(); ++i) {
            lynContext_t *context = new lynContext_t;
            CHECK_ERR(lynCreateContext(context, ArgsParse::argChipsVec[i]));
            CHECK_ERR(lynRegisterErrorHandler(StreamErrorHandler, nullptr));
            for (uint32_t j = 0; j < ArgsParse::argChannel; ++j) {
                ChannelInfo channelInfo;
                channelInfo.context = context;
                channelInfo.deviceID = ArgsParse::argChipsVec[i];
                channelInfo.channelName = "device" + std::to_string(ArgsParse::argChipsVec[i]) +
                                                    "_channel" + std::to_string(j);
                channelInfo.inputPath = strInputPath;
                channelInfo.outputPath = strOutputPath + "/" + channelInfo.channelName;
                channelInfo.modelPath = ArgsParse::argModelPath;
                channelInfo.pluginPath = ArgsParse::argPostPluginPath;
                channelInfoVec.emplace_back(std::move(channelInfo));
            }
            contextVec.emplace_back(context);
            g_chipChannlMap.emplace(ArgsParse::argChipsVec[i], ArgsParse::argChannel);

        }
    } else { // 解析 JSON 文件进行配置
        if (parseConfigJson(contextVec, channelInfoVec) == false) {
            quick_exit(-1);
        }
    }


    // 3. 为每一个通道创建线程
    std::vector<Channel *> vecChannel;
    for (auto channelInfo : channelInfoVec) {


        Channel *channel = new Channel();

        channel->Init(channelInfo);
        vecChannel.emplace_back(channel);
    }



    for (auto channel : vecChannel) {
        channel->Close();
        delete channel;
        channel = nullptr;
    }

    // 4. 释放资源
    for (auto &devCtx : contextVec) {
        if (devCtx) {
            CHECK_ERR(lynSetCurrentContext(*devCtx));
            CHECK_ERR(lynDestroyContext(*devCtx));
            delete devCtx;
        }
    }

    return 0;
}
