#!/bin/bash

echo "Build IPLM package..."

. core-utils.sh

TARGET_COMP_NAME="iplm"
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

function make_deb() {
	local DEB_TYPE=$1
	local TARGET_DIR="${OUT_DIR}/${TARGET_COMP_NAME}_${DEB_TYPE}"

	mkdir -p ${TARGET_DIR}${TARGET_COMP_DIR}
	cp -rf ${OUT_DIR}/_bin_linux_ubuntu_${RB_TARGET_ARCHITECTURE}${TARGET_COMP_DIR}/* ${TARGET_DIR}${TARGET_COMP_DIR}

	mk_deb_package.py --name ${TARGET_COMP_NAME} \
                --pkg_type ${DEB_TYPE} \
                --control ${OUT_DIR}/DEBIAN/control \
                --ori_dir ${TARGET_DIR} \
                --out_dir ${PRODUCT_DEB_DIR}
}

function post_build() {
	echo "Start install IPLM"
	mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/

	echo "TARGET_DEPLOY_DIR: ${TARGET_DEPLOY_DIR}"

	cp -rf ${OUT_DIR}/_bin_qnx8_$RB_TARGET_ARCHITECTURE/opt/app/* ${RB_INSTALL_PATH}/opt/app/

	echo "RB_INSTALL_PATH: ${RB_INSTALL_PATH}"

	echo "RB_TARGET_ARCHITECTURE: ${RB_TARGET_ARCHITECTURE}"
	echo "VRTEB_ARCH: ${VRTEB_ARCH}"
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
