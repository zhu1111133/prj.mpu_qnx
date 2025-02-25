#!/bin/bash

PWD=`pwd`
DRIVE_OS_PATH=$PWD/../../../driveos/

QNX_SDP_PATH=${DRIVE_OS_PATH}/qnx_sdp71/qnxsdp-env.sh
. ${QNX_SDP_PATH}

export QNX_TARGET=${DRIVE_OS_PATH}/qnx_sdp71/target/qnx7
export QNX_HOST=${DRIVE_OS_PATH}/qnx_sdp71/host/linux/x86_64/
export QNX_BASE=${DRIVE_OS_PATH}/qnx_sdp71/
export NV_WORKSPACE=${DRIVE_OS_PATH}
export QNX_TOP=$NV_WORKSPACE/safety/drive-qnx-safety
export CUDA_INSTALL_DIR=/usr/local/cuda
export CUDNN_INSTALL_DIR=/usr/local/cuda/dl/targets/aarch64-qnx
export CPUVARDIR=aarch64le
export PATH=$PATH:$QNX_HOST:$QNX_HOST/usr/bin
export MKIFS_CUSTOM_PATH=${QNX_BASE}/custom/nvidia_ptpd/target/qnx7/aarch64le/usr/sbin
export DWX_INSTALL_DIR=/opt

export CUDA_PATH=/usr/local/cuda-safe-11.4
export QNX_SDK_PATH=$DRIVE_OS_PATH/safety/drive-qnx-safety

#rm -rf libmatrixMul.so build && mkdir build
#pushd build > /dev/null
#echo $(pwd)
#cmake ..

make TRT_STATIC=1 USE_CUDART_STATIC=1 SMS="87" TARGET_ARCH=aarch64 TARGET_OS=qnx EXTRA_NVCCFLAGS="-cudadevrt=none --target-directory aarch64-qnx-safe" EXTRA_CCFLAGS="-L /usr/lib/aarch64-unknown-nto-qnx-safety/ -I/usr/local/cuda-safe-11.4/samples/common/inc/ -I$(pwd) -I$QNX_SDK_PATH/include \"-Wl\,-rpath-link\,$QNX_SDK_PATH/nvidia-bsp/aarch64le/usr/lib\,-rpath-link\,$QNX_SDK_PATH/lib-target\"" TARGET_FS=$QNX_SDK_PATH/filesystem/targetfs/ -j16 EXTRA_LDFLAGS="-L$QNX_SDK_PATH/lib-target/"
#cp libmatrixMul.so ../
#popd  > /dev/null
