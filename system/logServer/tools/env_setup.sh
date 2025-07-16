#!/bin/bash -x
# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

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

echo -e "Script:\t"    $0
echo -e "Date:\t"      $(date)
echo -e "Node:\t"      $(hostname)
echo -e "User:\t"      $USER
echo

TARGET_ARCHITECTURE=$1
TARGET_OS=$2
CUSTOMER_NAME=$3
PROJ_CFG_ROOT=$(pwd)/../../


export BUILD_TARGET="${TARGET_OS}_${TARGET_ARCHITECTURE}"
RB_CUSTOMER_NAME=$TARGET_CUSTOMER

check_path_exists() {
    local path=$1
    if [ -z "$path" ]; then
        echo "Error: No path provided."
        exit 1
    fi

    if [ -e "$path" ]; then
        return 0
    else
        echo "Path does not exist: $path"
        exit 1
    fi
}

if [ "$CUSTOMER_NAME" = "ppj_fvg4" ]; then

    
	RB_CFG_PATH=${PROJ_CFG_ROOT}/customers/ppj_fvg4/vrte_cfg/
    
    
<<<<<<< HEAD
    QNX_SDK_PATH=${PROJ_CFG_ROOT}/chipcode/j6b_sdk/build_tools/Compiler/qnx800/
    VRTE_TOOLS_PATH=${PROJ_CFG_ROOT}/autosar_adaptive/vrte_tool_qnx8/
    VRTE_ROOT=${PROJ_CFG_ROOT}/autosar_adaptive/vrte_qnx
    VRTE_SDK_PATH=${VRTE_ROOT}/prebuilds/$TARGET_ARCHITECTURE/sdk/
    RB_TARGET_ARCHITECTURE=$TARGET_ARCHITECTURE
=======
        QNX_SDK_PATH=${PROJ_CFG_ROOT}/chipcode/j6e_sdk_qnx/build_tools/Compiler/qnx800/
        VRTE_TOOLS_PATH=${PROJ_CFG_ROOT}/autosar_adaptive/vrte_tool_qnx8/
        VRTE_ROOT=${PROJ_CFG_ROOT}/autosar_adaptive/vrte_qnx
        VRTE_SDK_PATH=${VRTE_ROOT}/prebuilds/$TARGET_ARCHITECTURE/sdk/
        RB_TARGET_ARCHITECTURE=$TARGET_ARCHITECTURE
        
        export RB_VRTE_BUILD_HOME=$VRTE_SDK_PATH
        # export RB_VRTE_6I_SDK_QNX8_HOME=${QNX_SDK_PATH}
        export RB_VRTE_6I_SDK_QNX_HOME=${QNX_SDK_PATH}
        # export RB_VRTE_6i_SDK_QNX8_AARCH64_TARGET_FS1=${VRTE_ROOT}/prebuilds/$TARGET_ARCHITECTURE/
        export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS1=${VRTE_ROOT}/prebuilds/$TARGET_ARCHITECTURE/
        

    else
        VRTE_TOOLS_PATH=${PROJ_CFG_ROOT}/autosar_adaptive/vrte_tool/
        VRTE_ROOT=${PROJ_CFG_ROOT}/autosar_adaptive/vrte_linux
        VRTE_SDK_PATH=${VRTE_ROOT}/prebuilds/$TARGET_ARCHITECTURE/sdk/
        RB_TARGET_ARCHITECTURE=$TARGET_ARCHITECTURE

        export RB_VRTE_BUILD_HOME=$VRTE_SDK_PATH
        export RB_VRTE_6I_SDK_LINUX_AARCH64_HOME=${QNX_SDK_PATH}
        export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS1=${QNX_SDK_PATH}
        export RB_VRTE_6i_SDK_LINUX_AARCH64_TARGET_FS1=${VRTE_ROOT}/prebuilds/$TARGET_ARCHITECTURE/
        # export RB_VRTE_6i_SDKS=${VRTE_ROOT}/prebuilds/$TARGET_ARCHITECTURE/sdk/
        export VRTEB_SDK_COMPILER_HOME1=${PROJ_CFG_ROOT}/chipcode/j6e_sdk/out/host/toolchain//arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/bin

    fi
>>>>>>> 4c7eb3c07 (MPCGIV-2908 folder name to qnx)
    
    export RB_VRTE_BUILD_HOME=$VRTE_SDK_PATH
    # export RB_VRTE_6I_SDK_QNX8_HOME=${QNX_SDK_PATH}
    export RB_VRTE_6I_SDK_QNX_HOME=${QNX_SDK_PATH}
    # export RB_VRTE_6i_SDK_QNX8_AARCH64_TARGET_FS1=${VRTE_ROOT}/prebuilds/$TARGET_ARCHITECTURE/
    export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS1=${VRTE_ROOT}/prebuilds/$TARGET_ARCHITECTURE/
else
    echo "Unsupported CUSTOMER_NAME: $CUSTOMER_NAME"
    exit 1
fi


FONT_RED='\033[31m'
FONT_YELLOW='\033[33m'
FONT_BLUE='\033[32m'
COLOR_DISABLE='\033[0m'
COLOR_HIGHLIGHT='\033[1m'

if [ -d "$VRTE_TOOLS_PATH/vrteb/bin" ]
then
	export PATH=$VRTE_TOOLS_PATH/vrteb/bin:${PATH}
else
	echo -e "${FONT_RED}ERROR: $VRTE_TOOLS_PATH/vrteb/bin not found.${COLOR_DISABLE}"
	exit 1
fi

if [ "$TARGET_OS" = "qnx" ]; then
    echo "Searching for QNX SDK ..."

    if [ ! -f "$QNX_SDK_PATH/qnxsdp-env.sh" ]; then
            #vrteb.sh setting set sdk.qnx.profile2.path=$QNX_SDK_PATH
            echo "----------------------------------"
            echo -e "${FONT_RED} ERROR: QNX SDK not found in $QNX_SDK_PATH"
            echo "----------------------------------"
            exit 1
    fi

    source "$QNX_SDK_PATH/qnxsdp-env.sh"

    # export RB_VRTE_6I_SDK_QNX_HOME=$VRTE_SDK_PATH
    
    #. ${QNX_SDK_PATH}
    echo "qnx sdk initialized!"

fi

echo "Searching for Linux SDK ..."

# export RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS1="${VRTE_SDK_PATH}"
# export RB_VRTE_6i_SDK_QNX8_AARCH64_TARGET_FS1="${VRTE_SDK_PATH}"

export DEPLOY_LOG_DIR=${PROJ_CFG_ROOT}/build/
export RB_INSTALL_PATH=$TARGET_DEPLOY_DIR
#export VRTEB_SDK_COMPILER_HOME1=$ROOT_COMPILER_PATH/arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/bin
export CMAKE_VARIABLE=" -DVRTE_ARCH_ROOT=$VRTE_ARCH_ROOT -DCMAKE_FIND_ROOT_PATH=$VRTE_SDK_PATH -DRB_CFG_PATH=$RB_CFG_PATH "

set -e -o pipefail


echo "---------------------------------------------------"
echo "TARGET_ARCHITECTURE=${TARGET_ARCHITECTURE}"
echo "TARGET_OS=${TARGET_OS}"
echo "CUSTOMER_NAME=${CUSTOMER_NAME}"
echo "VRTE_SDK_PATH=${VRTE_SDK_PATH}"
echo "VRTE_TOOLS_PATH=${VRTE_TOOLS_PATH}"
echo "RB_CFG_PATH=${RB_CFG_PATH}"
echo "RB_VRTE_BUILD_HOME=${RB_VRTE_BUILD_HOME}"
check_path_exists $VRTE_SDK_PATH
check_path_exists $VRTE_TOOLS_PATH
check_path_exists ${RB_CFG_PATH}
echo "---------------------------------------------------"


