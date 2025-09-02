# -*- coding: utf-8 -*-
"""
 * @file process.py
 * @author SDK_TEAM
 * @brief
 * @version 0.1
 * @date 2023-8-14
 * Copyright:
 * © 2018 北京灵汐科技有限公司 版权所有。
 * 注意：以下内容均为北京灵汐科技有限公司原创，未经本公司允许，不得转载，否则将视为侵权；对于不遵守此声明或者其他违法使用以下内容者，本公司依法保留追究权。
 * © 2018 Lynxi Technologies Co., Ltd. All rights reserved.
 * NOTICE: All information contained here is, and remains the property of Lynxi. This file can not
 * be copied or distributed without the permission of Lynxi Technologies Co., Ltd.
"""

import json
import math
import multiprocessing
import queue
import sys
import os
sys.path.append('../../../')
import common.python.common as common
from common.python.callback_data_struct import *
from common.python.blockqueue import block_queue
from abc import abstractmethod
from typing import List, Tuple, Union
import time
import numpy as np
import pylynchipsdk as sdk
import copy
import common.python.bufferpool as bufferpool
import threading
import random
import ctypes
from ctypes import *

def set_crop_data(input_width, input_height, model_width, model_height):
    scale = 0.875
    width = int(input_width * 0.875)
    if input_width > input_height:
        width = int(input_height * 0.875) 
    
    width = set_even(width)

    crop_x = (input_width - width) /2
    crop_y = (input_height - width) /2

    crop_x  = set_even(crop_x)
    crop_y = set_even(crop_y)
    return int(crop_x), int(crop_y), int(width), int(width)
class process:
    def __init__(self, attr: infer_process_attr) -> None:
        self.attr = ""
        self.__ctx = ""
        self.__send_thread = ""
        self.__recv_thread = ""
        self.__ipe_thread = ""
        self.__jdec_hdl = ""
        self.__jdec_attr = sdk.lyn_vdec_attr_t()
        self.__send_queue = block_queue()
        self.__name_queue = block_queue()
        self.__ipe_queue = block_queue()
        # 创建上下文环境
        self.attr = copy.copy(attr)
        self.image_info = ""
        self.__ctx, ret = sdk.lyn_create_context(self.attr.device_id)
        common.error_check(ret, "create context")
        ret = sdk.lyn_register_error_handler(common.default_stream_error_handle)
        common.error_check(ret, "lyn_register_error_handler")

        # 打开解码器
        self.init_decoder()

        # 注册plugin，打开模型
        self.plugin, ret = sdk.lyn_plugin_register(self.attr.plugin_path)
        common.error_check(ret, "lyn_plugin_register")
        self.__model, ret = sdk.lyn_load_model(self.attr.model_path)
        common.error_check(ret, "lyn_load_model")
        # 创建stream、event和ipe desc
        self.send_stream, ret = sdk.lyn_create_stream()
        common.error_check(ret, "lyn_create_stream")
        self.recv_stream, ret = sdk.lyn_create_stream()
        common.error_check(ret, "lyn_create_stream")
        self.ipe_stream, ret = sdk.lyn_create_stream()
        common.error_check(ret, "lyn_create_stream")
        self.apu_stream, ret = sdk.lyn_create_stream()
        common.error_check(ret, "lyn_create_stream")
        self.plugin_stream, ret = sdk.lyn_create_stream()
        common.error_check(ret, "lyn_create_stream")
        self.jenc_recv_stream, ret = sdk.lyn_create_stream()
        common.error_check(ret, "lyn_create_stream")
        self.jenc_send_stream, ret = sdk.lyn_create_stream()
        common.error_check(ret, "lyn_create_stream")
        self.ipe_event, ret = sdk.lyn_create_event()
        common.error_check(ret, "lyn_create_event")
        self.apu_event, ret = sdk.lyn_create_event()
        common.error_check(ret, "lyn_create_event")
        self.plugin_event, ret = sdk.lyn_create_event()
        common.error_check(ret, "lyn_create_event")
        self.ipe_input_desc, ret = sdk.lyn_ipe_create_pic_desc()
        common.error_check(ret, "lyn_ipe_create_pic_desc ipe_input_desc")
        self.ipe_output_desc, ret = sdk.lyn_ipe_create_pic_desc()
        common.error_check(ret, "lyn_ipe_create_pic_desc ipe_output_desc")
        self.ipe_config, ret = sdk.lyn_ipe_create_config_desc()
        common.error_check(ret, "lyn_ipe_create_config_desc")
        ret = sdk.lyn_ipe_reset_pic_desc(self.ipe_input_desc)
        common.error_check(ret, "lyn_ipe_reset_pic_desc")
        ret = sdk.lyn_ipe_reset_pic_desc(self.ipe_output_desc)
        common.error_check(ret, "lyn_ipe_reset_pic_desc")
        ret = sdk.lyn_ipe_reset_config_desc(self.ipe_config)
        common.error_check(ret, "lyn_ipe_reset_config_desc")
        # 获取模型信息
        self.model_desc, ret = sdk.lyn_model_get_desc(self.__model)
        common.error_check(ret, "lyn_model_get_desc")
        self.batch_size = self.model_desc.inputTensorAttrArray[0].batchSize
        self.model_width = self.model_desc.inputTensorAttrArray[0].dims[2]
        self.model_height = self.model_desc.inputTensorAttrArray[0].dims[1]

        self.ipe_output_size = (
            self.model_width
            * self.model_height
            * self.model_desc.inputTensorAttrArray[0].dims[3]
        )
        self.apu_output_size = self.model_desc.outputDataLen
        self.attr.width = self.image_info.output.width
        self.attr.height = self.image_info.output.height
        self.batch_size = 1
        # 创建对象池
        self.ipe_output_mem_pool = bufferpool.buffer_pool(
            self.ipe_output_size * self.batch_size, 5
        )
        self.apu_output_mem_pool = bufferpool.buffer_pool(
            self.apu_output_size * self.batch_size, 5
        )
        self.jenc_recv_pool = bufferpool.buffer_pool(
            self.image_info.output.predict_buf_size, 5
        )

        # 设置编码参数

        jenc_attr = sdk.lyn_jenc_attr_t()

        jenc_attr.width = self.image_info.output.width
        jenc_attr.height = self.image_info.output.height

        jenc_attr.input_format = sdk.lyn_pixel_format_t.LYN_PIX_FMT_NV12
        jenc_attr.jpeg_quality = 80
        self.jenc_handle, ret = sdk.lyn_jenc_open(jenc_attr)
        common.error_check(ret, "lyn_jenc_open")

        self.log_print_time = time.time()


    def init_decoder(self):
        folder_path = self.attr.url
        files = [f for f in os.listdir(folder_path)  if os.path.isfile(os.path.join(folder_path,  f))]
        
        if not files:
            print("目录中没有文件。")
            return 
        
        # 随机选择一个文件 
        selected_file = random.choice(files) 
        file_path = os.path.join(folder_path,  selected_file)


        sdk.lyn_set_current_context(self.__ctx)
        self.__jdec_attr = sdk.lyn_jdec_attr_t()
        self.__jdec_attr.output_fmt = sdk.lyn_pixel_format_t.LYN_PIX_FMT_NV12
        self.__jdec_attr.scale = sdk.lyn_scale_t.SCALE_NONE
        self.__jdec_hdl, ret = sdk.lyn_jdec_open(self.__jdec_attr)
        common.error_check(ret, "lyn_jdec_open")


        para = sdk.lyn_image_dec_para_t()
        para.img_url = file_path
        para.scale = sdk.lyn_scale_t.SCALE_NONE
        para.output_fmt = sdk.lyn_pixel_format_t.LYN_PIX_FMT_NV12
        para.align = True

        self.image_info, support, ret = sdk.lyn_image_get_info(para)
        self.frame_pool = bufferpool.buffer_pool(self.image_info.output.predict_buf_size, 5)
        self.attr.width = self.image_info.output.width
        self.attr.height = self.image_info.output.height

    def send_thread_func(self, cancel_flag):
        # 设置上下文环境 创建发送stream
        sdk.lyn_set_current_context(self.__ctx)
        eos = False

        # 获取文件夹下的所有文件和文件夹 
        folder_path = self.attr.url
        all_files = os.listdir(folder_path) 
        
        # 过滤出文件 
        files = [f for f in all_files if os.path.isfile(os.path.join(folder_path,  f))]
        
        # 输出文件列表 
        for file in files:
            file_path = os.path.join(folder_path,  file)
            np_jpg = np.fromfile(file_path, dtype=np.byte)
            in_buffer_size = np_jpg.itemsize * np_jpg.size
            np_jpg_ptr = sdk.lyn_numpy_to_ptr(np_jpg)


            pkt = sdk.lyn_packet_t()
            pkt.size = in_buffer_size
            pkt.data = np_jpg_ptr
            # 发送给解码器解码
            ret = sdk.lyn_jdec_send_packet_async(self.send_stream, self.__jdec_hdl, pkt)
            common.error_check(ret, "lyn_jdec_send_packet_async")
            ret = sdk.lyn_synchronize_stream(self.send_stream)
            common.error_check(ret, "lyn_synchronize_stream")

            self.__send_queue.put(eos)
            self.__name_queue.put(file)
            if cancel_flag.value:
                return
        eos = True
        self.__send_queue.put(eos)
        self.__name_queue.put("")

    def recv_thread_func(self, cancel_flag):
        # 设置上下文环境 创建接收stream
        sdk.lyn_set_current_context(self.__ctx)

        eos = False
        while not eos:
            eos = self.__send_queue.take()
        
            cb_data = recv_cb_data()
            cb_data.frame.eos = eos
            cb_data.frame.size =  self.image_info.output.predict_buf_size
            cb_data.frame_pool = self.frame_pool
            cb_data.attr = self.attr
            cb_data.block_queue = self.__ipe_queue

            if eos:
                ret = sdk.lyn_stream_add_async_callback(self.recv_stream, recv_frame_cb, cb_data)
                common.error_check(ret, "lyn_stream_add_async_callback")
                return

            cb_data.frame.data = self.frame_pool.pop()
            
            # 插入接收指令，并添加接收完成回调函数
            ret = sdk.lyn_jdec_recv_frame_async(
                self.recv_stream, self.__jdec_hdl, cb_data.frame
            )
            common.error_check(ret, "lyn_jdec_recv_frame_async")
            ret = sdk.lyn_stream_add_async_callback(
                self.recv_stream, recv_frame_cb, cb_data
            )
            common.error_check(ret, "lyn_stream_add_async_callback")
            if cancel_flag.value:
                return

    def ipe_thread_func(self, cancel_flag):
        # 设置上下文环境 创建ipe stream
        sdk.lyn_set_current_context(self.__ctx)
        eos = False
        while not eos:
            cb_data = self.__ipe_queue.take()

            eos = cb_data.frame.eos
            
            if eos:
                return
            ipe_out_data = self.ipe_process(cb_data)
            apu_output_data = self.apu_process(ipe_out_data)
            self.plugin_process(apu_output_data, cb_data)

            self.encode_process(cb_data)


    def ipe_process(self, cb_data: framepool_cb_data):
        sdk.lyn_set_current_context(self.__ctx)
        ipe_out_data = self.ipe_output_mem_pool.pop()
        # 设置ipe输入
        ret = sdk.lyn_ipe_set_input_pic_desc(
            self.ipe_input_desc,
            cb_data.frame.data,
            self.image_info.output.width,
            self.image_info.output.height,
            self.__jdec_attr.output_fmt,
        )
        common.error_check(ret, "lyn_ipe_set_input_pic_desc")
        ret = sdk.lyn_ipe_set_output_pic_data(
            self.ipe_output_desc, ipe_out_data)
        common.error_check(ret, "lyn_ipe_set_output_pic_data")
        ret = sdk.lyn_ipe_set_resize_config(
            self.ipe_config, self.model_width, self.model_height
        )
        common.error_check(ret, "lyn_ipe_set_resize_config")

        x, y, w, h = set_crop_data(self.image_info.output.width, self.image_info.output.height,
            self.model_width, self.model_height)
        ret = sdk.lyn_ipe_set_crop_config(
            self.ipe_config, x, y, w, h
        )
        ret = sdk.lyn_ipe_set_c2c_config(
            self.ipe_config, sdk.lyn_pixel_format_t.LYN_PIX_FMT_RGB24, 0
        )
        common.error_check(ret, "lyn_ipe_set_c2c_config")
        ret = sdk.lyn_ipe_cal_output_pic_desc(
            self.ipe_output_desc, self.ipe_input_desc, self.ipe_config, 0
        )
        common.error_check(ret, "lyn_ipe_cal_output_pic_desc")
        ret = sdk.lyn_ipe_process_async(
            self.ipe_stream, self.ipe_input_desc, self.ipe_output_desc, self.ipe_config
        )
        common.error_check(ret, "lyn_ipe_process_async")

        return ipe_out_data

    def get_channel_info(self) -> str:
        return f"{self.attr.device_id}_{self.attr.chan_id}"

    def apu_process(self, ipe_out_data):
        # 等待IPE处理完成
        ret = sdk.lyn_record_event(self.ipe_stream, self.ipe_event)
        common.error_check(ret, "lyn_record_event")
        ret = sdk.lyn_stream_wait_event(self.apu_stream, self.ipe_event)
        common.error_check(ret, "lyn_stream_wait_event")
        apu_output_data = self.apu_output_mem_pool.pop()
        ret = sdk.lyn_execute_model_async(
            self.apu_stream,
            self.__model,
            ipe_out_data,
            apu_output_data,
            self.batch_size,
        )
        common.error_check(ret, "lyn_execute_model_async")
        ret = sdk.lyn_stream_add_async_callback(
            self.apu_stream,
            free_to_pool_callback,
            [self.ipe_output_mem_pool, ipe_out_data],
        )
        common.error_check(ret, "lyn_stream_add_async_callback")
        common.print_frame_rate(self.get_channel_info())
        return apu_output_data

    # 由具体的子类完成
    @abstractmethod
    def plugin_process(self, apu_output_data, cb_data):
        pass

    def encode_process(self, cb_data: cb_data):
        # 在 plugin 处理完之后，进行编码操作
        ret = sdk.lyn_record_event(self.plugin_stream, self.plugin_event)
        common.error_check(ret, "lyn_record_event")
        ret = sdk.lyn_stream_wait_event(self.jenc_send_stream, self.plugin_event)
        common.error_check(ret, "lyn_stream_wait_event")

        ret = sdk.lyn_jenc_sendframe_async(
            self.jenc_send_stream, self.jenc_handle, cb_data.frame
        )
        common.error_check(ret, "lyn_jenc_sendframe_async")

        enc_packet = sdk.lyn_packet_t()
        enc_packet.size = self.image_info.output.predict_buf_size
        enc_packet.eos = cb_data.frame.eos
        enc_packet.data = self.jenc_recv_pool.pop()
        encode_data = save_file_cb_data()
        encode_data.packet = enc_packet
        encode_data.recv_pool = self.jenc_recv_pool
        encode_data.file_path = self.attr.output_path + "/" + self.__name_queue.take() 
        encode_data.output_path = encode_data.file_path
        encode_data.encode = self
        ret = sdk.lyn_stream_add_async_callback(
            self.jenc_send_stream,
            free_to_pool_callback,
            [cb_data.frame_pool, cb_data.frame.data],
        )
        common.error_check(ret, "lyn_stream_add_async_callback")
        ret = sdk.lyn_jenc_recvpacket_async(
            self.jenc_recv_stream, self.jenc_handle, enc_packet
        )
        common.error_check(ret, "lyn_jenc_recvpacket_async")
        ret = sdk.lyn_stream_add_async_callback(
            self.jenc_recv_stream, save_file_cb, encode_data
        )
        common.error_check(ret, "lyn_stream_add_async_callback")

    def run(self, cancel_flag):
        # 开启发送线程
        self.__send_thread = threading.Thread(
            target=self.send_thread_func, args=(cancel_flag,)
        )
        self.__send_thread.start()

        # 开启接收线程
        self.__recv_thread = threading.Thread(
            target=self.recv_thread_func, args=(cancel_flag,)
        )
        self.__recv_thread.start()

        # 开启图像处理和推理线程
        self.__ipe_thread = threading.Thread(
            target=self.ipe_thread_func, args=(cancel_flag,)
        )
        self.__ipe_thread.start()

    def close(self):
        if self.__send_thread.is_alive():
            self.__send_thread.join()
        if self.__recv_thread.is_alive():
            self.__recv_thread.join()
        if self.__ipe_thread.is_alive():
            self.__ipe_thread.join()

        ret = sdk.lyn_synchronize_stream(self.send_stream)
        common.error_check(ret, "lyn_synchronize_stream")
        ret = sdk.lyn_synchronize_stream(self.recv_stream)
        common.error_check(ret, "lyn_synchronize_stream")
        ret = sdk.lyn_synchronize_stream(self.ipe_stream)
        common.error_check(ret, "lyn_synchronize_stream")
        ret = sdk.lyn_synchronize_stream(self.apu_stream)
        common.error_check(ret, "lyn_synchronize_stream")
        ret = sdk.lyn_synchronize_stream(self.plugin_stream)
        common.error_check(ret, "lyn_synchronize_stream")
        ret = sdk.lyn_synchronize_stream(self.jenc_recv_stream)
        common.error_check(ret, "lyn_synchronize_stream")
        ret = sdk.lyn_synchronize_stream(self.jenc_send_stream)
        common.error_check(ret, "lyn_synchronize_stream")

        ret = sdk.lyn_destroy_stream(self.send_stream)
        common.error_check(ret, "lyn_destroy_stream")
        ret = sdk.lyn_destroy_stream(self.recv_stream)
        common.error_check(ret, "lyn_destroy_stream")
        ret = sdk.lyn_destroy_stream(self.ipe_stream)
        common.error_check(ret, "lyn_destroy_stream")
        ret = sdk.lyn_destroy_stream(self.apu_stream)
        common.error_check(ret, "lyn_destroy_stream")
        ret = sdk.lyn_destroy_stream(self.plugin_stream)
        common.error_check(ret, "lyn_destroy_stream")
        ret = sdk.lyn_destroy_stream(self.jenc_recv_stream)
        common.error_check(ret, "lyn_destroy_stream")
        ret = sdk.lyn_destroy_stream(self.jenc_send_stream)
        common.error_check(ret, "lyn_destroy_stream")

        ret = sdk.lyn_destroy_event(self.ipe_event)
        common.error_check(ret, "lyn_destroy_event")
        ret = sdk.lyn_destroy_event(self.apu_event)
        common.error_check(ret, "lyn_destroy_event")
        ret = sdk.lyn_destroy_event(self.plugin_event)
        common.error_check(ret, "lyn_destroy_event")

        # destory ipe desc and config
        ret = sdk.lyn_ipe_destroy_pic_desc(self.ipe_input_desc)
        common.error_check(ret, "lyn_ipe_destroy_pic_desc")
        ret = sdk.lyn_ipe_destroy_pic_desc(self.ipe_output_desc)
        common.error_check(ret, "lyn_ipe_destroy_pic_desc")
        ret = sdk.lyn_ipe_destroy_config_desc(self.ipe_config)
        common.error_check(ret, "lyn_ipe_destroy_config_desc")
        ret = sdk.lyn_plugin_unregister(self.plugin)
        common.error_check(ret, "lyn_plugin_unregister")

        self.ipe_output_mem_pool.free_buffers()
        self.apu_output_mem_pool.free_buffers()
        self.jenc_recv_pool.free_buffers()
        self.frame_pool.free_buffers()

        # 卸载模型
        ret = sdk.lyn_unload_model(self.__model)
        common.error_check(ret, "lyn_unload_model")

        if self.__jdec_hdl != "":
            ret = sdk.lyn_jdec_close(self.__jdec_hdl)
            common.error_check(ret, "lyn_jdec_close")
        if self.jenc_handle != None:
            ret = sdk.lyn_jenc_close(self.jenc_handle)
            common.error_check(ret, "lyn_jenc_close")
        if self.__ctx != "":
            ret = sdk.lyn_destroy_context(self.__ctx)
            common.error_check(ret, "lyn_destroy_context")


def recv_frame_cb(cb_data: recv_cb_data):
    # 放到ipe的处理队列中
    cb_data.block_queue.put(cb_data)
    return 0


def free_to_pool_callback(params):
    jdec_out_pool = params[0]
    data = params[1]
    jdec_out_pool.push(data)
    return 0


def set_even(num):
    num = math.floor(num)
    if num % 2 != 0:
        res = num - 1
    else:
        res = num
    return res



def save_file_cb(cb_data: save_file_cb_data):
    packet = cb_data.packet
    if packet.eos:
        cb_data.recv_pool.push(packet.data)
        return 

    data_size, ret = sdk.lyn_enc_get_remote_packet_valid_size(packet)
    common.error_check(ret, "lyn_enc_get_remote_packet_valid_size")
    data = np.zeros(data_size, dtype=np.byte)
    data_ptr = sdk.lyn_numpy_to_ptr(data)
    ret = sdk.lyn_memcpy(
        data_ptr, packet.data, data_size, sdk.lyn_memcpy_dir_t.ServerToClient
    )
    common.error_check(ret, "lyn_memcpy")
    cb_data.recv_pool.push(packet.data)
    with open(cb_data.output_path, "ab") as f:
        f.seek(0, os.SEEK_END)
        f.write(data.tobytes())
    return ret


def start_process(target, channel_infos, cancel_flag):
    channel_threads = []
    for channel_info in channel_infos:
        process_handler = threading.Thread(target=target, args=(channel_info,))
        process_handler.start()
        channel_threads.append(process_handler)

    for channel_thread in channel_threads:
        channel_thread.join()


def get_channel_infos(args):
    channel_infos = []
    device_ids = [int(id) for id in args.device_id.split(",")]
    if args.config_file is not None:
        with open(args.config_file, "r") as json_file:
            config_data = json.load(json_file)
        config_list = config_data.get("config", [])
        for config_item in config_list:
            device_id = config_item.get("devicesID", None)
            channels = config_item.get("channels", [])
            channel_idx = 0
            for channel in channels:
                channel_num = channel.get("channel", None)
                for i in range(channel_num):
                    channel_info = copy.deepcopy(args)
                    channel_info.input_path = channel.get("input", None)
                    channel_info.output_path = channel.get("output", None)
                    channel_info.channel_id = channel_idx
                    channel_idx += 1
                    channel_info.device_id = device_id
                    channel_info.model_path = channel.get("modelPath", None)
                    channel_info.plugin_path = channel.get("pluginPath", None)
                    channel_infos.append(channel_info)
    else:
        # 若不通过json配置，则channel_info相当于args
        for device_id in device_ids:
            for channel in range(args.channel_num):
                channel_info = copy.deepcopy(args)
                channel_info.device_id = device_id
                channel_info.channel_id = channel
                channel_infos.append(channel_info)
    return channel_infos
