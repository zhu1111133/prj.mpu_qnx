#!/bin/bash

echo "ETH: Build ETH package..."

. core-utils.sh

TARGET_COMP_DIR="../../customers/${CUSTOMER_VARIANT}/eth"


function setup_env() {
    echo "$HR_TOP_DIR/out/tmp_environment_variables.sh"

    if [ -e "$HR_TOP_DIR/out/tmp_environment_variables.sh" ]; then 
        echo "ETH: source tmp environment variables ..."
        source "$HR_TOP_DIR/out/tmp_environment_variables.sh" 
    fi
    
    current_path=`pwd`
    relative_path=${current_path#${ROOT_PATH}/}
    export OUT_DIR="${OUTPUT_BUILD_DIR}/${relative_path}"
    echo "ETH: ${OUT_DIR} out of source build"
    mkdir -p ${OUT_DIR}
}

function clean() {
    echo "ETH: Clean the build directory..."
    rm -rf "${OUT_DIR}" 
    if [ -d "./_log" ]; then
        rm -rf "./_log"
    fi
}

function install_package()
{
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/eth

    # defaultip.sh: prefer customer override, fallback to SDK default script.
    # bsw.build requires this file in deploy image, so always provide one.
    local customer_defaultip="${ROOT_PROJECT_PATH}/customers/${RB_CUSTOMER_NAME}/eth/defaultip.sh"
    local sdk_defaultip="${ROOT_PROJECT_PATH}/chipcode/j6b_sdk/prebuilt/aarch64le/bin/defaultip.sh"

    if [ -f "${customer_defaultip}" ]; then
        cp -fP "${customer_defaultip}" "${RB_INSTALL_PATH}/opt/eth/defaultip.sh"
        echo customer > "${RB_INSTALL_PATH}/opt/eth/.defaultip_mode"
    elif [ -f "${sdk_defaultip}" ]; then
        cp -fP "${sdk_defaultip}" "${RB_INSTALL_PATH}/opt/eth/defaultip.sh"
        echo platform > "${RB_INSTALL_PATH}/opt/eth/.defaultip_mode"
    else
        echo "ETH: defaultip.sh not found in customer or SDK fallback locations"
        return 1
    fi

    # ETH config
    # if ip_config override files available?
    if [ -d "ip_config_override/$RB_CUSTOMER_NAME" ]; then
        if [ -d "ip_config_override/${RB_CUSTOMER_NAME}/${PROJECT_VARIANT}" ]; then
            echo "Customer $RB_CUSTOMER_NAME has special ip_config_override files, copy them to opt folder."
            cp -rfP ip_config_override/${RB_CUSTOMER_NAME}/${PROJECT_VARIANT}/* ${RB_INSTALL_PATH}/opt/eth/
        else
            echo "Customer $RB_CUSTOMER_NAME has ip_config_override files, copy them to opt folder."
            cp -rfp ip_config_override/${RB_CUSTOMER_NAME}/* ${RB_INSTALL_PATH}/opt/eth/
        fi
    fi

    # copy "ip_config_override.txt" as how to
    if [ -f "ip_config_override/ip_config_override.txt" ]; then
        cp -fP ip_config_override/ip_config_override.txt ${RB_INSTALL_PATH}/opt/eth/ip_config_override.txt
    fi

}

function build_all() {
    # options
    echo "ETH: Start building all ..."

    export BUILD_OPTIONS="-experimental"
    
    set -e -o pipefail
    
    vrteb.sh install -o "$OUT_DIR"  -s "$(pwd)" $BUILD_OPTIONS -a "$VRTEB_ARCH" 

    if [ $? -eq 0 ]; then
       install_package
    fi
}

function post_build() {

    echo "ETH: Install binary and configuration files ..."
    echo "ETH: Dummy"
}

setup_env

cmd=$1
if [ "$cmd" = "clean" ]; then
    echo "ETH: Start to clean"
    clean
elif [ "$cmd" = "all" ]; then
    echo "ETH: Start to build"
    build_all
    post_build
else
    echo "ETH: Nothing happened"
fi