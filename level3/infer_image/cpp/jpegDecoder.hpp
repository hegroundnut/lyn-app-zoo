/**
 * @file jpegDecoder.hpp
 * @author SDK_TEAM
 * @brief JPEG解码器头文件
 * @version 0.1
 * @date 2022-11-09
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
#include <atomic>
#include <cmath>
#include <future>
#include <sstream>
#include <string>
#include <thread>
#include <dirent.h>
#include <iostream>

// 前向声明
template<typename T>
class BlockQueue;
class FramePool;

// 解码数据结构体，用于解码回调函数内进行数据处理
typedef struct {
    lynFrame_t *pFrame;  // 解码后的数据
    BlockQueue<lynFrame_t *> *pFrameQueue;
    FramePool *pFramePool;
    int*  recvEos;
} DECODE_DATA_T;

struct PktUserData {
    void* data;
    void* inputBufPool;
    uint32_t size;
    uint32_t num;
    int chanId;
};

/**
 *@brief 发送回调函数，归还缓存池
 */
inline int SendPakcetCallbackFunc(void *userData)
{
    PktUserData *pktUserData = (PktUserData *)userData;
    ((BlockQueue<uint8_t *> *)pktUserData->inputBufPool)->put((uint8_t *)pktUserData->data);
    delete pktUserData;
    return 0;
}

// 图像解码类
class JpegDecoder {
   public:
    JpegDecoder() : m_pThread(nullptr) {}

    // 根据图像路径初始化相关信息
    inline void Init(const std::string &inputPath) {
        // 打开解封装句柄
        m_path = inputPath;

        DIR* dir = opendir(m_path.c_str());
     
        if (dir == nullptr) {
            std::cerr << "Error: Unable to open directory" << std::endl;
            return;
        }
     
        struct dirent* entry;
        std::string name;
        while ((entry = readdir(dir)) != nullptr) {
            if (entry->d_type == DT_REG) { // 只获取普通文件 
                std::cout << entry->d_name << std::endl;
                name = m_path + "/" + entry->d_name;
                break;
            }
        }
     
        closedir(dir);

        // 获取图像信息
        bool support;
        lynImageDecPara_t input = {0};
        input.imgUrl = name.c_str();
        input.outputFmt = LYN_PIX_FMT_NV12;
        input.scale = SCALE_NONE;
        input.align = true;
        CHECK_ERR(lynImageGetInfo(&input, &m_imageInfo, &support));

        lynJdecAttr_t attr;
        attr.outputFmt = LYN_PIX_FMT_NV12;
        attr.scale = SCALE_NONE;

        // 打开解码句柄
        CHECK_ERR(lynJdecOpen(&m_hJdecode, &attr));
    }

    inline void GetJpegInfo(lynImageInfo_t *info) {
        *info = m_imageInfo;
    }

    // 反初始化
    inline void UnInit() {
        CHECK_ERR(lynJdecClose(m_hJdecode));
    }

    // 开启线程
    inline void Start(lynContext_t ctx, BlockQueue<lynFrame_t *> &frameQueue,
                     FramePool &framePool, BlockQueue<std::string> &names) {
        if (m_pThread == nullptr) {
            m_pThread = new std::thread(&JpegDecoder::Process, this, ctx,
                                        std::ref(frameQueue), std::ref(framePool), std::ref(names));
        }
    }

    // 等待线程结束
    inline void Stop() {
        if (m_pThread != nullptr) {
            m_pThread->join();
            delete m_pThread;
            m_pThread = nullptr;
        }
    }

   private:
    // 图像解码线程
    inline void RecvThread(lynContext_t ctx,
                          BlockQueue<lynFrame_t *> &frameQueue,
                          FramePool &framePool) {
        CHECK_ERR(lynSetCurrentContext(ctx));
        lynStream_t jdecRecvStream = nullptr;
        CHECK_ERR(lynCreateStream(&jdecRecvStream));

        uint64_t num;
        bool bEos = false;
        m_recvEos = 0;
        
        while (!bEos) {
            bool takeResult = m_sendQueue.take(num, 1000);  // 1s 若拿不到，则忽略；
            if (!takeResult) {
                continue;
            }
            // 发送接收帧
            DECODE_DATA_T *pUserData = new DECODE_DATA_T();
            pUserData->pFrameQueue = &frameQueue;
            pUserData->pFramePool = &framePool;
            pUserData->recvEos = &m_recvEos;
            pUserData->pFrame = framePool.Pop();
            pUserData->pFrame->size = m_imageInfo.output.predictBufSize;
            bEos = (num == UINT64_MAX) ? true : false;

            pUserData->pFrame->eos = bEos;

            if(!bEos){
            CHECK_ERR(lynJdecRecvFrameAsync(jdecRecvStream, m_hJdecode,
                    pUserData->pFrame));
            }

            CHECK_ERR(lynStreamAddAsyncCallback(
                jdecRecvStream,
                [](void *userData) -> lynError_t {
                    DECODE_DATA_T *pUserData = (DECODE_DATA_T *)userData;
                    pUserData->pFrameQueue->put(pUserData->pFrame);
                    delete pUserData;
                    return 0;
                },
                pUserData));
        }
        CHECK_ERR(lynSynchronizeStream(jdecRecvStream));
        CHECK_ERR(lynDestroyStream(jdecRecvStream));
    }

    inline void Process(lynContext_t ctx,
                       BlockQueue<lynFrame_t *> &frameQueue,
                       FramePool &framePool, BlockQueue<std::string> &names) {
        std::cout << "JpegDecoder thread begin" << std::endl;
        CHECK_ERR(lynSetCurrentContext(ctx));

        // 创建解码发送和接收流
        lynStream_t jdecSendStream = nullptr;
        CHECK_ERR(lynCreateStream(&jdecSendStream));

        auto recvThread = std::thread(&JpegDecoder::RecvThread, this, ctx,
                                      std::ref(frameQueue), std::ref(framePool));

        bool bEos = false;
        BlockQueue<uint8_t *> freeBufs;
        uint64_t inputBuf[4];

        uint64_t index = 1;
        uint64_t indexMax = UINT64_MAX - 10;
        for (int i = 0; i < 4; i++)
        {
            inputBuf[i] = (uint64_t)malloc(1920 * 1080 * 3 / 2 * 10);
            freeBufs.put((uint8_t *)inputBuf[i]);
        }

        DIR* dir = opendir(m_path.c_str());
     
        if (dir == nullptr) {
            std::cerr << "Error: Unable to open directory" << std::endl;
            return;
        }
     
        struct dirent* entry;
        std::string name;
        bool isGetImageSize = false;
        uint32_t imageWidth, imageHeight;
        while ((entry = readdir(dir)) != nullptr) {
            if (entry->d_type == DT_REG) { // 只获取普通文件 
                std::cout << entry->d_name << std::endl;
                name = m_path + "/" + entry->d_name;
            }else{
                continue;
            }
     
            lynCodecBuf_t imgBuf = {0};
            //  读图像数据
            FILE *fp = nullptr;
            fp = fopen(name.c_str(), "r");
            if(fp == nullptr)
                std::cout << "fopen error" << std::endl;
            fseek(fp, 0, SEEK_END);
            imgBuf.size = (int)ftell(fp);
            fseek(fp, 0, SEEK_SET);

            freeBufs.take(imgBuf.data);
            int ret = fread(imgBuf.data, 1, imgBuf.size, fp);
            if(ret != imgBuf.size)
                std::cout << "read error" << std::endl;
            fclose(fp);

            //  获取图像信息
            lynImageInfo_t imageInfo = {0};
            lynImageDecPara_t input = {0};
            bool support;
            input.imgUrl = name.c_str();
            input.outputFmt = LYN_PIX_FMT_NV12;
            input.scale = SCALE_NONE;
            input.align = true;
            CHECK_ERR(lynImageGetInfo(&input, &imageInfo, &support));

            if(!support)
            {
                std::cout << "img info " << name.c_str() << " " 
                    << imageInfo.input.width << "x" << imageInfo.input.height
                    << " codec " << imageInfo.input.codecId << " fmt " << imageInfo.input.format
                    << " support " << support << std::endl;
                freeBufs.put(imgBuf.data);
                continue;
            }

            if(!isGetImageSize)
            {

                imageWidth = imageInfo.input.width;
                imageHeight = imageInfo.input.height;
                isGetImageSize = true;
            }
            else
            {
                if(imageWidth != imageInfo.input.width || imageHeight != imageInfo.input.height)
                {
                    std::cout << "image size not same :" << name.c_str() 
                    << "  width:" << imageInfo.input.width 
                    << "  height:" << imageInfo.input.height<< std::endl;
                    freeBufs.put(imgBuf.data);
                    continue;
                }
            }
            // 向解码器发送
            lynPacket_t packet = {0};
            packet.data = imgBuf.data;
            packet.size = imgBuf.size ;

            CHECK_ERR(lynJdecSendPacketAsync(jdecSendStream, m_hJdecode, &packet));

            auto pktUserData = new PktUserData;
            pktUserData->inputBufPool = &freeBufs;
            pktUserData->data = packet.data;

            // 指令执行完归还内存池
            CHECK_ERR(lynStreamAddAsyncCallback(jdecSendStream, SendPakcetCallbackFunc, pktUserData));
            {
                m_sendQueue.put(++index);
                if (index >= indexMax) {
                    std::cout << "reset index!\n";
                    index = 0;
                }
            } 
            names.put(entry->d_name);

        }
        m_sendQueue.put(UINT64_MAX);
        closedir(dir);

        // 图像处理完后退出线程并清理相关资源
        CHECK_ERR(lynSynchronizeStream(jdecSendStream));
        CHECK_ERR(lynDestroyStream(jdecSendStream));
        recvThread.join();
        std::cout << "JpegDecoder thread finished" << std::endl;
    }

   private:
    BlockQueue<uint64_t> m_sendQueue{UINT64_MAX};
    lynJdecHandle_t m_hJdecode;      // 解码句柄
    lynImageInfo_t m_imageInfo;  // 解码输出信息
    std::thread *m_pThread;          // 处理线程
    std::string m_path;
    int  m_recvEos = 0;
}; 