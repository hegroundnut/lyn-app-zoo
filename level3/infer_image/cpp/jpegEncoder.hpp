/**
 * @file jpegEncoder.hpp
 * @author SDK_TEAM
 * @brief JPEG编码器头文件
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
#include <fstream>
#include <iostream>
#include <string>
#include <chrono>
#include <memory>

// 前向声明
class FramePool;

// 编码数据结构体，用于解码回调函数内进行数据处理
typedef struct {
    uint8_t *data;
    FramePool *pFramePool;
} SEND_ENCODE_DATA_T;

// 编码数据结构体，用于编码回调函数内进行数据处理
typedef struct {
    lynPacket_t *pPacket;    // 编码后的数据
    std::string strDstFile;  //输出目标文件
    FramePool *pPacketPool;
} RECV_ENCODE_DATA_T;

// 编码回调处理函数
inline lynError_t OnRecvEncodeCallback(void *pUserData) {
    lynError_t ret = 0;
    uint32_t uiValidSize = 0;
    void *pHostBuf = nullptr;
    FILE *fd = nullptr;
    RECV_ENCODE_DATA_T *pData = (RECV_ENCODE_DATA_T *)pUserData;
    if (pData->pPacket->eos) {  // eos为true时，直接返回,不需要编码
        goto ENCODE_RESULT;
    }

    // 获取编码packet的有效长度
    ret = lynEncGetRemotePacketValidSize(pData->pPacket, &uiValidSize);
    if (ret != 0) {
        std::cout << "lynEncGetRemotePacketValidSize error:" << ret
                  << std::endl;
        goto ENCODE_RESULT;
    }

    pHostBuf = malloc(uiValidSize);

    //将pkt数据从device侧拷回
    ret = lynMemcpy(pHostBuf, pData->pPacket->data, uiValidSize, ServerToClient);
    if (ret != 0) {
        std::cout << "lynMemcpy uiValidSize error: " << ret << std::endl;
        free(pHostBuf);
        return ret;
    }

    fd = fopen(pData->strDstFile.c_str(), "a+");
    if (!fd) {
        std::cout<< "Open output file failed, fileName: " << pData->strDstFile << std::endl;
        return -1;
    }
    fwrite(pHostBuf, 1, uiValidSize, fd);
    fclose(fd);
  
ENCODE_RESULT:
    // 将packet对象还给内存池
    pData->pPacketPool->Push(pData->pPacket->data);

    if (pHostBuf != nullptr) {
        free(pHostBuf);
    }

    delete pData;
    return ret;
}

// 图像编码类
class JpegEncoder {
   protected:
    lynStream_t m_SendStream;        // 图像编码发送流
    lynStream_t m_RecvStream;        // 图像编码接收流
    FramePool *m_pSendPool;          // 图像编码发送对象池
    FramePool *m_pRecvPool;          // 图像编码接收对象池
    lynJencHandle_t m_hJencode;      // 图像编码句柄
    lynEvent_t m_event;
    std::string m_strPath;
    std::chrono::steady_clock::time_point m_logPrintTime;

   public:
    JpegEncoder() {}

    // 根据解码输出图像信息和图像保存路径进行初始化
    inline void Init(lynImageInfo_t info, std::string strPath, 
        FramePool *sendPool, FramePool *recvPool) {
        // 创建图像编码流以及对象池
        CHECK_ERR(lynCreateStream(&m_SendStream));
        CHECK_ERR(lynCreateStream(&m_RecvStream));
        CHECK_ERR(lynCreateEvent(&m_event));
        m_pSendPool = sendPool;
        m_pRecvPool = recvPool;

        m_strPath = strPath;

        //编码参数设置
        lynJencAttr_t attr;
        attr.inputFormat = LYN_PIX_FMT_NV12;
        attr.width = info.output.width;
        attr.height = info.output.height;
        attr.jpegQuality = 80;

        //打开JPEG编码器
        CHECK_ERR(lynJencOpen(&m_hJencode, &attr));
    }

    // 反初始化
    inline void UnInit() {
        // 关闭编码句柄以及相关流并清理相关资源
        CHECK_ERR(lynSynchronizeStream(m_SendStream));
        CHECK_ERR(lynSynchronizeStream(m_RecvStream));
        CHECK_ERR(lynJencClose(m_hJencode));
        CHECK_ERR(lynDestroyStream(m_SendStream));
        CHECK_ERR(lynDestroyStream(m_RecvStream));
        CHECK_ERR(lynDestroyEvent(m_event));
    }

    inline void WaitForStream(lynStream_t stream) {
        //
        CHECK_ERR(lynRecordEvent(stream, m_event));
        CHECK_ERR(lynStreamWaitEvent(m_SendStream, m_event));
    }

    inline void EncodeImage(lynFrame_t *frame, std::string path) {
        // 发送编码
        SEND_ENCODE_DATA_T *pSendEncData = new SEND_ENCODE_DATA_T();
        pSendEncData->pFramePool = m_pSendPool;
        pSendEncData->data = frame->data;
        bool bEos = frame->eos;
        CHECK_ERR(lynJencSendFrameAsync(m_SendStream, m_hJencode, frame));
        CHECK_ERR(lynStreamAddAsyncCallback(
            m_SendStream,
            [](void *userData) -> lynError_t {
                SEND_ENCODE_DATA_T *pUserDataIn =
                    static_cast<SEND_ENCODE_DATA_T *>(userData);
                pUserDataIn->pFramePool->Push(pUserDataIn->data);
                delete pUserDataIn;
                return 0;
            },
            pSendEncData));

        // 发送接收编码
        RECV_ENCODE_DATA_T *pEncodeData = new RECV_ENCODE_DATA_T();
        pEncodeData->strDstFile = m_strPath + path;
        pEncodeData->pPacket = m_pRecvPool->Pop();
        pEncodeData->pPacket->eos = bEos;
        pEncodeData->pPacketPool = m_pRecvPool;

        CHECK_ERR(
            lynJencRecvPacketAsync(m_RecvStream, m_hJencode, pEncodeData->pPacket));
        CHECK_ERR(lynStreamAddAsyncCallback(m_RecvStream, OnRecvEncodeCallback,
                                            pEncodeData));
    }
}; 