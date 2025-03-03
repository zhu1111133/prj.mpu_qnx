#!/bin/bash -e
###
 # @Author: Xu Qi qi.xu@cn.bosch.com
 # @Date: 2023-07-31 13:17:12
 # @LastEditors: Xu Qi qi.xu@cn.bosch.com
 # @LastEditTime: 2023-08-11 12:47:20
 # @FilePath: /w3-up1-bsw/system/swupdate/build_examples_for_linux_x86_64.sh
 # @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
### 
set -eo pipefail
# export build flags
export BUILD_TARGET="linux_x86_64"

ROOT_DIR=$(pwd)
echo ROOT_DIR=${ROOT_DIR}


cmake  -S ${ROOT_DIR}  -B ${ROOT_DIR}/build/_build_linux_x86_64 -DTARGET_PLATFORMS_OS=${BUILD_TARGET} -DENABLE_WARNING=ON -DENABLE_BUILD_APP=OFF -DENABLE_BUILD_LIB=OFF -DENABLE_EXAMPLE=OFF -DENABLE_3RDPARTY_POCO=ON -DCMAKE_POSITION_INDEPENDENT_CODE=ON
cd  ${ROOT_DIR}/build/_build_linux_x86_64/
make -j32

cp -r  ${ROOT_DIR}/build/_build_linux_x86_64/lib/libPoco*  ${ROOT_DIR}/prebuild/lib/linux_x86_64/libPoco/

objcopy --strip-debug ${ROOT_DIR}/prebuild/lib/linux_x86_64/libPoco/libPocoFoundation.a
objcopy --strip-debug ${ROOT_DIR}/prebuild/lib/linux_x86_64/libPoco/libPocoJSON.a
objcopy --strip-debug ${ROOT_DIR}/prebuild/lib/linux_x86_64/libPoco/libPocoNet.a
objcopy --strip-debug ${ROOT_DIR}/prebuild/lib/linux_x86_64/libPoco/libPocoUtil.a
objcopy --strip-debug ${ROOT_DIR}/prebuild/lib/linux_x86_64/libPoco/libPocoXML.a
objcopy --strip-debug ${ROOT_DIR}/prebuild/lib/linux_x86_64/libPoco/libPocoZip.a 