#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

MODULE_CUR_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
MODULE_OUT_DIR=""
MODULE_TARGET=""
MODULE_TARGET_DIR=""

if [ x"$OUTPUT_BUILD_DIR" != x"" ]; then
	MODULE_OUT_DIR=${OUTPUT_BUILD_DIR}${MODULE_CUR_DIR#$HR_TOP_DIR}
else
	MODULE_OUT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
fi

if [ x"$TARGET_PRODUCT_DIR" != x"" ]; then
	MODULE_TARGET_DIR="$TARGET_PRODUCT_DIR/tools"
else
	MODULE_TARGET_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/tools"
fi

mkdir -p $MODULE_OUT_DIR $MODULE_TARGET_DIR

# copy vdsp release
VDSP_FW_PATH=${HR_TOP_DIR}/vdsp_fw/samples/bsp-sample/vdsp0
if [ -f ${VDSP_FW_PATH} ]; then
    cp -v ${VDSP_FW_PATH} ${MODULE_CUR_DIR}/src/vdsp/
else
    echo "${VDSP_FW_PATH} is not exist"
    exit 1
fi

if command -v 7z &> /dev/null; then
	MODULE_TARGET="$MODULE_OUT_DIR/power_consumption_benchmark_tool.7z"
	if [ -f $MODULE_TARGET ]; then
		rm -rf $MODULE_TARGET
	fi
	7z a $MODULE_TARGET $MODULE_CUR_DIR/src/*
elif command -v tar &> /dev/null; then
	MODULE_TARGET="$MODULE_OUT_DIR/power_consumption_benchmark_tool.tar.gz"
	if [ -f $MODULE_TARGET ]; then
		rm -rf $MODULE_TARGET
	fi
	tar -czvf $MODULE_TARGET $MODULE_CUR_DIR/src/*
else
	echo "7z and tar command not found!"
	exit 1
fi

	# deb vdsploading
if [ ! -d "${SRC_INSTALL_DIR}/tools/cpu_load_tool/" ];then
	mkdir -p ${SRC_INSTALL_DIR}/tools/cpu_load_tool/
fi
if [ ! -d "${SRC_INSTALL_DIR}/tools/gpu_load_tool/" ];then
	mkdir -p ${SRC_INSTALL_DIR}/tools/gpu_load_tool/
fi
if [ ! -d "${SRC_INSTALL_DIR}/tools/bpu_load_tool/" ];then
	mkdir -p ${SRC_INSTALL_DIR}/tools/bpu_load_tool/
fi

cp $MODULE_TARGET $MODULE_TARGET_DIR
cp -r $MODULE_CUR_DIR/src/cpu/* ${SRC_INSTALL_DIR}/tools/cpu_load_tool/
cp -r $MODULE_CUR_DIR/src/gpu/* ${SRC_INSTALL_DIR}/tools/gpu_load_tool/
cp -r $MODULE_CUR_DIR/src/bpu/* ${SRC_INSTALL_DIR}/tools/bpu_load_tool/