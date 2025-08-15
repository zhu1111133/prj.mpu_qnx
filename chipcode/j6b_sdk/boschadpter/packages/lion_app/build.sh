#!/bin/bash

echo "Build Camera package..."

. core-utils.sh

TARGET_COMP_DIR="../../system/swupdate"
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
	# options
	local RB_TARGET_ARCHITECTURE="aarch64"
	APPEND_CXX_OPTIONS+=" -DTARGET_PLATFORMS_OS=${RB_TARGET_ARCHITECTURE}"
	APPEND_CXX_OPTIONS+=" -DENABLE_BUILD_APP=ON"
	APPEND_CXX_OPTIONS+=" -DENABLE_DEBUG=OFF"
	APPEND_CXX_OPTIONS+=" -DENABLE_AUTOSAR=OFF"
	APPEND_CXX_OPTIONS+=" -DENABLE_HR_LIB=OFF"
	APPEND_CXX_OPTIONS+=" -DJ6E_SDK_PATH=${HR_TOP_DIR}"
	APPEND_CXX_OPTIONS+=" -DPROJ_ROOT=${COMP_SRC_DIR}"

	# build config
	cmake -S ${COMP_SRC_DIR} -B ${OUT_DIR} ${APPEND_CXX_OPTIONS} -DCMAKE_EXPORT_COMPILE_COMMANDS=ON --debug-output || {
		echo "cmake configure failed"
		exit 1
	}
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

	mkdir -p ${TARGET_DIR}/opt/app/swupdate
	cp -rf ${OUT_DIR}/bin/* ${TARGET_DIR}/opt/app/swupdate
	cp -rf ${OUT_DIR}/lib/*.so ${TARGET_DIR}/opt/app/swupdate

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
	export MODULE_NAME="lion-app"
	
	make_deb "runtime"
	make_deb "dev"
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