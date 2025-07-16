#!/bin/bash

echo "Build bootchartq package..."

. core-utils.sh

TARGET_COMP_DIR="../../debug/bootchartq"
SRC_PATH=${HR_TOP_DIR}/${TARGET_COMP_DIR}
MODULE_OUT_DIR=${OUTPUT_BUILD_DIR}/bootchartq

function install_package()
{
    #install to ifs
    #cp -rfP ${OUT_DIR}/build/bootchartq ${HR_TOP_DIR}/install/aarch64le/sbin/

    #install to opt
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/bootchartq
    cp -rfP ${OUT_DIR}/build/bootchartq ${TARGET_DEPLOY_DIR}/opt/bootchartq/
    cp -rfP ${ROOT_PROJECT_PATH}/debug/bootchartq/src/bootchart.sh ${TARGET_DEPLOY_DIR}/opt/bootchartq/bootchart.sh
    chmod 777 ${TARGET_DEPLOY_DIR}/opt/bootchartq/bootchart.sh

}

function all()
{
    echo "Start building all ..."

    #env
    echo "ROOT_CUSTOMER_PATH=$ROOT_CUSTOMER_PATH"
    echo "OUT_DIR=$OUT_DIR"
    echo "CROSS_COMPILE=$CROSS_COMPILE"
    echo "HR_TOP_DIR=${HR_TOP_DIR}"
    TARGET_ARCHITECTURE=$RB_TARGET_ARCHITECTURE

    export RB_INSTALL_PATH=$TARGET_DEPLOY_DIR
    if [ "$TARGET_ARCHITECTURE" == "x86_64" ]; then
        echo "Generate makefile for target $TARGET_ARCHITECTURE"
        cmake -S ${ROOT_PROJECT_PATH}/debug/bootchartq -B $OUT_BUILD_DIR -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_INSTALL_PREFIX=$OUT_DIR
    elif [ "$TARGET_ARCHITECTURE" == "aarch64" ]; then
        echo "Generate makefile for target $TARGET_ARCHITECTURE"
        cmake -S ${ROOT_PROJECT_PATH}/debug/bootchartq -B $OUT_BUILD_DIR -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_INSTALL_PREFIX=$OUT_DIR -DCMAKE_C_COMPILER="${QNX_HOST}/usr/bin/ntoaarch64-gcc" -DCMAKE_CXX_COMPILER="${QNX_HOST}/usr/bin/ntoaarch64-g++"
    else
        echo "Target architecture \'$TARGET_ARCHITECTURE\' is not supported."
        exit 1
    fi

    cd $OUT_BUILD_DIR
    if [ $? -ne 0 ]; then
        echo "Directory:$OUT_BUILD_DIR is not exist."
        exit 1
    fi
    make
    if [ $? -ne 0 ]; then
        echo "Build bootchartq failed."
        exit 1
    fi

    install_package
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

OUT_BUILD_DIR=$OUT_DIR/build
OUT_BIN_DIR=$OUT_DIR/bin

cmd=$1
if [ "$cmd" = "clean" ]; then
	echo "start to clean"
	clean
elif [ "$cmd" = "all" ]; then
	echo "start to vrte"
	all
fi