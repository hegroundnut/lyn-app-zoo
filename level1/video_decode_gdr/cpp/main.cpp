/**
 * @file: main.cpp
 * @author: Lynxi SDK Team
 * @brief
 * @version: 1.0
 * @date 2022-10-25
 *
 * Copyright:
 * © 2018 北京灵汐科技有限公司 版权所有。
 * 注意：以下内容均为北京灵汐科技有限公司原创，未经本公司允许，不得转载，否则将视为侵权；对于不遵守此声明或者其他违法使用以下内容者，本公司依法保留追究权。
 * © 2018 Lynxi Technologies Co., Ltd. All rights reserved.
 * NOTICE: All information contained here is, and remains the property of Lynxi.
 * This file can not be copied or distributed without the permission of Lynxi
 * Technologies Co., Ltd.
 */
#include <lyn_api.h>
#include <lyn_vdec_gdr.h>
#include <atomic>
#include <fstream>
#include <iostream>
#include "blockQueue.hpp"
#include "bufferPool.hpp"
#include "util.hpp"
#include "opencv2/opencv.hpp"

std::atomic_int g_totalSendNum(0);
std::atomic_int g_totalRecvNum(0);
std::atomic_int g_runningDecoders(0);
std::chrono::_V2::system_clock::time_point g_start;
std::chrono::_V2::system_clock::time_point g_end;

struct DecoderAttr {
  std::string url;
  lynPixelFormat_t outFmt = LYN_PIX_FMT_NV12;
  lynScale_t scale = SCALE_NONE;
  std::string outputPath;
  int outnumMin = 1;
  int outnumMax = 10;
  int chanId = 0;
  uint32_t repeatNum = 1;
  uint32_t deviceId = 0;
};

struct RecvCbData {
  lynFrame_t frame;
  std::shared_ptr<BufferPool> framePool;
  int recvNum = 0;
  DecoderAttr *attr;
};

class VideoDecoderGdr {
 public:
  void Run(DecoderAttr attr);
  ~VideoDecoderGdr();

 private:
  void SendThreadFunc();
  void RecvThreadFunc();

  DecoderAttr m_attr;
  lynContext_t m_ctx = nullptr;
  std::thread m_sendThread;
  std::thread m_recvThread;
  lynDemuxHandle_t m_demuxHdl = nullptr;
  lynCodecPara_t m_codecPara;
  lynVdecHandle_t m_vdecHdl = nullptr;
  lynVdecAttr_t m_vdecAttr;
  lynVdecOutInfo_t m_vdecOutInfo;
  BlockQueue<int> m_sendQueue;
  int m_sendNum = 0;
};

/**
 * @brief 解码器运行函数
 *
 * @param  attr 运行参数
 */
void VideoDecoderGdr::Run(DecoderAttr attr) {
  m_attr = attr;

  // 1 创建上下文环境
  CHECK_ERR(lynCreateContext(&m_ctx, attr.deviceId));
  CHECK_ERR(lynRegisterErrorHandler(StreamErrorHandler, nullptr));

  // 2 打开解封装器
  CHECK_ERR(lynDemuxOpen(&m_demuxHdl, m_attr.url.c_str(), "-support_gdr"));

  // 3 获取视频信息
  CHECK_ERR(lynDemuxGetCodecPara(m_demuxHdl, &m_codecPara));

  // 4 打开解码器
  m_vdecAttr.codecId = m_codecPara.codecId;
  m_vdecAttr.outputFmt = m_attr.outFmt;
  m_vdecAttr.scale = SCALE_NONE;
  //这里设置4线程软解码，可以根据实现业务负载设置该参数值
  CHECK_ERR(lynVdecOpenGdr(&m_vdecHdl, &m_vdecAttr, 4));

  // 5 获取解码输出图像大小
  CHECK_ERR(lynVdecGetOutInfo(&m_codecPara, &m_vdecAttr, &m_vdecOutInfo));

  // 6 创建发送线程
  m_sendThread = std::thread(&VideoDecoderGdr::SendThreadFunc, this);

  // 7 创建接收线程
  m_recvThread = std::thread(&VideoDecoderGdr::RecvThreadFunc, this);
}

/**
 * @brief 发送线程函数
 *
 */
void VideoDecoderGdr::SendThreadFunc() {
  lynPacket_t pkt;
  bool eos = false;
  int ret;
  int repeat = m_attr.repeatNum;

  // 6.1 设置上下文环境
  CHECK_ERR(lynSetCurrentContext(m_ctx));

  // 6.2 创建解码器发送指令流
  lynStream_t sendStream = nullptr;
  CHECK_ERR(lynCreateStream(&sendStream));
  do {
    // 6.2 从解封装器获取一个包
    ret = lynDemuxReadPacket(m_demuxHdl, &pkt);
    if (ret != 0) {
      repeat--;
      CHECK_ERR(lynDemuxClose(m_demuxHdl));
      if (repeat > 0) {
        CHECK_ERR(
            lynDemuxOpen(&m_demuxHdl, m_attr.url.c_str(), "-support_gdr"));
        m_sendNum = 0;
        continue;
      }
      eos = true;
    }
    pkt.eos = eos;

    // 6.3 发送解码器解码
    CHECK_ERR(lynVdecSendPacketAsync(sendStream, m_vdecHdl, &pkt));
    CHECK_ERR(lynSynchronizeStream(sendStream));

    // 6.4 释放pkt内存，并通知接收线程接收
    if (!eos) {
      CHECK_ERR(lynDemuxFreePacket(&pkt));
      m_sendQueue.put(++m_sendNum);
      g_totalSendNum++;
    } else {
      m_sendQueue.put(-1);
    }

  } while (!eos);

  // 6.5 销毁解码器发送指令流
  CHECK_ERR(lynSynchronizeStream(sendStream));
  CHECK_ERR(lynDestroyStream(sendStream));
}
/**
 * @brief 接收线程函数
 *
 */
void VideoDecoderGdr::RecvThreadFunc() {
  // 7.1 设置接收线程上下文
  CHECK_ERR(lynSetCurrentContext(m_ctx));

  // 7.2 创建解码器接收指令流
  lynStream_t recvStream = nullptr;
  CHECK_ERR(lynCreateStream(&recvStream));

  int recvNum = 0;

  // 7.3 创建解码帧内存池
  auto framePool =
      std::make_shared<BufferPool>(m_vdecOutInfo.predictBufSize, 5);

  do {
    // 7.4 从解码器中获取解码结果
    m_sendQueue.take(recvNum);
    auto cbData = new RecvCbData;
    cbData->frame.eos = recvNum < 0 ? true : false;
    cbData->frame.data = (uint8_t *)framePool->Pop();
    cbData->frame.size = m_vdecOutInfo.predictBufSize;
    cbData->framePool = framePool;
    cbData->recvNum = recvNum;
    cbData->attr = &m_attr;
    CHECK_ERR(lynVdecRecvFrameAsync(recvStream, m_vdecHdl, &cbData->frame));

    // 7.5 在指令执行完成后，将内存归还到内存池
    lynStreamAddAsyncCallback(
        recvStream,
        [](void *data) -> int {
          RecvCbData *cb = (RecvCbData *)data;
          if (cb->recvNum > 0) {
            g_totalRecvNum++;
            if (g_totalRecvNum == 1) {
              g_start = system_clock::now();
            }
          } else {
            g_runningDecoders--;
            if (g_runningDecoders == 0) {
              g_end = system_clock::now();
            }
          }
          if (!cb->attr->outputPath.empty() &&
              cb->recvNum >= cb->attr->outnumMin &&
              cb->recvNum <= cb->attr->outnumMax) {
            uint8_t *hostBuf = (uint8_t *)malloc(cb->frame.size);
            CHECK_ERR(lynMemcpy(hostBuf, cb->frame.data, cb->frame.size,
                                ServerToClient));
            cb->framePool->Push(cb->frame.data);
            char dumpPath[128];
            sprintf(dumpPath, "%sdump_%d_%04d.yuv",
                    cb->attr->outputPath.c_str(), cb->attr->chanId,
                    cb->recvNum);
            CHECK_ERR(DumpFile(hostBuf, cb->frame.size, dumpPath));
            free(hostBuf);
          } else {
            cb->framePool->Push(cb->frame.data);
          }

          delete cb;
          return 0;
        },
        cbData);
  } while (recvNum > 0);

  // 7.6 销毁解码器接收指令流
  CHECK_ERR(lynSynchronizeStream(recvStream));
  CHECK_ERR(lynDestroyStream(recvStream));
  std::cout << std::endl;
}

/**
 * @brief 析构函数
 *
 */
VideoDecoderGdr::~VideoDecoderGdr() {
  if (m_sendThread.joinable()) {
    m_sendThread.join();
  }

  if (m_recvThread.joinable()) {
    m_recvThread.join();
  }

  if (m_vdecHdl != nullptr) {
    CHECK_ERR(lynVdecClose(m_vdecHdl));
  }

  if (m_ctx != nullptr) {
    CHECK_ERR(lynDestroyContext(m_ctx));
  }
}

uint32_t channelNum = 1;

bool argsParser(int argc, char *argv[], DecoderAttr &attr) {
  // get params
  const char *keys =
      "{@inputFile | ../data/MOT16-09.mp4 | input MP4 video file path}"
      "{@outputPath | ../data/| output file path}"
      "{frameNum n | 1,10 | output frame num, eg: num_min,num_max}"
      "{device_id d | 0 | lynxi device id}"
      "{channelCount c | 1 | process channel count}"
      "{repeatCount r | 1 | repeat count}"
      "{help h ? |  | print help information.}";

  cv::CommandLineParser parser(argc, argv, keys);

  if (parser.has("help")) {
    parser.printMessage();
    return false;
  }

  attr.url = parser.get<std::string>(0);
  attr.outputPath = parser.get<std::string>(1);
  sscanf(parser.get<std::string>("frameNum").c_str(), "%d,%d", &attr.outnumMin, &attr.outnumMax);
  attr.deviceId = parser.get<int>("device_id");
  channelNum = parser.get<int>("channelCount");
  attr.repeatNum = parser.get<int>("repeatCount");

  if (!parser.check()) {
    parser.printErrors();
    return false;
  }

  if (attr.url.empty()) {
    std::cout << "input file miss" << std::endl;
    parser.printMessage();
    return false;
  }

  if (attr.outnumMin >= attr.outnumMax || attr.outnumMin == 0 ||
      attr.outnumMax == 0) {
    std::cout << "args error" << std::endl;
    parser.printMessage();
    return false;
  }

  return true;
}

int main(int argc, char *argv[]) {
  DecoderAttr attr;
  if (!argsParser(argc, argv, attr)) {
    return -1;
  }

  std::vector<std::shared_ptr<VideoDecoderGdr>> decoders;
  bool exit = false;

  // 帧率统计
  auto showThread = std::thread([&]() {
    while (!exit) {
      std::this_thread::sleep_for(std::chrono::milliseconds(100));
      printf("send:%d / recv %d \r", g_totalSendNum.load(),
             g_totalRecvNum.load());
      fflush(stdout);
    }
    std::chrono::duration<double> runtime(g_end - g_start);
    printf("totalnum %d time %.2f, rate %.2f fps\n", g_totalRecvNum.load(),
           runtime.count(), g_totalRecvNum.load() / runtime.count());
  });

  // 根据通道数创建多路解码器
  for (uint32_t i = 0; i < channelNum; i++) {
    auto decoder = std::make_shared<VideoDecoderGdr>();
    decoders.push_back(decoder);
    g_runningDecoders++;
    attr.chanId = i;
    decoder->Run(attr);
  }

  decoders.clear();
  exit = true;
  showThread.join();

  return 0;
}
