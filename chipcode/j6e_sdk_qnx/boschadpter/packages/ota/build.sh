#!/bin/bash

echo "Build OTA package..."

. core-utils.sh

TARGET_COMP_NAME="ota"
TARGET_COMP_DIR="/opt"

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

    if [ -d ./_log ];then
        rm -rf ./_log
    fi
}

function build_all() {
	# options
	echo "Start building all ..."

	export BUILD_OPTIONS="-experimental"

	echo "ROOT_PROJECT_PATH: ${ROOT_PROJECT_PATH}"
	
	set -e -o pipefail
	
	vrteb.sh install -o $OUT_DIR  -s $(pwd) $BUILD_OPTIONS -a $VRTEB_ARCH --cb
}

function post_build() {
	echo "Install binary and configuration files ..."
    #TODO: update me
	mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/otaclient/bin/
	mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/vpkgmanager/bin/
	mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/pkgmanager/bin/
	mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/flashadapter/bin/
	mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/swupdate/
	mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/liteapp/
    mkdir -p ${TARGET_DEPLOY_DIR}/recoverytool

	cp -rf ${OUT_DIR}/_bin_$VRTEB_ARCH/opt/app/otaclient/bin/*  ${RB_INSTALL_PATH}/opt/app/otaclient/bin/
	cp -rf ${OUT_DIR}/_bin_$VRTEB_ARCH/opt/app/vpkgmanager/bin/*  ${RB_INSTALL_PATH}/opt/app/vpkgmanager/bin/
	cp -rf ${OUT_DIR}/_bin_$VRTEB_ARCH/opt/app/pkgmanager/bin/*  ${RB_INSTALL_PATH}/opt/app/pkgmanager/bin/
	cp -rf ${OUT_DIR}/_bin_$VRTEB_ARCH/opt/app/flashadapter/bin/*  ${RB_INSTALL_PATH}/opt/app/flashadapter/bin/
	cp -rf ${OUT_DIR}/_bin_$VRTEB_ARCH/opt/app/swupdate/*  ${RB_INSTALL_PATH}/opt/app/swupdate/
	cp -rf ${OUT_DIR}/_bin_$VRTEB_ARCH/opt/app/liteapp/*  ${RB_INSTALL_PATH}/opt/app/liteapp/
    cp -rf ${OUT_DIR}/_bin_$VRTEB_ARCH/recoverytool/*  ${RB_INSTALL_PATH}/recoverytool/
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
