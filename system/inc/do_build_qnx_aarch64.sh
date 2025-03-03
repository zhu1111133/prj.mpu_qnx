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

RB_VRTE_VERSION=R23-06
RB_VRTE_TOOL_ROOT='/opt/VRTE'
QNX_SDK_ROOT='/opt'

# export build flags
export BUILD_TARGET="qnx_aarch64"
export BUILD_OPTIONS="-sca2 -experimental"
export BUILD_CMAKE_GENOPTIONS="-DCMAKE_BUILD_TYPE=RelWithDebInfo -DTARGET=QNX"

if [ -d "$RB_VRTE_TOOL_ROOT/$RB_VRTE_VERSION/Tools/vrteb/bin" ]
then
	export PATH=$RB_VRTE_TOOL_ROOT/$RB_VRTE_VERSION/Tools/vrteb/bin:${PATH}
else
	echo "ERROR: $RB_VRTE_TOOL_ROOT/$RB_VRTE_VERSION/Tools/vrteb/bin not found."
	exit 1
fi

#if [ -f "$RB_VRTE_TOOL_ROOT/$RB_VRTE_VERSION/Tools/vrteb/bin/vrteb.sh" ]
#then
#	chmod +x $RB_VRTE_TOOL_ROOT/$RB_VRTE_VERSION/Tools/vrteb/bin/*.sh
#fi

echo "Searching for QNX SDK ..."
RB_QNX_HOME_TRY1=$QNX_SDK_ROOT/qnx-sdk-7.1.0-platform-20210215-v1-linux
RB_QNX_HOME_TRY2=$ROOT_DIR/../../driveos/qnx_sdp71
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
echo "found!"
echo "RB_QNX_HOME=${RB_QNX_HOME}"
export RB_VRTE_QNX_SDK_ENV=${RB_QNX_HOME}/qnxsdp-env.sh
echo "qnx sdk initializing ..."
. ${RB_VRTE_QNX_SDK_ENV}
echo "qnx sdk initialized!"

# RB_VRTE_VERSION=R21-10
# RB_VRTE_6i_HOME=/opt/VRTE/$RB_VRTE_VERSION/6i
# RB_VRTE_6i_SDKS=$RB_VRTE_6i_HOME/SDKs
# export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS1="${RB_VRTE_6i_SDKS}/qnx_aarch64/fs1/target"
# export RB_VRTE_6i_SDK_QNX_X86_64_TARGET_FS1="${RB_VRTE_6i_SDKS}/qnx_x86_64/fs1/target"
export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_HS="${ROOT_DIR}/../vrte/prebuild/qnx_aarch64/vrte/sdk/opt/vrte"
export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS1="${ROOT_DIR}/../vrte/prebuild/qnx_aarch64/vrte/sdk/opt/vrte"

#chmod +x build_vrteb.sh


./build_vrteb.sh
