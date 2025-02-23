#!/bin/bash

echo "Build camera package..."

. core-utils.sh

TARGET_COMP_DIR="../../system/camera"
SRC_PATH=${HR_TOP_DIR}/${TARGET_COMP_DIR}
MODULE_OUT_DIR=${OUTPUT_BUILD_DIR}/camera

function pre_build()
{
    mkdir -p ${MODULE_OUT_DIR}
    cp -rp ${SRC_PATH}/* ${MODULE_OUT_DIR}/
    cd $MODULE_OUT_DIR
    sed -i "1 i prefix=${DEPLOY_ROOTFS_DEV_DIR}/usr" ./pkgconfig/wayland-protocols.pc
    sed -i "1 i prefix=${SRC_HOBOT_TOOLS_DIR}/misc_tools" ./pkgconfig/wayland-scanner.pc
    export PKG_CONFIG_PATH=${MODULE_OUT_DIR}/pkgconfig/:$PKG_CONFIG_PATH
    cd ${HR_TOP_DIR}/boschadpter/packages/camera
}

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
    TARGET_ARCHITECTURE=$RB_TARGET_ARCHITECTURE

    export BUILD_OPTIONS="-experimental"

    set -e -o pipefail

    vrteb.sh install -o $OUT_DIR  -s $(pwd) $BUILD_OPTIONS -a linux_ubuntu_$RB_TARGET_ARCHITECTURE --cb -DUSE_WOLFSSL_LIC_AVAILABLE=OFF
}

function post_build() {

    echo "Install binary and configuration files ..."
    SRC_DIR=`pwd`
    cp -r $SRC_DIR/DEBIAN $OUT_DIR

    export MODULE_NAME=camera
    MODULE_RUNTIME_DIR=${OUT_DIR}/${MODULE_NAME}_runtime
    MODULE_DEV_DIR=${OUT_DIR}/${MODULE_NAME}_dev

    if [ "${HB_PKG_VRTE_RUNTIME_DEB}" == "y" ]; then
        mkdir -p ${MODULE_RUNTIME_DIR}/opt/app/camera/bin
        mkdir -p ${MODULE_RUNTIME_DIR}/opt/app/camera/etc

        cp -rf ${OUT_DIR}/_bin_linux_ubuntu_$TARGET_ARCHITECTURE/opt/app/camera/bin/* ${MODULE_RUNTIME_DIR}/opt/app/camera/bin
        cp -rf ${MODULE_OUT_DIR}/cfg ${MODULE_RUNTIME_DIR}/opt/app/camera/bin
        cp -rf ${MODULE_OUT_DIR}/fonts ${MODULE_RUNTIME_DIR}/opt/app/camera/bin
        cp -rf ${MODULE_OUT_DIR}/shader ${MODULE_RUNTIME_DIR}/opt/app/camera/bin
        cp -rf ${MODULE_OUT_DIR}/camera_test.sh ${MODULE_RUNTIME_DIR}/opt/app/camera/bin
        # cp -rf ${OUT_DIR}/_bin_linux_ubuntu_$TARGET_ARCHITECTURE/opt/app/camera/etc/*.config ${MODULE_RUNTIME_DIR}/opt/app/camera/etc/
        mk_deb_package.py --name ${MODULE_NAME} \
                --pkg_type runtime \
                --control ${OUT_DIR}/DEBIAN/control \
                --ori_dir ${MODULE_RUNTIME_DIR} \
                --out_dir ${PRODUCT_DEB_DIR}
    fi

    if [ "${HB_PKG_VRTE_DEV_DEB}" == "y" ]; then
        mkdir -p ${MODULE_DEV_DIR}/opt/app/camera/bin
        mkdir -p ${MODULE_DEV_DIR}/opt/app/camera/etc

        cp -rf ${OUT_DIR}/_bin_linux_ubuntu_$TARGET_ARCHITECTURE/opt/app/camera/bin/* ${MODULE_DEV_DIR}/opt/app/camera/bin
        cp -rf ${MODULE_OUT_DIR}/cfg ${MODULE_RUNTIME_DIR}/opt/app/camera/bin
        cp -rf ${MODULE_OUT_DIR}/fonts ${MODULE_RUNTIME_DIR}/opt/app/camera/bin
        cp -rf ${MODULE_OUT_DIR}/shader ${MODULE_RUNTIME_DIR}/opt/app/camera/bin
        cp -rf ${MODULE_OUT_DIR}/camera_test.sh ${MODULE_RUNTIME_DIR}/opt/app/camera/bin
        # cp -rf ${OUT_DIR}/_bin_linux_ubuntu_$TARGET_ARCHITECTURE/opt/app/camera/etc/*.config ${MODULE_DEV_DIR}/opt/app/camera/etc/
        mk_deb_package.py --name ${MODULE_NAME} \
                --pkg_type dev \
                --control ${OUT_DIR}/DEBIAN/control \
                --ori_dir ${MODULE_DEV_DIR} \
                --out_dir ${PRODUCT_DEB_DIR}
    fi

    rm -rf ${MODULE_OUT_DIR}
}

setup_env

cmd=$1
if [ "$cmd" = "clean" ]; then
    echo "Start to clean"
    clean
elif [ "$cmd" = "all" ]; then
    echo "Start to build"
    pre_build
    build_all
    post_build
else
    echo "Nothing happended"
fi