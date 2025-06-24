"""
 * @file main.py
 * @author SDK_TEAM
 * @brief
 * @version 0.1
 * @date 2024-05-09
 * Copyright:
 * © 2018 北京灵汐科技有限公司 版权所有。
 * 注意：以下内容均为北京灵汐科技有限公司原创，未经本公司允许，不得转载，否则将视为侵权；对于不遵守此声明或者其他违法使用以下内容者，本公司依法保留追究权。
 * © 2018 Lynxi Technologies Co., Ltd. All rights reserved.
 * NOTICE: All information contained here is, and remains the property of Lynxi. This file can not
 * be copied or distributed without the permission of Lynxi Technologies Co., Ltd.
"""

import sys

sys.path.append("../../../")

from recognition import Recognition
from common.python.callback_data_struct import *
from common.python.infer_process import *
from ctypes import *

import pylynchipsdk as sdk
import common.python.common as common
import argparse
import os
import signal
import multiprocessing
import signal


# Create a shared boolean value to stop running thread
cancel_flag = multiprocessing.Value("b", False)


def main(args, video_frame) -> None:
    worker = Recognition()
    # worker.print_stats = args.print_stats
    worker.input_file = args.input_video
    if args.show_type == 1:
        worker.output_path = common.append_text_to_filename(
            common.change_file_extension(args.input_video, ".264"),
            f"_device_{args.device_id}_channel_{args.channel_id}",
        )
        if args.input_video.startswith("rtsp://"):
            from pathlib import Path
            BASE_DIR = Path(__file__).resolve().parent.parent
            worker.output_path = f"{BASE_DIR.name}_device_{args.device_id}_channel_{args.channel_id}.264"
    elif args.show_type == 2:
        worker.output_path = common.append_text_to_filename(
            common.change_file_extension(args.input_video, "_BoxInfo.json"),
            f"_device_{args.device_id}_channel_{args.channel_id}",
        )
    if args.show_type > 2 or args.show_type < 0:
        raise ("supported show type: 0 or 1 or 2, got args.show_type")
    if os.path.exists(worker.output_path):
        os.remove(worker.output_path)
    worker.device_id = args.device_id
    worker.channel_id = args.channel_id
    worker.post_plugin_path = args.detect_post_plugin
    worker.osd_plugin_path = args.osd_plugin
    worker.detect_model_path = args.detect_model
    worker.recog_model_path = args.slowfast_model
    worker.show_type = args.show_type
    worker.video_frame = video_frame

    if not worker.input_file:
        raise ValueError("input file miss!!!")
    if worker.show_type == 1 and not worker.output_path:
        raise ValueError("unspecified output path!!!")
    worker.init()
    worker.run(cancel_flag)
    worker.close()


def cancel_process(signum, frame):
    global cancel_flag
    cancel_flag.value = True


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="参数帮助信息")
    parser.add_argument(
        "-i",
        "--input_video",
        default="../../../data/slowfast_video_sample/MOT16-09.mp4",
        help="input MP4 video file path",
    )
    parser.add_argument(
        "-d",
        "--device_id",
        default="0",
        help="test device number which can be 0~N-1 (N is device count). eg.:0,1,2",
    )
    parser.add_argument(
        "-c", "--channel_num", type=int, default=1, help="channel count"
    )
    parser.add_argument(
        "-m1",
        "--detect_model",
        default="../../../model/yolov8s-pose_b1_h480_w640_c3_iuint8_ofloat16_0000/Net_0",
        help="detect model path",
    )
    parser.add_argument(
        "-p",
        "--detect_post_plugin",
        default="../../../common/plugin/postprocess/cross_compiled_lib/libYolov8PosePostPlugin.so",
        help="detect post process plugin path",
    )
    parser.add_argument(
        "-m2",
        "--slowfast_model",
        default="../../../model/model_slowfast_455256_pre_12100414/Net_0",
        help="fslowfast model path",
    )
    parser.add_argument(
        "-o",
        "--osd_plugin",
        default="../../../common/plugin/osd/lib/libOsdPlugin.so",
        help="osd plugin path",
    )
    parser.add_argument(
        "-s",
        "--show_type",
        type=int,
        default=1,
        help="0: show test file directly, 1: save test result to be a file, 2: only save apu + postProcess",
    )

    args = parser.parse_args()
    args.config_file = None

    if not os.path.exists(args.detect_model):
        raise ("error: detect model is not exist.")

    if not os.path.exists(args.detect_post_plugin):
        raise ("error: detect post plugin is not exist.")

    if not os.path.exists(args.slowfast_model):
        raise ("error: face slowfast_model is not exist.")

    if not os.path.exists(args.osd_plugin):
        raise ("error: osd plugin is not exist.")

    if args.show_type < 0 or args.show_type >= 3:
        raise ("error: show type is invalid.")

    if args.channel_num > 4:
        raise (f"info: channel is not more than 4")
    elif args.channel_num < 1:
        raise ("info: channel is less than 1, it is set to 1")

    signal.signal(signal.SIGINT, cancel_process)

    channel_infos = get_channel_infos(args)

    start_process(main, channel_infos, cancel_flag)
