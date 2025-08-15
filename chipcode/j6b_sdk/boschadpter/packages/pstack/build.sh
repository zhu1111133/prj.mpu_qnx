#!/bin/bash

echo "Build pstack package..."

. core-utils.sh

function install_package()
{
    echo "OUT_DIR=$OUT_DIR"
    cp -r $SRC_DIR/DEBIAN $OUT_DIR

    export MODULE_NAME=pstack
    MODULE_RUNTIME_DIR=${OUT_DIR}/${MODULE_NAME}-runtime
    MODULE_DEV_DIR=${OUT_DIR}/${MODULE_NAME}-dev

    if [ "${HB_PKG_VRTE_RUNTIME_DEB}" == "y" ]; then
        mkdir -p ${MODULE_RUNTIME_DIR}/opt/debug/lib
        mkdir -p ${MODULE_RUNTIME_DIR}/opt/debug/bin
        cp -P $OUT_BIN_DIR/lib/* ${MODULE_RUNTIME_DIR}/opt/debug/lib
        cp -P $OUT_BIN_DIR/bin/* ${MODULE_RUNTIME_DIR}/opt/debug/bin
        mk_deb_package.py --name ${MODULE_NAME} \
                --pkg_type runtime \
                --control ${OUT_DIR}/DEBIAN/control \
                --ori_dir ${MODULE_RUNTIME_DIR} \
                --out_dir ${PRODUCT_DEB_DIR}
    fi

    if [ "${HB_PKG_VRTE_DEV_DEB}" == "y" ]; then
        mkdir -p ${MODULE_DEV_DIR}/opt/debug/lib
        mkdir -p ${MODULE_DEV_DIR}/opt/debug/bin
        cp -P $OUT_BIN_DIR/lib/* ${MODULE_DEV_DIR}/opt/debug/lib
        cp -P $OUT_BIN_DIR/bin/* ${MODULE_DEV_DIR}/opt/debug/bin
        mk_deb_package.py --name ${MODULE_NAME} \
                --pkg_type dev \
                --control ${OUT_DIR}/DEBIAN/control \
                --ori_dir ${MODULE_DEV_DIR} \
                --out_dir ${PRODUCT_DEB_DIR}
    fi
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
        echo cmake -S ${ROOT_PROJECT_PATH}/debug/pstack -B $OUT_BUILD_DIR -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_INSTALL_PREFIX=$OUT_BIN_DIR -DCMAKE_EXPORT_COMPILE_COMMANDS=ON --debug-output
        cmake -S ${ROOT_PROJECT_PATH}/debug/pstack -B $OUT_BUILD_DIR -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_INSTALL_PREFIX=$OUT_BIN_DIR -DCMAKE_EXPORT_COMPILE_COMMANDS=ON --verbose
    elif [ "$TARGET_ARCHITECTURE" == "aarch64" ]; then
        echo "Generate makefile for target $TARGET_ARCHITECTURE"
        echo cmake -S ${ROOT_PROJECT_PATH}/debug/pstack -B $OUT_BUILD_DIR -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_INSTALL_PREFIX=$OUT_BIN_DIR -DCMAKE_C_COMPILER="${CROSS_COMPILE}gcc" -DCMAKE_CXX_COMPILER="${CROSS_COMPILE}g++"
        cmake -S ${ROOT_PROJECT_PATH}/debug/pstack -B $OUT_BUILD_DIR -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_INSTALL_PREFIX=$OUT_BIN_DIR -DCMAKE_C_COMPILER="${CROSS_COMPILE}gcc" -DCMAKE_CXX_COMPILER="${CROSS_COMPILE}g++" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON --debug-output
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
        echo "Build pstack failed."
        exit 1
    fi
    make --debug=a install
    if [ $? -ne 0 ]; then
        echo "Install pstack binary files failed."
        exit 1
    fi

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
OUT_BIN_DIR=$OUT_DIR/bin

cmd=$1
if [ "$cmd" = "clean" ]; then
	echo "start to clean"
	clean
elif [ "$cmd" = "all" ]; then
	echo "start to build"
	all
fi


