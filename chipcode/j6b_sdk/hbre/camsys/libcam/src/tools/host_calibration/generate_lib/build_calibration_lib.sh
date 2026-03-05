#!/bin/bash
CURRENT_DIR=$(pwd)
GENERATE_DIR=$(dirname "$(readlink -f "$0")")
ROOT_DIR=${GENERATE_DIR}/../../../../../../../../../

cd ${ROOT_DIR}/chipcode/j6b_sdk
echo "3" | make lunch
source envsetup.sh
export JLEVEL=15
./build.sh preaction

cd hbre/camsys/libcam/src/tools/host_calibration/json2c
make
mv j2cf ../generate_lib
cd ../generate_lib
make all
cd $CURRENT_DIR
