#!/bin/bash -e
set -eo pipefail
# export build flags
export BUILD_TARGET="linux_x86_64"

pushd src/app/Recovery_Linux/web/recovery_app >/dev/null
./build.sh

popd
ROOT_DIR=$(pwd)
echo ROOT_DIR=${ROOT_DIR}
cmake  -S ${ROOT_DIR}  -B ${ROOT_DIR}/build/_build_linux_x86_64 -DTARGET_PLATFORMS_OS=${BUILD_TARGET} --install-prefix ${ROOT_DIR}/build/_bin_${BUILD_TARGET} -DENABLE_BUILD_APP=OFF   -DENABLE_EXAMPLE=OFF  -DENABLE_BUILD_LIB=OFF  -DENABLE_RECOVERY=ON
cd  ${ROOT_DIR}/build/_build_linux_x86_64/
make -j32
# make install

