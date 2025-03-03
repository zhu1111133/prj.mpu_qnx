#!/bin/bash
# Copyright (c) 2021 Horizon Robotics.All Rights Reserved.
#
# The material in this file is confidential and contains trade secrets
# of Horizon Robotics Inc. This is proprietary information owned by
# Horizon Robotics Inc. No part of this work may be disclosed,
# reproduced, copied, transmitted, or used in any way for any purpose,
# without the express written permission of Horizon Robotics Inc.

set -e

bin=../aarch64/bin/hrt_model_exec
lib=../aarch64/lib/
export LD_LIBRARY_PATH=${lib}:${LD_LIBRARY_PATH}

# 默认值
perf_time=3000
thread_num=8

# 解析命令行参数
while getopts "s:t:" opt; do
  case $opt in
    s) perf_time=$OPTARG ;;
    t) thread_num=$OPTARG ;;
    \?) echo "Invalid option: -$OPTARG" >&2; exit 1 ;;
  esac
done
shift $((OPTIND -1))

file=$1

${bin} perf \
--model_file="$file" \
--thread_num=${thread_num} \
--perf_time=${perf_time}

