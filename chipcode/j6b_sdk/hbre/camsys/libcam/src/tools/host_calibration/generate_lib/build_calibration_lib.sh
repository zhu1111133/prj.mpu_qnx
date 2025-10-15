#!/bin/bash
current_dir=$(pwd)
./build/core/copy_rpu_bin_to_sdk.sh
cd chipcode/j6b_sdk
source build_tools/Compiler/qnx800/qnxsdp-env.sh
echo "3" | make lunch
source envsetup.sh full
export JLEVEL=15

# TODO check if this is necessary
./build.sh all

cd hbre/camsys/libcam/src/tools/host_calibration/json2c
make
mv j2cf ../generate_lib
cd ../generate_lib
make all
cd $current_dir