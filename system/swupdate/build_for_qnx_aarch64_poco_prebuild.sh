#!/bin/bash -e
###
 # @Author: Xu Qi qi.xu@cn.bosch.com
 # @Date: 2023-07-31 13:17:12
 # @LastEditors: ige1szh George.LIANG@cn.bosch.com
 # @LastEditTime: 2023-08-23 13:25:02
 # @FilePath: /w3-up1-bsw/system/swupdate/build_examples_for_linux_x86_64.sh
 # @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
### 
set -eo pipefail
# export build flags
ROOT_DIR=$(pwd)
echo ROOT_DIR=${ROOT_DIR}

export BUILD_TARGET="qnx_aarch64"

# export QNX_HOST, QNX_TARGET for gcc build
export QNX_HOST=${ROOT_DIR}/../../chipcode/j6e_sdk_qnx/build_tools/Compiler/qnx800/host/linux/x86_64
export QNX_TARGET=${ROOT_DIR}/../../chipcode/j6e_sdk_qnx/build_tools/Compiler/qnx800/target/qnx

# set gcc, g++ objcopy path
TOOLCHAIN_PATH=$(pwd)/../../chipcode/j6e_sdk_qnx/build_tools/Compiler/qnx800/host/linux/x86_64/usr/
OBJCOPY=$TOOLCHAIN_PATH/bin/aarch64-unknown-nto-qnx8.0.0-objcopy
CMAKE_CXX_COMPILER=$TOOLCHAIN_PATH/bin/aarch64-unknown-nto-qnx8.0.0-g++
CMAKE_C_COMPILER=$TOOLCHAIN_PATH/bin/aarch64-unknown-nto-qnx8.0.0-gcc


cmake  -S ${ROOT_DIR}  -B ${ROOT_DIR}/build/_build_qnx_aarch64 -DTARGET_PLATFORMS_OS=${BUILD_TARGET} -DENABLE_QNX=ON -DENABLE_WARNING=ON -DENABLE_BUILD_APP=OFF -DENABLE_BUILD_LIB=OFF -DENABLE_EXAMPLE=OFF -DENABLE_3RDPARTY_POCO=ON -DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER} -DCMAKE_C_COMPILER=${CMAKE_C_COMPILER} -DCMAKE_POSITION_INDEPENDENT_CODE=ON
cd  ${ROOT_DIR}/build/_build_qnx_aarch64/
make -j32

cp -r  ${ROOT_DIR}/build/_build_qnx_aarch64/lib/libPoco*  ${ROOT_DIR}/prebuild/lib/qnx_aarch64/libPoco/

$OBJCOPY --strip-debug ${ROOT_DIR}/prebuild/lib/qnx_aarch64/libPoco/libPocoFoundation.a
$OBJCOPY --strip-debug ${ROOT_DIR}/prebuild/lib/qnx_aarch64/libPoco/libPocoJSON.a
$OBJCOPY --strip-debug ${ROOT_DIR}/prebuild/lib/qnx_aarch64/libPoco/libPocoNet.a
$OBJCOPY --strip-debug ${ROOT_DIR}/prebuild/lib/qnx_aarch64/libPoco/libPocoUtil.a
$OBJCOPY --strip-debug ${ROOT_DIR}/prebuild/lib/qnx_aarch64/libPoco/libPocoXML.a
$OBJCOPY --strip-debug ${ROOT_DIR}/prebuild/lib/qnx_aarch64/libPoco/libPocoZip.a 