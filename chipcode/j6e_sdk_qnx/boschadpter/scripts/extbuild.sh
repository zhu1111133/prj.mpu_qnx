#!/bin/bash

if [ -e $HR_TOP_DIR/out/tmp_environment_variables.sh ]; then
	echo "source tmp environment variables ..."
	source $HR_TOP_DIR/out/tmp_environment_variables.sh
fi

function build_allmodules
{
    if [[ "$1" == "--help" ]];then
        echo "build all image in partition config"
        return
    fi

    configure_vrte_environment

    echo "build_allmodules"

    export HR_BUILD_ALL_FROM_TOP="true"
    # List relationship information
    echo "============================================"
    echo "TARGET_ARCH=${ARCH}"
    echo "TARGET_MODE=${HR_TARGET_MODE}"
    echo "TARGET_CHIP=${HR_TARGET_PROJECT}"
    echo "TARGET_BASE_BOARD=${HR_BASE_BOARD_TYPE}"
    echo "TARGET_SUB_BOARD=${HR_SUB_BOARD_TYPE}"
    echo "TARGET_TOOLCHAIN_CONFIG=${TOOLCHAIN_NAME}"
    echo "============================================"

    # Start to call each project
    paral_build.py build all

    log_file=$(ls -td "${OUTPUT_LOG_DIR}"/* | head -n 2)
    echo "******************************"
    echo "* Log path: "
    echo "* Compile log path: $(ls -td "${OUTPUT_LOG_DIR}"/*/ | head -n 1)"
    echo "******************************"
    echo "******************************"
    echo "  Compile all modules OK !!!"
    echo "******************************"

}

function build_modulewithvrte
{
    configure_vrte_environment

    build_module $@
}

function build_allwithvrte
{
    configure_vrte_environment

    build_all

    install_ota_files

    build_installsymbols
}

function build_installsymbols
{
    echo "Start install symbol files."

    bash ${HR_TOP_DIR}/boschadpter/scripts/install_symbol_files.sh vrte
}

function configure_vrte_environment
{
    export VRTE_TOOL_ROOT="$ROOT_VRTE_PATH/../vrte_tool_r2408_qnx8"
    export VRTE_ARCH_ROOT="$ROOT_VRTE_PATH/prebuilds/$RB_TARGET_ARCHITECTURE"
    export VRTE_SDK_ROOT="$VRTE_ARCH_ROOT/sdk"
    if [ -d "$VRTE_TOOL_ROOT/vrteb/bin" ]
    then
        export PATH=$VRTE_TOOL_ROOT/vrteb/bin:${PATH}
    else
        echo -e "${FONT_RED}ERROR: $VRTE_TOOL_ROOT/vrteb/bin not found.${COLOR_DISABLE}"
        exit 1
    fi

    echo "Searching for QNX SDK ..."
    export RB_VRTE_6I_SDK_QNX8_HOME="${HR_TOP_DIR}/build_tools/Compiler/qnx800"
    echo "RB_VRTE_6I_SDK_QNX8_HOME=$RB_VRTE_6I_SDK_QNX8_HOME"
    export RB_VRTE_6i_SDK_QNX8_AARCH64_TARGET_HS="$VRTE_SDK_ROOT"
    export RB_VRTE_6i_SDK_QNX8_AARCH64_TARGET_FS1="$VRTE_SDK_ROOT"

    export VRTEB_ARCH="qnx8_$RB_TARGET_ARCHITECTURE"
    export RB_CFG_PATH=$ROOT_CUSTOMER_PATH/vrte_cfg
    export RB_INSTALL_PATH=$TARGET_DEPLOY_DIR
    SESSION_ID=$$
    export LOCKFILE=$OUTPUT_DIR/j6_vrteb_$SESSION_ID.lock
    export SESSION_NUM=1
    echo 0 > $LOCKFILE

    if [ -f $ROOT_CUSTOMER_PATH/bosch.build ]
    then
        cp -f $ROOT_CUSTOMER_PATH/bosch.build $HR_TOP_DIR/hardware/minsys-qnx/images/.
    fi

}

function strip_vrte_binary_files
{
    local vrte_binary_path=${RB_INSTALL_PATH}/opt
    result=$(find "${vrte_binary_path}/" -type f -not \( -name "*.bin" -o -name "*.o" -o -name "*.txt" -o -name "*.sh" -o -name "*.conf" -o -name "*.json" \) )
    array=(${result// / })
    for item in ${array[@]}
    do
        echo "strip_vrte_binary_files:"$item
        fileinfo=$(file $item)
        if [[ ${fileinfo} == *", not stripped"* ]]; then
            ntoaarch64-strip --strip-all $item
        fi
    done
}

function install_ota_files
{
    echo "installing ota files"
    
    FILE_NAME=$(basename "${GPT_CONFIG}")
    echo "gpt file name: ${FILE_NAME}"
    echo "copy ${PRODUCT_IMAGE_DIR}/${FILE_NAME} to ${OTA_TOOLS_DIR}/gpt.json"
    cp "${PRODUCT_IMAGE_DIR}/${FILE_NAME}" "${OTA_TOOLS_DIR}/gpt.json"

    PART_OTA_FILE=$(basename "${OTA_CONFIG_FILE}")
    echo "part ota cmd file name: ${PART_OTA_FILE}"
    echo "copy ${OTA_TOOLS_DIR}/${PART_OTA_FILE} to ${OTA_TOOLS_DIR}/part_ota_cmd.json"
    cp "${OTA_TOOLS_DIR}/${PART_OTA_FILE}" "${OTA_TOOLS_DIR}/part_ota_cmd.json"

    echo "install ota files ${SRC_DEVICE_COMMON_DIR}/kconfig_files"
    cp -rf ${SRC_DEVICE_COMMON_DIR}/kconfig_files ${OTA_TOOLS_DIR}

    echo "install ota files ${HR_TOP_DIR}/.config"
    cp -rf ${HR_TOP_DIR}/.config ${OTA_TOOLS_DIR}
}
