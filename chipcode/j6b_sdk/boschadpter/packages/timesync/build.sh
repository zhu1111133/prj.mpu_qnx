#!/bin/bash

echo "Build timesync package..."

. core-utils.sh

TARGET_COMP_DIR="../../system/timesync"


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
	
	vrteb.sh install -o $OUT_DIR  -s $(pwd) $BUILD_OPTIONS -a $VRTEB_ARCH --cb
}

function post_build() {

    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/timesync/bin
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/timesync/etc

    cp -rf ${OUT_DIR}/_bin_qnx8_$RB_TARGET_ARCHITECTURE/opt/app/timesync/bin/* ${RB_INSTALL_PATH}/opt/app/timesync/bin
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