#!/bin/bash

echo "Build PRD package..."

. core-utils.sh

TARGET_COMP_DIR="../../system/prd"


function setup_env() {
	echo "$HR_TOP_DIR/out/tmp_environment_variables.sh"

	if [ -e $HR_TOP_DIR/out/tmp_environment_variables.sh ]; then
		echo "source tmp environment variables ..."
		source $HR_TOP_DIR/out/tmp_environment_variables.sh
	fi

	set_out_path
}

function clean() {
	echo "Clean the build directory..."
    rm -rf ${OUT_DIR}
}

function build_all() {
	# options
	echo "Start building all ..."
	export BUILD_OPTIONS="-experimental"
	
	set -e -o pipefail
	
	# vrteb.sh install -o $OUT_DIR  -s $(pwd) $BUILD_OPTIONS -a $VRTEB_ARCH --cb -DUSE_WOLFSSL_LIC_AVAILABLE=OFF
    vrteb.sh install -o $OUT_DIR  -s $(pwd) $BUILD_OPTIONS -a $VRTEB_ARCH --cb
}

function post_build() {

	echo "Install binary and configuration files ..."

    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/app_monitor/bin
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/app_monitor/etc/prd/app_monitor
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/app_monitor/etc/prd/updateguard

    cp -rf $OUT_DIR/_bin_$VRTEB_ARCH/opt/app/app_monitor/bin/*    ${RB_INSTALL_PATH}/opt/app/app_monitor/bin/
    # cp -rf ${OUT_DIR}/_bin_linux_ubuntu_$TARGET_ARCHITECTURE/opt/app/app_monitor/etc/prd/app_monitor/* ${MODULE_RUNTIME_DIR}/opt/app/app_monitor/etc/prd/app_monitor/
    cp -rf $OUT_DIR/_bin_$VRTEB_ARCH/opt/app/app_monitor/etc/prd/updateguard/* ${RB_INSTALL_PATH}/opt/app/app_monitor/etc/prd/updateguard/

}

setup_env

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