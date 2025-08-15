#!/bin/bash

echo "Build rb_mt package..."

. core-utils.sh

function install_package()
{
    echo "Install binary and configuration files ..."

    mkdir -p ${TARGET_DEPLOY_DIR}/opt/rbmt/bin
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/rbmt/etc
    cp $OUT_DIR/build/Exe_rbMT ${TARGET_DEPLOY_DIR}/opt/rbmt/bin
    cp ${ROOT_PROJECT_PATH}/system/rb_mt/rbmt_ipcfhal_config.json ${TARGET_DEPLOY_DIR}/opt/rbmt/etc
}


function all()
{
    echo "Start building all ..."
    #env
    echo "ROOT_CUSTOMER_PATH=$ROOT_CUSTOMER_PATH"
    echo "OUT_DIR=$OUT_DIR"
    echo "CROSS_COMPILE=$CROSS_COMPILE"
    TARGET_ARCHITECTURE=$RB_TARGET_ARCHITECTURE

    export RB_INSTALL_PATH=$TARGET_DEPLOY_DIR
    if [ "$TARGET_ARCHITECTURE" == "x86_64" ]; then
        echo "Generate makefile for target $TARGET_ARCHITECTURE"
        cmake -S ${ROOT_PROJECT_PATH}/system/rb_mt -B $OUT_BUILD_DIR -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_INSTALL_PREFIX=$OUT_DIR -DCMAKE_EXPORT_COMPILE_COMMANDS=ON --debug-output
    elif [ "$TARGET_ARCHITECTURE" == "aarch64" ]; then
        echo "Generate makefile for target $TARGET_ARCHITECTURE"
        cmake -S ${ROOT_PROJECT_PATH}/system/rb_mt -B $OUT_BUILD_DIR -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_INSTALL_PREFIX=$OUT_DIR -DCMAKE_C_COMPILER="${QNX_HOST}/usr/bin/ntoaarch64-gcc" -DCMAKE_CXX_COMPILER="${QNX_HOST}/usr/bin/ntoaarch64-g++" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON --debug-output
    else
        echo "Target architecture \'$TARGET_ARCHITECTURE\' is not supported."
        exit 1
    fi

    cd $OUT_BUILD_DIR
    if [ $? -ne 0 ]; then
        echo "Directory:$OUT_BUILD_DIR is not exist."
        exit 1
    fi
    make --debug=a
    if [ $? -ne 0 ]; then
        echo "Build rb_mt failed."
        exit 1
    fi
    #make install
    #if [ $? -ne 0 ]; then
    #    echo "Install rb_mt binary files failed."
    #    exit 1
    #fi

    cd -

    install_package

}

function clean()
{
	echo "Clean the build ..."
    rm -rf $OUT_DIR
}

SRC_DIR=`pwd`

echo "SRC_DIR=$SRC_DIR"

cd $(dirname $0)

set_out_path

echo "$HR_TOP_DIR/out/tmp_environment_variables.sh"

if [ -e $HR_TOP_DIR/out/tmp_environment_variables.sh ]; then
	echo "source tmp environment variables ..."
	source $HR_TOP_DIR/out/tmp_environment_variables.sh
fi

OUT_BUILD_DIR=$OUT_DIR/build

cmd=$1
if [ "$cmd" = "clean" ]; then
	echo "start to clean"
	clean
elif [ "$cmd" = "all" ]; then
	echo "start to build"
	all
fi


