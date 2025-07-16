#!/bin/bash

echo "Build ESM package..."

. core-utils.sh

source ${HR_TOP_DIR}/boschadpter/scripts/bosch_build_api.sh

TARGET_COMP_DIR="../../system/esm"
ESM_TEST_SHELL_DIR="${HR_TOP_DIR}/../../system/esm/esmTestEntity/Executable"
ESM_CUSTOMER=${RB_CUSTOMER_NAME%"_qnx"}
SWITCH_BIN_PATH=$(echo "${ESM_CUSTOMER}_${RB_VEHICLE_TYPE}" | tr '[:upper:]' '[:lower:]')
SWITCH_FIRMWARE_DIR="${HR_TOP_DIR}/../../3rdparty/firmware/eth_switch/${SWITCH_BIN_PATH}"
echo "SWITCH_FIRMWARE_DIR=$SWITCH_FIRMWARE_DIR"
function install_package()
{
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/esm
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/* ${RB_INSTALL_PATH}/opt/
}

function build_all() {
	# options
	echo "Start building esm ..."

	export BUILD_OPTIONS="-experimental"

    vrte_build_module $OUT_DIR $BUILD_OPTIONS
}

function post_build() {

        echo "Install esm binary and configuration files ..."
        
        mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/esm/bin
        mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/esm/etc
        mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/esm/firmware/eth_switch/release
        mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/esm/firmware/eth_switch/pmt
        mkdir -p ${TARGET_DEPLOY_DIR}/opt/bin
        #mkdir -p ${RB_INSTALL_PATH}/rootfs/usr/sbin
        mkdir -p ${SRC_INSTALL_DIR}/../etc/eth 
        
        cp -rf ${OUT_DIR}/_bin_qnx8_$RB_TARGET_ARCHITECTURE/opt/app/esm/bin/* ${RB_INSTALL_PATH}/opt/app/esm/bin
        #---for  eth monitor and esmtest is in /system/usr/sbin for qnx 
        ##cp -rf ${ESM_TEST_SHELL_DIR}/*.sh    ${RB_INSTALL_PATH}/rootfs/usr/sbin/ 
        ##chmod u+x ${RB_INSTALL_PATH}/rootfs/usr/sbin/*.sh
        cp -rf ${ESM_TEST_SHELL_DIR}/*.sh  ${TARGET_DEPLOY_DIR}/opt/bin/
        chmod u+x ${TARGET_DEPLOY_DIR}/opt/bin/*.sh
        #--for project using qnx, customer special config from customer/eth path
        if [ -d "${ROOT_CUSTOMER_PATH}/eth" ]; then
            cp -rf ${ROOT_CUSTOMER_PATH}/eth/*  ${SRC_INSTALL_DIR}/../etc/eth/
        fi
        
        if [ -n "$(ls -A ${SWITCH_FIRMWARE_DIR}/release 2>/dev/null)" ]; then
            rm -rf ${TARGET_DEPLOY_DIR}/opt/app/esm/firmware/eth_switch/release/*
            cp -rf ${SWITCH_FIRMWARE_DIR}/release/* ${TARGET_DEPLOY_DIR}/opt/app/esm/firmware/eth_switch/release
        fi
        if [ -n "$(ls -A ${SWITCH_FIRMWARE_DIR}/pmt 2>/dev/null)" ]; then
            rm -rf ${TARGET_DEPLOY_DIR}/opt/app/esm/firmware/eth_switch/pmt/*
            cp -rf ${SWITCH_FIRMWARE_DIR}/pmt/*     ${TARGET_DEPLOY_DIR}/opt/app/esm/firmware/eth_switch/pmt
        fi
        #cp -rf ${OUT_DIR}/_bin_qnx8_$RB_TARGET_ARCHITECTURE/opt/vrte/dev-aap-dlt/etc/* ${RB_INSTALL_PATH}/opt/vrte/dev-aap-dlt/etc/
        
}

function clean()
{
    echo "Clean the build ..."
    if [ -d $OUT_DIR ]; then
        rm -rf $OUT_DIR
    fi
    if [ -d ./_log ]; then
        rm -rf ./_log
    fi
}


cd $(dirname $0)

set_out_path

echo "$HR_TOP_DIR/out/tmp_environment_variables.sh"

if [ -e $HR_TOP_DIR/out/tmp_environment_variables.sh ]; then
	echo "source tmp environment variables ..."
	source $HR_TOP_DIR/out/tmp_environment_variables.sh
fi


cmd=$1
if [ "$cmd" = "clean" ]; then
	echo "Start to clean"
	clean
elif [ "$cmd" = "all" ]; then
	echo "Start to build"
	build_all
	post_build
else
	echo "Nothing happended"
fi
