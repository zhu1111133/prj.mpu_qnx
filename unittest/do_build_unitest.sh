#!/bin/bash

# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************
 
ROOT_DIR=$(pwd)
CLEAN=false
BUILD_TYPE=debug
VRTE_VERSION=R23-06
TARGET_ARCHITECTURE=aarch64
TARGET_VENDOR=platform
TARGET_SCENARIO=standard
TARGET_HARDWARE=A0
APP=' '

FONT_RED='\033[31m'
FONT_YELLOW='\033[33m'
FONT_BLUE='\033[32m'
COLOR_DISABLE='\033[0m'
COLOR_HIGHLIGHT='\033[1m'

while getopts cha:idv:t:r:p:b:s:P: opt
do
   case $opt in
       h) echo -en "Use -c to delete the build folder\n"
	  echo -en "Use -a to define the target architecture. aarch64\ x86_64 (default: aarch64)\n"
	  echo -en "Use -r to define the VRTE version. (default: R22-08)\n"
	  echo -en "Use -t to define the build type. debug\ release\ dev (default: debug)\n"
	  #echo -en "Use -v to define the variant which you want to build. jetour\platform\bjev (default: platform)\n"
	  echo -en "Use -b to define the hardware type. A0/A1/B0 release (default: A1)\n"
	  echo -en "Use -s to define the scenario type. standard/dv/pv/pmt/demo release (default: standard)\n"
      echo -en "Use -P to define the vendor. bejv/jetour/platform(default: platform)\n"
	  #echo -en "Use -p to chose the app to build\n"
           exit 0
           ;; 
       c) CLEAN=true;;
       t) BUILD_TYPE=($OPTARG);;
       v) TARGET_VARIANT=($OPTARG);;
       s) TARGET_SCENARIO=($OPTARG);;
       b) TARGET_HARDWARE=($OPTARG);;
       r) VRTE_VERSION=($OPTARG);;
       a) TARGET_ARCHITECTURE=($OPTARG);;
       p) APP=($OPTARG);;
       P) TARGET_VENDOR=($OPTARG);;

   esac
done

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

echo -en "$FONT_YELLOW"
echo "Option clean: $CLEAN" 
echo "CPU architecture: $TARGET_ARCHITECTURE"
echo "VRTE: $VRTE_VERSION"
echo "Type: $BUILD_TYPE"
#echo "Variant: $TARGET_VARIANT"
echo "Vendor: $TARGET_VENDOR"
echo -e "$COLOR_DISABLE"

# The UT CMakeLists and configuration directory
UT_TEST_PATH=${ROOT_DIR}/
UT_TEST_BUILD_DIR=${UT_TEST_PATH}/build

CUSTOMER_TEST_PATH=${ROOT_DIR}/../customers/$TARGET_VENDOR/unittest/
CUST_TEST_BUILD_DIR=${CUSTOMER_TEST_PATH}build
#Clean the build
if [[ "${CLEAN}" == "true" ]] ; then
    rm -rf ${UT_TEST_PATH}/build
    echo "Delete the ${ROOT_DIR}/build"
    rm -rf $CUST_TEST_BUILD_DIR
    echo "Delete the ${CUST_TEST_BUILD_DIR}"
    exit 0
fi


echo -en "$FONT_BLUE"
echo -e "Script:\t"    $0
echo -e "Date:\t"      $(date)
echo -e "Node:\t"      $(hostname)
echo -e "User:\t"      $USER
echo -e "$COLOR_DISABLE"

RB_VRTE_VERSION=${VRTE_VERSION}
RB_VRTE_TOOL_ROOT='/opt/VRTE'
QNX_SDK_ROOT='/opt'

# # export build flags
export BUILD_TARGET="qnx_${TARGET_ARCHITECTURE}"
export BUILD_OPTIONS="-experimental"
if [ "${BUILD_TYPE}" == "debug" ] ; then
	TYPE='_DEBUG_'
	NV_SAFETY='NV_IS_SAFETY=1'
elif [ "${BUILD_TYPE}" == "release" ] ; then
	TYPE='_RELEASE_'
	NV_SAFETY='NV_IS_SAFETY=1'
else
	TYPE='_DEV_'
	NV_SAFETY='NV_IS_SAFETY=0'
fi

# _BUILD_OPTIONS="-D$VARIANT -D$TYPE -D$TARGET_SCENARIO -D$NV_SAFETY"
# export WAVE3_BUILD_OPTIONS=$_BUILD_OPTIONS
 
# echo "Searching for QNX SDK ..."
# RB_QNX_HOME_TRY1=$ROOT_DIR/../../driveos/qnx_sdp71
# RB_QNX_HOME_TRY2=$QNX_SDK_ROOT/qnx-sdk-7.1.0-platform-20210215-v1-linux
# if [ -f "${RB_QNX_HOME_TRY1}/qnxsdp-env.sh" ]; then
# 	export RB_QNX_HOME=${RB_QNX_HOME_TRY1}
# elif [ -f "${RB_QNX_HOME_TRY2}/qnxsdp-env.sh" ]; then
# 	export RB_QNX_HOME=${RB_QNX_HOME_TRY2}
# else
# 	echo "----------------------------------"
# 	echo -e "${FONT_RED} ERROR: QNX SDK not found in ${RB_QNX_HOME_TRY1} or ${RB_QNX_HOME_TRY2} ${COLOR_DISABLE}" 
# 	echo "----------------------------------"
# 	exit 1
# fi

# echo "RB_QNX_HOME=${RB_QNX_HOME}"
# export RB_VRTE_QNX_SDK_ENV=${RB_QNX_HOME}/qnxsdp-env.sh
# echo "qnx sdk initializing ..."
# . ${RB_VRTE_QNX_SDK_ENV}
# echo "qnx sdk initialized!"cd

export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_HS="${ROOT_DIR}/prebuild/qnx_aarch64/vrte/sdk/opt/vrte"
export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS1="${ROOT_DIR}/prebuild/qnx_aarch64/vrte/sdk/opt/vrte"
export RB_VRTEB_SDK_TARGET=$RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_HS
export VRTEB_CMAKE_MODULE_PATH="/opt/VRTE/$VRTE_VERSION/Tools/vrteb/bin/modules"
export VRTEB_FS_PROCESSOR_CLI_HOME="/opt/VRTE/$VRTE_VERSION/Tools/vrte_fs_processor_cli"
#export UT_DIR=unitest
if [ -z "${BUILD_TARGET}" ]; then echo "ERROR: BUILD_TARGET is not defined" && exit 1; fi

echo BUILD_TARGET=${BUILD_TARGET}
echo BUILD_OPTIONS=${BUILD_OPTIONS}
echo BUILD_CMAKE_GENOPTIONS=${BUILD_CMAKE_GENOPTIONS}
echo BUILD_CMAKE_BUILDOPTIONS=${BUILD_CMAKE_BUILDOPTIONS}
echo BUILD_NATIVE_OPTIONS=${BUILD_NATIVE_OPTIONS}

set -e -o pipefail

BUILD_JOBS=`nproc --all`

# mkdir -p ${UT_TEST_BUILD_DIR}
# cmake -B ${UT_TEST_BUILD_DIR}/_build_qnx_aarch64_ --toolchain=${UT_TEST_PATH}/toolchains/qnx_toolchain_file_coco_ntoaarch64le -S ${UT_TEST_PATH}/qnx_aarch64 --install-prefix ${UT_TEST_BUILD_DIR}/_qnx_aarch64_bin_  -DTARGET_PLATFORMS_OS=qnx_aarch64
# make -C ${UT_TEST_BUILD_DIR}/_build_qnx_aarch64_ -j${BUILD_JOBS}
# make -C ${UT_TEST_BUILD_DIR}/_build_qnx_aarch64_/ install

cmake -B ${UT_TEST_BUILD_DIR}/_build_linux_x86_ --toolchain=${UT_TEST_PATH}/toolchains/gcc.cmake -S ${UT_TEST_PATH}/linux_x86 --install-prefix ${UT_TEST_BUILD_DIR}/_linux_x86_bin_ -DTARGET_PLATFORMS_OS=linux_x86_64
make -C ${UT_TEST_BUILD_DIR}/_build_linux_x86_ -j${BUILD_JOBS}
make -C ${UT_TEST_BUILD_DIR}/_build_linux_x86_/ install

if [ "$TARGET_VENDOR" != "platform" ];then
    #build project unitest
    cmake -B ${CUST_TEST_BUILD_DIR}/_build_linux_x86_ --toolchain=${UT_TEST_PATH}/toolchains/gcc.cmake -S ${CUSTOMER_TEST_PATH}/linux_x86 --install-prefix ${UT_TEST_BUILD_DIR}/_linux_x86_bin_/unitest/$TARGET_VENDOR -DTARGET_PLATFORMS_OS=linux_x86_64
    make -C ${CUST_TEST_BUILD_DIR}/_build_linux_x86_ -j${BUILD_JOBS}
    make -C ${CUST_TEST_BUILD_DIR}/_build_linux_x86_/ install
fi