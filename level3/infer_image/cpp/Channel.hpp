/**
 * @file Channel.hpp
 * @author SDK_TEAM
 * @brief
 * @version 0.1
 * @date 2022-12-01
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

#include "batchMem.hpp"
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
#include "resnet50Lib.h"
#include <iostream>
#include <lyn_api.h>
#include <lyn_plugin.h>
#include <unistd.h>
#include <regex>


typedef struct {
    BatchMemPool *pIpePool;     // IPE 内存池对象
    BatchMem *pIpeBuffer;       // IPE 批量内存对象
    void *apuBuffer;            // APU 推理结果地址
    BufferPool *apuBufferPool;  // APU BufferPool
    FrameRater *pFrameRater;    // 帧率计算
} PLUGIN_DATA_T;


// 设备context结构体，用于设备对应的相关资源存储
typedef struct {
    lynContext_t ctx;        // context 句柄
    const char *pModelPath;  // 模型路径
} DEVICE_CONTEXT_T;

struct ChannelInfo {
    std::string inputPath;
    std::string outputPath;
    std::string channelName;
    std::string modelPath;
    std::string pluginPath;
    int deviceID;
    lynContext_t *context;

};



struct Channel {
    std::string m_path = "";
    JpegDecoder m_decoder;
    FramePool *m_framePool;            //三种模式下公用的对象池
    lynContext_t* m_context;
    lynImageInfo_t m_jpegInfo;
    std::thread *m_thread;
    std::string m_channelName;

    Channel()
    {
    }

    ~Channel()
    {
        if (m_framePool) {
            CHECK_ERR(lynSetCurrentContext(*m_context));
            delete m_framePool;
        }
    }

    bool Init(ChannelInfo &channelInfo)
    {
        m_channelName = channelInfo.channelName;
        m_context = channelInfo.context;

        m_thread = new std::thread(&Channel::ThreadFunc, this, channelInfo);
        return true;
    }

    void Close()
    {
        if (m_thread != nullptr) {
            m_thread->join();
            delete m_thread;
            m_thread = nullptr;
        }
    }

    void ThreadFunc(ChannelInfo channelInfo)
    {
        CHECK_ERR(lynSetCurrentContext(*channelInfo.context));

        // 1. 加载模型
        ModelInfo modelInfo;
        modelInfo.LoadModelByPath(channelInfo.modelPath.c_str());

        // 2. 初始化图像解码类，并获取输出信息

        JpegDecoder jpegDecoder;
        jpegDecoder.Init(channelInfo.inputPath);
        lynImageInfo_t jpegInfo;
        jpegDecoder.GetJpegInfo(&jpegInfo);
        m_jpegInfo = jpegInfo;
        uint32_t nJdecOutSize = jpegInfo.output.predictBufSize;

        // 3. 创建 stream 与 event
        lynStream_t ipeStream = nullptr;
        lynStream_t apuStream = nullptr;
        lynStream_t postStream = nullptr;
        CHECK_ERR(lynCreateStream(&ipeStream));
        CHECK_ERR(lynCreateStream(&apuStream));
        CHECK_ERR(lynCreateStream(&postStream));
        lynEvent_t ipeEvent = nullptr;
        lynEvent_t apuEvent = nullptr;
        CHECK_ERR(lynCreateEvent(&ipeEvent));
        CHECK_ERR(lynCreateEvent(&apuEvent));

        // 4. 创建各个资源池，避免重复申请与释放
        void *apuBuffer;
        BufferPool apuBufferPool(modelInfo.outputSize * modelInfo.batchSize, 5);
        BatchMem *pIpeOutBuf = nullptr;
        BatchMemPool oIpeOutMemPool(false, modelInfo.inputSize, modelInfo.batchSize, 5);
        BlockQueue<lynFrame_t *> blockQueue(5);
        m_framePool = new FramePool(nJdecOutSize, 5);
        FramePool jencRecvFramePool(nJdecOutSize, 5);

        // 5. 开启解码线程
        BlockQueue<std::string> m_nameQueue{UINT64_MAX};
        jpegDecoder.Start(*channelInfo.context, std::ref(blockQueue), std::ref(*m_framePool),std::ref(m_nameQueue));
   
        FrameRater frameRate(channelInfo.channelName);
        frameRate.SetInterval(1);

        // 6. 加载 Plugin, 并设置后处理参数
        lynPlugin_t plugin;
        std::string m_pluginPath = channelInfo.pluginPath;
        CHECK_ERR(lynPluginRegister(&plugin, m_pluginPath.c_str()));

        ResNetPostInfo para;
        para.imgFmt = LYN_PIX_FMT_NV12;
        para.imgDataW = jpegInfo.output.width;
        para.imgDataH = jpegInfo.output.height;
        para.apuOutSize = modelInfo.outputSize;


        // 7. 初始化 IPE 处理类
        IpeParamModel ipeParam(modelInfo.width, modelInfo.height);
        ipeParam.SetImgInfo(jpegInfo.output.width, jpegInfo.output.height, LYN_PIX_FMT_NV12);

        // 8.  图像编码
        JpegEncoder *jpegEncoder = nullptr;


        jpegEncoder = new JpegEncoder;
        jpegEncoder->Init(jpegInfo, channelInfo.outputPath, m_framePool, &jencRecvFramePool);

        bool bEos = false;
        int iBatchIndex = 0;
        while (!bEos) {

            // 9. 取出一个解码 Frame
            lynFrame_t *pFrameTmp;
            int ret = blockQueue.take(pFrameTmp);
            if (!ret) {
                continue;
            }

            bEos = pFrameTmp->eos;

            std::string path = "";
            ret = m_nameQueue.take(path);

            if (iBatchIndex == 0) {
                pIpeOutBuf = oIpeOutMemPool.GetBatchMem();
            }

            // 10. IPE 处理
            ipeParam.CalcParam(ipeStream, pFrameTmp->data, pIpeOutBuf->GetElement());

            ++iBatchIndex;

            // 11. IPE输出满了或是最后一个包，进行apu处理
            if (iBatchIndex == modelInfo.batchSize || bEos) {
                CHECK_ERR(lynRecordEvent(ipeStream, ipeEvent));
                CHECK_ERR(lynStreamWaitEvent(apuStream, ipeEvent));
                apuBuffer = apuBufferPool.Pop();
                // 12. 调用 APU 推理接口
                CHECK_ERR(lynExecuteModelAsync(apuStream, modelInfo.model, pIpeOutBuf->Buffer(),
                                               apuBuffer, modelInfo.batchSize));

                // 13. 在 APU 推理完之后，调用 Plugin 进行后处理
                CHECK_ERR(lynRecordEvent(apuStream, apuEvent));
                CHECK_ERR(lynStreamWaitEvent(postStream, apuEvent));


                para.imgData = pFrameTmp->data;
                para.apuOut = apuBuffer;
                CHECK_ERR(lynPluginRunAsync(postStream, plugin, "LynResNet50Process",
                        &para, sizeof(para)));
                

                PLUGIN_DATA_T *callbackData = new PLUGIN_DATA_T;
                callbackData->pIpeBuffer = pIpeOutBuf;
                callbackData->pIpePool = &oIpeOutMemPool;
                callbackData->apuBuffer = apuBuffer;
                callbackData->apuBufferPool = &apuBufferPool;
                callbackData->pFrameRater = &frameRate;

                auto callback = [](void *para) -> lynError_t {
                    PLUGIN_DATA_T *callbackData = (PLUGIN_DATA_T *) para;
                    callbackData->pFrameRater->AddFrame(1);
                    callbackData->apuBufferPool->Push(callbackData->apuBuffer);
                    callbackData->pIpePool->PutBatchMem(callbackData->pIpeBuffer);
                    delete callbackData;
                    return 0;
                };
                lynStreamAddAsyncCallback(postStream, callback, callbackData);

                // 图像编码
                pFrameTmp->eos = bEos;
                jpegEncoder->WaitForStream(postStream);
                jpegEncoder->EncodeImage(pFrameTmp, path);

                iBatchIndex = 0;
            }
        }

        // 14. 等待流中事件处理完，并销毁资源
        CHECK_ERR(lynSynchronizeStream(ipeStream));
        CHECK_ERR(lynSynchronizeStream(apuStream));
        CHECK_ERR(lynSynchronizeStream(postStream));
        CHECK_ERR(lynDestroyStream(ipeStream));
        CHECK_ERR(lynDestroyStream(apuStream));
        CHECK_ERR(lynDestroyStream(postStream));
        CHECK_ERR(lynDestroyEvent(ipeEvent));
        CHECK_ERR(lynDestroyEvent(apuEvent));
        CHECK_ERR(lynPluginUnregister(plugin));  // Unregister plugin


        jpegEncoder->UnInit();
        delete jpegEncoder;
        jpegEncoder = nullptr;


        jpegDecoder.Stop();
        jpegDecoder.UnInit();
        modelInfo.UnLoadModel();
    }
};
