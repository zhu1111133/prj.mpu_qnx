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

ROOT_VRTE_PATH=$(pwd)/../../autosar_adaptive/vrte_linux/
TARGET_ARCHITECTURE=$1
VRTE_TOOL_ROOT="$ROOT_VRTE_PATH/../vrte_tool"
export VRTE_ARCH_ROOT="$ROOT_VRTE_PATH/prebuilds/$TARGET_ARCHITECTURE"
export VRTE_SDK_ROOT="$VRTE_ARCH_ROOT/sdk"
export VRTE_TOOL_ROOT="$VRTE_TOOL_ROOT"


ROOT_COMPILER_PATH=$(pwd)/../../chipcode/j6e_sdk/out/host/toolchain/


FONT_RED='\033[31m'
FONT_YELLOW='\033[33m'
FONT_BLUE='\033[32m'
COLOR_DISABLE='\033[0m'
COLOR_HIGHLIGHT='\033[1m'

if [ -d "$VRTE_TOOL_ROOT/vrteb/bin" ]
then
	export PATH=$VRTE_TOOL_ROOT/vrteb/bin:${PATH}
else
	echo -e "${FONT_RED}ERROR: $VRTE_TOOL_ROOT/vrteb/bin not found.${COLOR_DISABLE}"
	exit 1
fi

echo "Searching for Linux SDK ..."

export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_HS=$VRTE_SDK_ROOT
export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS1=$VRTE_SDK_ROOT

export RB_VRTE_TOOLS_HOME=$VRTE_TOOL_ROOT
export RB_CFG_PATH=$ROOT_CUSTOMER_PATH/vrte_cfg
export RB_INSTALL_PATH=$TARGET_DEPLOY_DIR
export VRTEB_SDK_COMPILER_HOME1=$ROOT_COMPILER_PATH/arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/bin

set -e -o pipefail

