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
:<<!
# model info
# Please replace --model_file with real path
${bin} model_info \
--model_file="../model_zoo/runtime/resnet50/resnet50_224x224_featuremap.hbm" \
--model_name=""
!
# infer
# Please replace --model_file with real path
# Please replace --input_file with real path
${bin} infer \
--model_file="0003_42x47x68_k1_s1_p0_oc408_relu.hbm" \
--model_name="" \
--input_file="input_1_nopad.bin" \
--enable_cls_post_process=false \
--enable_dump=true \
--dump_format=bin \
--dump_txt_axis=4 \
--dump_precision=3
