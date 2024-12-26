/**
 * @file ipeOcrParam.h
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
#include <iostream>
#include "ipeParam.h"
#include "util.hpp"

class IpeParamContain : public IpeParamBase {
 public:
  IpeParamContain(int iModelWidth, int iModelHeight)
      : IpeParamBase(iModelWidth, iModelHeight) {}
  ~IpeParamContain() {}

  /**
   * @brief contain IPE 处理
   *
   * @param  stream IPE 操作插入的流
   * @param  inputData 待处理的数据
   * @param  outputData IPE 处理之后的数据
   */
  virtual void CalcParam(lynStream_t stream, void *inputData,
                         void *outputData) {
    // 结构体reset
    CHECK_ERR(lynIpeResetPicDesc(m_oPicDescIn));
    CHECK_ERR(lynIpeResetPicDesc(m_oPicDescOut));
    CHECK_ERR(lynIpeResetConfigDesc(m_oConfigDesc));
    CHECK_ERR(lynIpeSetInputPicDesc(m_oPicDescIn, inputData, m_iImgWidth,
                                    m_iImgHeight, m_format));
    CHECK_ERR(lynIpeSetOutputPicData(m_oPicDescOut, outputData));

    CHECK_ERR(lynIpeSetC2CConfig(m_oConfigDesc, LYN_PIX_FMT_RGB24, 0));
    CHECK_ERR(
        lynIpeSetResizeConfig(m_oConfigDesc, m_iResizeWidth, m_iResizeHeight));
    CHECK_ERR(lynIpeSetPadConfig(m_oConfigDesc, m_iPadY, m_iPadX, m_iPadY,
                                 m_iPadX, 114, 114, 114));
    

    CHECK_ERR(
        lynIpeCalOutputPicDesc(m_oPicDescOut, m_oPicDescIn, m_oConfigDesc, 0));
    CHECK_ERR(
        lynIpeProcessAsync(stream, m_oPicDescIn, m_oPicDescOut, m_oConfigDesc));
  }

  virtual void SetImgInfo(int32_t width, int32_t height,
                          lynPixelFormat_t format) {
    m_scale = (double)width / (double)m_iModelWidth > (double)height / (double)m_iModelHeight
                  ? (double)width / (double)m_iModelWidth : (double)height / (double)m_iModelHeight;
    m_iResizeWidth = int(width / m_scale) & ~1;
    m_iResizeHeight = int(height / m_scale) & ~1;
    if (m_iResizeWidth > 1920) {
      m_iResizeWidth = 1920;
    }
    if (m_iResizeHeight > 1080) {
      m_iResizeHeight = 1080;
    }

    m_iPadX = (m_iModelWidth - m_iResizeWidth) / 2;    //
    m_iPadY = (m_iModelHeight - m_iResizeHeight) / 2;  //

    IpeParamBase::SetImgInfo(width, height, format);
  }

 private:
  // 图片resize参数
  int m_iResizeWidth = 0;
  int m_iResizeHeight = 0;
  // 图片填充参数
  int m_iPadX = 0;
  int m_iPadY = 0;
  double m_scale;
};

class IpeParamFixH : public IpeParamBase {
 public:
  IpeParamFixH(int iModelWidth, int iModelHeight)
      : IpeParamBase(iModelWidth, iModelHeight) {}
  ~IpeParamFixH() {}

  /**
   * @brief fix h IPE 处理
   *
   * @param  stream IPE 操作插入的流
   * @param  inputData 待处理的数据
   * @param  outputData IPE 处理之后的数据
   */
  virtual void CalcParam(lynStream_t stream, void *inputData,
                         void *outputData) {
    // 结构体reset
    CHECK_ERR(lynIpeResetPicDesc(m_oPicDescIn));
    CHECK_ERR(lynIpeResetPicDesc(m_oPicDescOut));
    CHECK_ERR(lynIpeResetConfigDesc(m_oConfigDesc));
    CHECK_ERR(lynIpeSetInputPicDesc(m_oPicDescIn, inputData, m_iImgWidth,
                                    m_iImgHeight, m_format));
    CHECK_ERR(lynIpeSetOutputPicData(m_oPicDescOut, outputData));

    CHECK_ERR(lynIpeSetC2CConfig(m_oConfigDesc, LYN_PIX_FMT_RGB24, 0));
    CHECK_ERR(
        lynIpeSetResizeConfig(m_oConfigDesc, m_iResizeWidth, m_iResizeHeight));
    CHECK_ERR(lynIpeSetPadConfig(m_oConfigDesc, 0, m_iPadX, m_iPadY,
                                 0, 0, 0, 0));

    CHECK_ERR(
        lynIpeCalOutputPicDesc(m_oPicDescOut, m_oPicDescIn, m_oConfigDesc, 0));
    CHECK_ERR(
        lynIpeProcessAsync(stream, m_oPicDescIn, m_oPicDescOut, m_oConfigDesc));
  }

  virtual void SetImgInfo(int32_t width, int32_t height,
                          lynPixelFormat_t format) {
    m_scale = (double)width / height;
    m_iResizeWidth = std::min((int)(m_scale * m_iModelHeight), m_iModelWidth);
    m_iResizeHeight = m_iModelHeight;

    m_iPadX = m_iModelWidth - m_iResizeWidth;
    m_iPadY = m_iModelHeight - m_iResizeHeight;

    IpeParamBase::SetImgInfo(width, height, format);
  }

 private:
  // 图片resize参数
  int m_iResizeWidth = 0;
  int m_iResizeHeight = 0;
  // 图片填充参数
  int m_iPadX = 0;
  int m_iPadY = 0;
  double m_scale;
};
