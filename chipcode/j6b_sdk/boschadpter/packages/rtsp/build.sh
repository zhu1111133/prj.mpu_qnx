#!/bin/bash

echo "Build Rtsp package..."

. core-utils.sh

TARGET_COMP_DIR="../../system/rtsp"
COMP_SRC_DIR=""

function setup_env() {
	echo "$HR_TOP_DIR/out/tmp_environment_variables.sh"

	if [ -e $HR_TOP_DIR/out/tmp_environment_variables.sh ]; then
		echo "source tmp environment variables ..."
		source $HR_TOP_DIR/out/tmp_environment_variables.sh
	
	fi

	set_out_path
	COMP_SRC_DIR=${HR_TOP_DIR}/${TARGET_COMP_DIR}
}

function clean() {
	echo "Clean the build directory..."
    rm -rf ${OUT_DIR}
}

function build_all() {

	# build config
	cmake -S ${COMP_SRC_DIR} -B ${OUT_DIR} -DCMAKE_EXPORT_COMPILE_COMMANDS=ON --debug-output
	echo "COMP_SRC_DIR:-----$COMP_SRC_DIR---"
	# make
    cmake --build ${OUT_DIR} --verbose || {
        echo "make failed"
        exit 1
    }
	# install
	cmake --install ${OUT_DIR} --verbose || {
		echo "make failed"
		exit 1
	}
}

function make_deb() {
	local DEB_TYPE=$1
	local TARGET_DIR="${OUT_DIR}/${MODULE_NAME}-${DEB_TYPE}"

	mkdir -p ${TARGET_DIR}/opt/app/rtsp
	mkdir -p ${TARGET_DIR}/opt/app/lib
	cp -rf ${OUT_DIR}/rtsp_client_demo ${TARGET_DIR}/opt/app/rtsp
	cp -rf ${OUT_DIR}/rtsp_server_demo ${TARGET_DIR}/opt/app/rtsp
	cp -rf ${OUT_DIR}/*.so ${TARGET_DIR}/opt/app/lib

	mk_deb_package.py --name ${MODULE_NAME} \
                --pkg_type ${DEB_TYPE} \
                --control ${OUT_DIR}/DEBIAN/control \
                --ori_dir ${TARGET_DIR} \
                --out_dir ${PRODUCT_DEB_DIR}
}

function post_build() {
	echo "Install binary and configuration files ..."

	SRC_DIR=`pwd`
	cp -r $SRC_DIR/DEBIAN $OUT_DIR
	
	echo "PRODUCT_DEB_DIR: ${PRODUCT_DEB_DIR}"
	export MODULE_NAME="rtsp"
	echo "export module name is rtsp"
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
