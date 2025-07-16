#!/bin/bash

echo "Build CAMU package..."

. core-utils.sh

source ${HR_TOP_DIR}/boschadpter/scripts/bosch_build_api.sh

TARGET_COMP_DIR="../../system/cameraupdate"
CAMU_TEST_SHELL_DIR="${HR_TOP_DIR}/../../system/cameraupdate/example"
CAMU_CONFIG_DIR="${HR_TOP_DIR}/../../system/cameraupdate/config"
CAMU_CUSTOMER=${RB_CUSTOMER_NAME%"_qnx"}
CAMFW_BIN_PATH=$(echo "${CAMU_CUSTOMER}_${RB_VEHICLE_TYPE}" | tr '[:upper:]' '[:lower:]')
CAMFW_FIRMWARE_DIR="${HR_TOP_DIR}/../../3rdparty/firmware/camera/${CAMFW_BIN_PATH}"
echo "CAMFW_FIRMWARE_DIR=$CAMFW_FIRMWARE_DIR"
function install_package()
{
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/cameraupdate
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/* ${RB_INSTALL_PATH}/opt/
}

function build_all() {
	# options
	echo "Start building cameraupdate ..."

	export BUILD_OPTIONS="-experimental"

    vrte_build_module $OUT_DIR $BUILD_OPTIONS
}

function post_build() {

        echo "Install cameraupdate binary and configuration files ..."
        
        mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/cameraupdate/bin
        mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/cameraupdate/bin/cfg
        mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/cameraupdate/etc
        mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/cameraupdate/firmware/camera

        cp -rf ${OUT_DIR}/_bin_qnx8_$RB_TARGET_ARCHITECTURE/opt/app/cameraupdate/bin/* ${RB_INSTALL_PATH}/opt/app/cameraupdate/bin
        cp -rf ${CAMU_TEST_SHELL_DIR}/*.sh    ${RB_INSTALL_PATH}/opt/app/cameraupdate/bin
        cp -rf ${CAMU_CONFIG_DIR}/${CAMFW_BIN_PATH}/*    ${RB_INSTALL_PATH}/opt/app/cameraupdate/bin/cfg
        chmod u+x ${RB_INSTALL_PATH}/opt/app/cameraupdate/bin/*.sh
        
        if [ -n "$(ls -A ${CAMFW_FIRMWARE_DIR} 2>/dev/null)" ]; then
            rm -rf ${TARGET_DEPLOY_DIR}/opt/app/cameraupdate/firmware/*
            cp -rf ${CAMFW_FIRMWARE_DIR}/* ${TARGET_DEPLOY_DIR}/opt/app/cameraupdate/firmware
        fi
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
