#!/bin/bash -e
set -eo pipefail

cat << EOF
**********************************************************************************************************************
*                                                                                                                    *
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.                                                  *
* The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
* All rights reserved in the event of the grant of a patent, utility model or design.                                *
*                                                                                                                    *
**********************************************************************************************************************
EOF

FS1_IP=10.161.149.12
portFS1=22
bin_dir=_bin_qnx_aarch64
ln_arch=qnx_aarch64

local_path=$(pwd)/
QNX_TARGET=${HOME}/qnx710/target/qnx7
OUT_BIN_PATH=${local_path}/build/_bin_qnx_aarch64

build_UT()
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

vrteb.sh install -o ${ROOT_DIR}/build -s ${ROOT_DIR}  -a ${BUILD_TARGET} ${BUILD_OPTIONS} --c -DUSE_WOLFSSL_LIC_AVAILABLE=OFF -DDEBUG=ON  -DTARGET_PLATFORMS_OS=${BUILD_TARGET} -DENABLE_EXAMPLE=OFF -DENABLE_TEST=ON -DENABLE_BUILD_APP=ON -DENABLE_BUILD_LIB=ON -DGOOGLE_TEST=ON  -DENABLE_3RDPARTY_LDPRELOAD=ON --c ${BUILD_CMAKE_GENOPTIONS} --cb ${BUILD_CMAKE_BUILDOPTIONS} -- ${BUILD_NATIVE_OPTIONS}  2>error.log || cat error.log && rm error.log

}

deploy()
{
cat << EOF
**********************************************************************
                        Start delpoy applications
**********************************************************************
EOF
    read -p  "please input ip: (default:${FS1_IP}) : " -t 1 InputIP

    if [ "${InputIP}x" == "x" ] ; then
        echo "Use default ip ${FS1_IP}"
    else
          FS1_IP=${InputIP}
          echo "New ip ${FS1_IP}"
    fi

#    deploy_vrte || exit 1
    deploy_app || exit 1
}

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
       echo "qemu-x86_64 will be start "
       tmux send -t qemu_session:window0.0 "cd ${QEMU_PATH} && ./qemu-aarch64.sh" ENTER || exit 0
       sleep_time=10
   fi

   #tmux send -t qemu_session:window0.0 "sleep ${sleep_time}  && cd /opt/app/ && ls" ENTER
   tmux send -t qemu_session:window0.1 "sleep ${sleep_time} && echo 7 | ${SCRIPTPATH}/tools/deploy.sh " ENTER

   tmux send -t qemu_session:window0.0 "ls" ENTER
   tmux send -t qemu_session:window0.0 "cd /opt/app/ && ls" ENTER
   tmux send -t qemu_session:window0.0 "read && ./run_gtest_on_targer.sh" ENTER
#   tmux send -t qemu_session:window0.0 "export LD_PRELOAD=/opt/app/libldpreload_callstack.so" ENTER

   # for gdb
#   tmux send -t qemu_session:window0.0 "qconn port=8010" ENTER
#
#   tmux send -t qemu_session:window0.1 "bash" ENTER
#   tmux send -t qemu_session:window0.1 "source /opt/qnx-sdk-7.1.0-platform-20210215-v1-linux/qnxsdp-env.sh" ENTER
#   tmux send -t qemu_session:window0.1 "ntox86_64-gdb" ENTER
#   tmux send -t qemu_session:window0.1 "target qnx 127.0.0.1:8010" ENTER

    #tmux send -t qemu_session:window0.1 "read"
    tmux send -t qemu_session:window0.1 "sleep 20 && ${SCRIPTPATH}/tools/copy_report.sh" ENTER
    tmux send -t qemu_session:window0.1 "${SCRIPTPATH}/tools/gcov_gen.sh " ENTER

   tmux select-pane -R
   tmux a -t qemu_session


}

###############################################################################
# Main
###############################################################################
PARAM_MODE=$1

if [ $# = "0" ] ; then

  build_UT || exit 1
#  sshpass -p root scp  /mnt/c/Proj/Wave3/w3-up1-bsw/system/swupdate/build/_bin_qnx_aarch64/bin/test_doip_function_manager_IT root@10.161.149.194:/cache/update/
#  echo "scp..."
#  start_qemu || exit 1
#  deploy || exit 1
  RETURN_CODE=$?
else
  printf "Not a valid run option: \n"
fi
# Hanlde errors
if [ "$RETURN_CODE" -eq "2" ]; then
    echo "delpoy aarch64 faild"
fi


