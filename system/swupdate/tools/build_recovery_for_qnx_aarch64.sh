#!/bin/bash -e
set -eo pipefail
# export build flags
export BUILD_TARGET="qnx_aarch64"

ROOT_DIR=$(pwd)
echo ROOT_DIR=${ROOT_DIR}

. ./tools/env_setup.sh

CMAKE_C_COMPILER=aarch64-unknown-nto-qnx7.1.0-gcc
CMAKE_CXX_COMPILER=aarch64-unknown-nto-qnx7.1.0-g++

cmake  -S ${ROOT_DIR}  -B ${ROOT_DIR}/build/_build_${BUILD_TARGET} -DTARGET_PLATFORMS_OS=${BUILD_TARGET} --install-prefix ${ROOT_DIR}/build/_bin_${BUILD_TARGET} -DENABLE_BUILD_APP=OFF   -DENABLE_EXAMPLE=OFF  -DENABLE_BUILD_LIB=OFF -DENABLE_RECOVERY=ON -DCMAKE_C_COMPILER=$CMAKE_C_COMPILER -DCMAKE_CXX_COMPILER=$CMAKE_CXX_COMPILER -DENABLE_AUTOSAR=OFF
cd  ${ROOT_DIR}/build/_build_${BUILD_TARGET}/
make -j32

make install

