#!/bin/bash
# Copyright (c) 2021 Horizon Robotics.All Rights Reserved.
#
# The material in this file is confidential and contains trade secrets
# of Horizon Robotics Inc. This is proprietary information owned by
# Horizon Robotics Inc. No part of this work may be disclosed,
# reproduced, copied, transmitted, or used in any way for any purpose,
# without the express written permission of Horizon Robotics Inc.

set -e

if [ ! -f "/app/testcase/S04_BPU/testsuite/res/hrt_model_exec/aarch64" ]; then
    bin=../aarch64/bin/hrt_model_exec
    chmod +x $bin
    lib=../aarch64/lib/
else
    bin=/app/testcase/S04_BPU/testsuite/res/hrt_model_exec/aarch64/bin/hrt_model_exec
    lib=/app/testcase/S04_BPU/testsuite/res/hrt_model_exec/aarch64/lib/
fi

export LD_LIBRARY_PATH=${lib}:${LD_LIBRARY_PATH}

model_path=$1
# seconds
perf_time=10
thread_num=8

for file in $(find $model_path -type f -name "*.hbm")
do
# perf
${bin} perf \
--model_file="$file" \
--thread_num=${thread_num} \
--perf_time=${perf_time}

done
