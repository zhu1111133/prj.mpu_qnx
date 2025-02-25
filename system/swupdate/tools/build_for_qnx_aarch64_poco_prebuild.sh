#!/bin/bash -e
###
 # @Author: XuQi qi.xu@cn.bosch.com
 # @Date: 2023-08-09 14:14:43
 # @LastEditors: XuQi qi.xu@cn.bosch.com
 # @LastEditTime: 2023-08-09 14:26:18
 # @FilePath: /swupdate/3rdparty/build_for_qnx_aarch64_poco.sh
 # @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
### 
set -eo pipefail


build_qnx_aarch64()
{
# export build flags
export BUILD_TARGET="qnx_aarch64"
source  ./tools/env_setup.sh
rm -rf ${ROOT_DIR}/build

if [ -z "${BUILD_TARGET}" ]; then echo "ERROR: BUILD_TARGET is not defined" && exit 1; fi

echo BUILD_TARGET=${BUILD_TARGET}
echo BUILD_OPTIONS=${BUILD_OPTIONS}
echo BUILD_CMAKE_GENOPTIONS=${BUILD_CMAKE_GENOPTIONS}
echo BUILD_CMAKE_BUILDOPTIONS=${BUILD_CMAKE_BUILDOPTIONS}
echo BUILD_NATIVE_OPTIONS=${BUILD_NATIVE_OPTIONS}


vrteb.sh install -o ${ROOT_DIR}/build -s ${ROOT_DIR}  -a ${BUILD_TARGET} ${BUILD_OPTIONS} --c -DUSE_WOLFSSL_LIC_AVAILABLE=OFF -DDEBUG=ON  -DENABLE_3RDPARTY_POCO=ON -DENABLE_BUILD_APP=OFF -DENABLE_DEBUG=ON -DTARGET_PLATFORMS_OS=${BUILD_TARGET}   --c ${BUILD_CMAKE_GENOPTIONS} --cb ${BUILD_CMAKE_BUILDOPTIONS} -- ${BUILD_NATIVE_OPTIONS}  2>error.log || cat error.log && rm error.log


}

###############################################################################
# Main
###############################################################################
PARAM_MODE=$1

if [ $# = "0" ] ; then

  build_qnx_aarch64 || exit 1
  RETURN_CODE=$?
else
  if [ $# = "1" ] ; then
      build_qnx_aarch64 || exit 1
  fi
  printf "Not a valid run option: \n"
fi
# Hanlde errors
if [ "$RETURN_CODE" -eq "2" ]; then
    echo "delpoy aarch64 faild"
fi

