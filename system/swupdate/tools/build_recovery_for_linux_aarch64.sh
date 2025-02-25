#!/bin/bash -e
set -eo pipefail
# export build flags
export BUILD_TARGET="linux_aarch64"

ROOT_DIR=$(pwd)
echo ROOT_DIR=${ROOT_DIR}

TOOLCHAIN_PATH=$ROOT_DIR/../../driveos/standard/toolchains/aarch64--glibc--stable-2022.03-1
CMAKE_CXX_COMPILER=$TOOLCHAIN_PATH/bin/aarch64-linux-g++
CMAKE_C_COMPILER=$TOOLCHAIN_PATH/bin/aarch64-linux-gcc

cmake  -S ${ROOT_DIR}  -B ${ROOT_DIR}/build/_build_linux_aarch64 -DTARGET_PLATFORMS_OS=${BUILD_TARGET} --install-prefix ${ROOT_DIR}/build/_bin_${BUILD_TARGET} -DENABLE_BUILD_APP=OFF   -DENABLE_EXAMPLE=OFF  -DENABLE_BUILD_LIB=OFF -DENABLE_RECOVERY=ON -DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER} -DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}
cd  ${ROOT_DIR}/build/_build_linux_aarch64/
make -j32
make install

