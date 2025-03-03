#!/bin/bash -e
###
 # @Author: Xu Qi qi.xu@cn.bosch.com
 # @Date: 2023-08-08 22:18:33
 # @LastEditors: Xu Qi qi.xu@cn.bosch.com
 # @LastEditTime: 2023-08-08 22:22:24
 # @FilePath: /w3-up1-bsw/system/swupdate/build_for_qnx_aarch64_poco.sh
 # @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
### 
set -eo pipefail
#rm -rf build

start_qemu()
{
   SCRIPTPATH_OLD=$(pwd)
   SCRIPT=$(readlink -f "$0")
   export SCRIPTPATH=$(dirname "$SCRIPT")
   echo "SCRIPTPATH: $SCRIPTPATH"

   export QEMU_PATH=${HOME}/QEMU/qemu_aarch64/
   result=$(ps -ef | grep qemu_session | grep -v grep | wc -l)


   if [ ${result} -eq 0 ]; then
       echo "tmux will be create"
       tmux new -d -s qemu_session -n window0
       tmux split-window -h -t qemu_session:window0
   fi
   sleep_time=1
   if [ "$(ps -ef | grep qemu-x86_64 | grep -v grep)X" == "X" ]; then
       echo "qemu-aarch64 will be start "
       tmux send -t qemu_session:window0.0 "cd ${QEMU_PATH} && ./qemu-aarch64.sh" ENTER || exit 0
       sleep_time=10
   fi

   #tmux send -t qemu_session:window0.0 "sleep ${sleep_time}  && cd /opt/app/ && ls" ENTER
   tmux send -t qemu_session:window0.1 "sleep ${sleep_time} && echo 7 | ${SCRIPTPATH}/tools/deploy.sh " ENTER

   tmux send -t qemu_session:window0.0 "ls" ENTER
   tmux send -t qemu_session:window0.0 "cd /opt/app/swupdate/ && ls" ENTER


    tmux send -t qemu_session:window0.1 "read"
    tmux send -t qemu_session:window0.1 "scp -rP 2210 root@127.0.0.1:/tmp/otaclient/mnt/c/Proj/Wave3/w3-up1-bsw/system/swupdate/build/_build_qnx_aarch64/ /mnt/c/Proj/Wave3/w3-up1-bsw/system/swupdate/build/" ENTER


   tmux select-pane -R
   tmux a -t qemu_session


}

build_qnx_aarch64()
{
# export build flags
export BUILD_TARGET="qnx_aarch64"

source  ./tools/env_setup.sh

if [ -z "${BUILD_TARGET}" ]; then echo "ERROR: BUILD_TARGET is not defined" && exit 1; fi

echo BUILD_TARGET=${BUILD_TARGET}
echo BUILD_OPTIONS=${BUILD_OPTIONS}
echo BUILD_CMAKE_GENOPTIONS=${BUILD_CMAKE_GENOPTIONS}
echo BUILD_CMAKE_BUILDOPTIONS=${BUILD_CMAKE_BUILDOPTIONS}
echo BUILD_NATIVE_OPTIONS=${BUILD_NATIVE_OPTIONS}

#rm -rf ${ROOT_DIR}/build

vrteb.sh install -o ${ROOT_DIR}/build -s ${ROOT_DIR}  -a ${BUILD_TARGET} ${BUILD_OPTIONS} --c -DUSE_WOLFSSL_LIC_AVAILABLE=OFF -DDEBUG=ON  -DENABLE_3RDPARTY_POCO=ON -DENABLE_BUILD_APP=OFF -DTARGET_PLATFORMS_OS=${BUILD_TARGET}   --c ${BUILD_CMAKE_GENOPTIONS} --cb ${BUILD_CMAKE_BUILDOPTIONS} -- ${BUILD_NATIVE_OPTIONS}  2>error.log || cat error.log && rm error.log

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
      start_qemu || exit 1
  fi
  printf "Not a valid run option: \n"
fi
# Hanlde errors
if [ "$RETURN_CODE" -eq "2" ]; then
    echo "delpoy aarch64 faild"
fi

