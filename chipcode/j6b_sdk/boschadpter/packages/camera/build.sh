#!/bin/bash

echo "Build camera package..."

. core-utils.sh

TARGET_COMP_DIR="../../system/camera"
SRC_PATH=${HR_TOP_DIR}/${TARGET_COMP_DIR}
MODULE_OUT_DIR=${OUTPUT_BUILD_DIR}/camera

function install_package()
{
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/camera/bin
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/camera/etc
    cp -rfP ${OUT_DIR}/_bin_$VRTEB_ARCH/opt/app/camera/bin/* ${RB_INSTALL_PATH}/opt/app/camera/bin
    cp -rfP ${MODULE_OUT_DIR}/cfg ${RB_INSTALL_PATH}/opt/app/camera/bin
    cp -rfP ${MODULE_OUT_DIR}/fonts ${RB_INSTALL_PATH}/opt/app/camera/bin
    cp -rfP ${MODULE_OUT_DIR}/shader ${RB_INSTALL_PATH}/opt/app/camera/bin
    cp -rfP ${MODULE_OUT_DIR}/camera_test.sh ${RB_INSTALL_PATH}/opt/app/camera/bin
}

function all()
{
    echo "Start building all ..."
    TARGET_ARCHITECTURE=$RB_TARGET_ARCHITECTURE

    mkdir -p ${MODULE_OUT_DIR}
    cp -rp ${SRC_PATH}/* ${MODULE_OUT_DIR}/

    ./do_build.sh

    if [ $? -eq 0 ]; then
        install_package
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
	echo "start to clean"
	clean
elif [ "$cmd" = "all" ]; then
	echo "start to vrte"
	all
fi