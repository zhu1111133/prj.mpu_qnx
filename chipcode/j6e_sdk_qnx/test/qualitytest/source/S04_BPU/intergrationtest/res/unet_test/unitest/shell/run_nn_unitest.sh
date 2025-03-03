#!/bin/bash
# Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
#
# The material in this file is confidential and contains trade secrets
# of Horizon Robotics Inc. This is proprietary information owned by
# Horizon Robotics Inc. No part of this work may be disclosed,
# reproduced, copied, transmitted, or used in any way for any purpose,
# without the express written permission of Horizon Robotics Inc.

test_directory="/app/testcase/S04_BPU/testsuite/res/unet_test/"
if [ -d "$img_directory" ]; then
    cd "$img_directory"
    echo "Enter dir: $img_directory"
else
    echo "Dir no fond: $img_directory"
fi


DIR=$(cd "$(dirname "$0")";pwd)
ROOT="${DIR}/../"
BIN="${ROOT}/bin"
LIB_J5="${ROOT}/../lib"

export LD_LIBRARY_PATH=${LIB_J5}:${LD_LIBRARY_PATH}
export PATH=${BIN}:${ROOT}/../bin/:${PATH}

${BIN}/hb_ucp_nn_unitest --gtest_filter=HB_UCP_DNN_J6_QEMU_TEST.test_unet_FG
