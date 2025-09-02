# -*- coding: utf-8 -*-
"""
 * @file main.py
 * @author SDK_TEAM
 * @brief
 * @version 0.1
 * @date 2022-11-3
 * Copyright:
 * © 2018 北京灵汐科技有限公司 版权所有。
 * 注意：以下内容均为北京灵汐科技有限公司原创，未经本公司允许，不得转载，否则将视为侵权；对于不遵守此声明或者其他违法使用以下内容者，本公司依法保留追究权。
 * © 2018 Lynxi Technologies Co., Ltd. All rights reserved.
 * NOTICE: All information contained here is, and remains the property of Lynxi. This file can not
 * be copied or distributed without the permission of Lynxi Technologies Co., Ltd.
"""

import multiprocessing
import re
import signal
import sys
import json

sys.path.append('../../../')
import argparse
import common.python.common as common
import struct
import pylynchipsdk as sdk
from process import *
from common.python.callback_data_struct import *
import ctypes


# Create a shared boolean value to stop running thread
cancel_flag = multiprocessing.Value('b', False)



class infer(process):
    def __init__(self, attr):
        super().__init__(attr)

    def plugin_process(self, apu_output_data, cb_data):
        # 等待api处理完成
        ret = sdk.lyn_record_event(self.apu_stream, self.apu_event)
        common.error_check(ret, "lyn_record_event")
        ret = sdk.lyn_stream_wait_event(self.plugin_stream, self.apu_event)
        common.error_check(ret, "lyn_stream_wait_event")
        format = int(sdk.lyn_pixel_format_t.LYN_PIX_FMT_NV12)
        pythonapi.PyCapsule_GetPointer.restype = c_void_p
        pythonapi.PyCapsule_GetPointer.argtypes = [py_object, c_char_p]
        apu_data_ptr = pythonapi.PyCapsule_GetPointer(apu_output_data, None)
        frame_data_ptr = pythonapi.PyCapsule_GetPointer(cb_data.frame.data, None)

        draw_para = struct.pack(
            'IP2IPI',
            format,
            frame_data_ptr,
            self.image_info.output.width,
            self.image_info.output.height,
            apu_data_ptr,
            self.apu_output_size,
        )
        ret = sdk.lyn_plugin_run_async(
            self.plugin_stream,
            self.plugin,
            "LynResNet50Process",
            draw_para,
            len(draw_para),
        )
        ret = sdk.lyn_stream_add_async_callback(
            self.plugin_stream,
            free_to_pool_callback,
            [self.apu_output_mem_pool, apu_output_data],
        )
        common.error_check(ret, "lyn_stream_add_async_callback")

    def run(self, attr: infer_process_attr):
        super().run(attr)


def main(args) -> None:
    attr = infer_process_attr()
    attr.url = args.input_path
    attr.output_path = args.output_path

    attr.device_id = args.device_id
    attr.chan_id = args.channel_id
    attr.plugin_path = args.plugin_path
    attr.model_path = args.model_path
    if not attr.url:
        raise ValueError('input file miss!!!')
    if not attr.output_path:
        raise ValueError('unspecified output path!!!')
    infer_worker = infer(attr)
    infer_worker.run(cancel_flag)
    infer_worker.close()


def cancel_process(signum, frame):
    global cancel_flag
    cancel_flag.value = True
    time.sleep(1)
    os._exit(0)


if __name__ == "__main__":
    argparser = argparse.ArgumentParser(
        description='python3 ./infer.py -i {jpeg path} -d {device number} -p {plugin_path} -m {model_path} -o {save path} ' 
    )
    argparser.add_argument('-m', '--model_path', type=str, help='model file path')
    argparser.add_argument('-i', '--input_path', help='jpeg path')
    argparser.add_argument('-o', '--output_path', help='output path')
    argparser.add_argument('-p', '--plugin_path', type=str, help='plugin path')
    argparser.add_argument(
        '-d',
        '--device_id',
        type=str,
        default='0',
        help='Comma-separated list of device ids, e.g., "0,1"',
    )
    argparser.add_argument(
        '-c', '--channel_num', type=int, default=1, help='channel_num'
    )
    argparser.add_argument(
        '-j', '--config_file', type=str, default=None, help='config path'
    )
    
    signal.signal(signal.SIGINT, cancel_process)
    args = argparser.parse_args()
    channel_infos = get_channel_infos(args)
    start_process(main, channel_infos, cancel_flag)
