#!/bin/bash -e
# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************
 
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
 
echo -e "Script:\t"    $0
echo -e "Date:\t"      $(date)
echo -e "Node:\t"      $(hostname)
echo -e "User:\t"      $USER
echo
 
ROOT_DIR=$(pwd)
echo ROOT_DIR=${ROOT_DIR}

RB_VRTE_VERSION=R22-08
RB_VRTE_TOOL_ROOT='/opt/VRTE'
QNX_SDK_ROOT='/opt'
#RB_VRTE_TOOL_ROOT='/home/lol3sgh/opt/VRTE'
#QNX_SDK_ROOT='/home/lol3sgh/opt'

# export build flags
export BUILD_TARGET="qnx_x86_64"
export BUILD_OPTIONS="-experimental"
#export BUILD_OPTIONS="-sca2 -experimental"
#export BUILD_CMAKE_GENOPTIONS="-DCMAKE_BUILD_TYPE=RelWithDebInfo -DTARGET=QNX"

if [ -d "$RB_VRTE_TOOL_ROOT/$RB_VRTE_VERSION/Tools/vrteb/bin" ]
then
	export PATH=$RB_VRTE_TOOL_ROOT/$RB_VRTE_VERSION/Tools/vrteb/bin:${PATH}
else
	echo "ERROR: $RB_VRTE_TOOL_ROOT/$RB_VRTE_VERSION/Tools/vrteb/bin not found."
	exit 1
fi

echo "Searching for QNX SDK ..."
RB_QNX_HOME_TRY1=$QNX_SDK_ROOT/qnx-sdk-7.1.0-platform-20210215-v1-linux
RB_QNX_HOME_TRY2=
if [ -f "${RB_QNX_HOME_TRY1}/qnxsdp-env.sh" ]; then
	export RB_QNX_HOME=${RB_QNX_HOME_TRY1}
elif [ -f "${RB_QNX_HOME_TRY2}/qnxsdp-env.sh" ]; then
	export RB_QNX_HOME=${RB_QNX_HOME_TRY2}
else
	echo "----------------------------------"
	echo ERROR: QNX SDK not found in ${RB_QNX_HOME_TRY1} or ${RB_QNX_HOME_TRY2} 
	echo "----------------------------------"
	exit 1
fi

echo "RB_QNX_HOME=${RB_QNX_HOME}"
export RB_VRTE_QNX_SDK_ENV=${RB_QNX_HOME}/qnxsdp-env.sh
echo "qnx sdk initializing ..."
. ${RB_VRTE_QNX_SDK_ENV}
echo "qnx sdk initialized!"

RB_VRTE_6i_HOME=${RB_VRTE_TOOL_ROOT}/${RB_VRTE_VERSION}/6i
RB_VRTE_6i_SDKS=$RB_VRTE_6i_HOME/SDKs
export RB_VRTE_6I_SDK_QNX_HOME="$QNX_SDK_ROOT/qnx-sdk-7.1.0-platform-20210215-v1"
#export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_HS="${RB_VRTE_6i_SDKS}/qnx_aarch64/fs1/target/opt/vrte"
#export RB_VRTE_6i_SDK_QNX_X86_64_TARGET_HS="${RB_VRTE_6i_SDKS}/qnx_x86_64/fs1/target/opt/vrte"
export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS1="${RB_VRTE_6i_SDKS}/qnx_aarch64/fs1/target/opt/vrte"
export RB_VRTE_6i_SDK_QNX_X86_64_TARGET_FS1="${RB_VRTE_6i_SDKS}/qnx_x86_64/fs1/target/opt/vrte"

if [ -z "${BUILD_TARGET}" ]; then echo "ERROR: BUILD_TARGET is not defined" && exit 1; fi

echo BUILD_TARGET=${BUILD_TARGET}
echo BUILD_OPTIONS=${BUILD_OPTIONS}
echo BUILD_CMAKE_GENOPTIONS=${BUILD_CMAKE_GENOPTIONS}
echo BUILD_CMAKE_BUILDOPTIONS=${BUILD_CMAKE_BUILDOPTIONS}
echo BUILD_NATIVE_OPTIONS=${BUILD_NATIVE_OPTIONS}

# vrteb.sh install -a ${BUILD_TARGET} ${BUILD_OPTIONS}  -m ${ROOT_DIR}/init_tools.sh -Dsdk.qnx.profile1.path=${RB_QNX_HOME} -Dqnx.sdk.path=${RB_QNX_HOME} -Dvrte.sdk.fs1.aarch64.path=${ROOT_DIR}/_dep_QNX_aarch64 -Dvrte.sdk.fs1.x86_64.path=${ROOT_DIR}/_dep_QNX_x86_64 --c ${BUILD_CMAKE_GENOPTIONS} --cb ${BUILD_CMAKE_BUILDOPTIONS} -- ${BUILD_NATIVE_OPTIONS}
vrteb.sh install -o ${ROOT_DIR}/build -s ${ROOT_DIR}  -a ${BUILD_TARGET} ${BUILD_OPTIONS} --c -DUSE_WOLFSSL_LIC_AVAILABLE=OFF > compile.log

 
