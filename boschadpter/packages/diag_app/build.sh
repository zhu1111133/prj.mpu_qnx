#!/bin/bash

echo "Build diag_app package..."

. core-utils.sh

TARGET_COMP_DIR="../../system/diag_app/${CUSTOMER_VARIANT}_app/"

diag_run_or_sudo()
{
    if "$@"; then
        return 0
    fi

    if [ "$(id -u)" -ne 0 ]; then
        sudo "$@"
        return $?
    fi

    return 1
}

diag_ensure_dir()
{
    diag_run_or_sudo mkdir -p "$1"
}

diag_copy_any()
{
    local src="$1"
    local dst="$2"
    echo "Copying $src to $dst"
    # -a preserves mode, ownership, timestamps, links, and directories recursively.
    diag_run_or_sudo cp -a "$src" "$dst"
}

function setup_env() {
    echo "$HR_TOP_DIR/out/tmp_environment_variables.sh"

    if [ -e "$HR_TOP_DIR/out/tmp_environment_variables.sh" ]; then 
        echo "source tmp environment variables ..."
        source "$HR_TOP_DIR/out/tmp_environment_variables.sh" 
    fi

    current_path=`pwd`
    relative_path=${current_path#${ROOT_PATH}/}
    export OUT_DIR="${OUTPUT_BUILD_DIR}/${relative_path}"
    echo "${OUT_DIR} out of source build"
    mkdir -p ${OUT_DIR}
}

function clean() {
    echo "Clean the build directory..."
    rm -rf "${OUT_DIR}" 
    if [ -d "./_log" ]; then
        rm -rf "./_log"
    fi
}

function install_package()
{
    diag_ensure_dir "${TARGET_DEPLOY_DIR}/opt/app/diag_app"
    diag_copy_any "$OUT_DIR/_bin_$VRTEB_ARCH/opt/." "${RB_INSTALL_PATH}/opt/"
#    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/diag_app
#    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/* ${RB_INSTALL_PATH}/opt/
}

function build_all() {
    # options
    echo "Start building all ..."
    #TARGET_ARCHITECTURE=$RB_TARGET_ARCHITECTURE

    export BUILD_OPTIONS="-experimental"
    
    set -e -o pipefail
    
    vrteb.sh install -o "$OUT_DIR"  -s "$(pwd)" $BUILD_OPTIONS -a "$VRTEB_ARCH" --c -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache

    if [ $? -eq 0 ]; then
       install_package
    fi
}

function post_build() {

    echo "Install binary and configuration files ..."
    SRC_DIR=`pwd`
    cp -r "$SRC_DIR/DEBIAN" "$OUT_DIR" 

    export MODULE_NAME=diag-app
    MODULE_RUNTIME_DIR="${OUT_DIR}/${MODULE_NAME}_runtime"
    MODULE_DEV_DIR="${OUT_DIR}/${MODULE_NAME}_dev"

    if [ "${HB_PKG_VRTE_RUNTIME_DEB}" == "y" ]; then
        mkdir -p "${MODULE_RUNTIME_DIR}/opt/app/diag_app/bin"
        mkdir -p "${MODULE_RUNTIME_DIR}/opt/app/diag_app/etc"

        # Copy binaries
        cp -rf "${OUT_DIR}/_bin_$VRTEB_ARCH/opt/app/diag_app/bin/"* "${MODULE_RUNTIME_DIR}/opt/app/diag_app/bin"

        mk_deb_package.py --name "${MODULE_NAME}" \
                --pkg_type runtime \
                --control "${OUT_DIR}/DEBIAN/control" \
                --ori_dir "${MODULE_RUNTIME_DIR}" \
                --out_dir "${PRODUCT_DEB_DIR}"
    fi

    if [ "${HB_PKG_VRTE_DEV_DEB}" == "y" ]; then
        mkdir -p "${MODULE_DEV_DIR}/opt/app/diag_app/bin"
        mkdir -p "${MODULE_DEV_DIR}/opt/app/diag_app/etc"

        # Copy binaries
        cp -rf "${OUT_DIR}/_bin_$VRTEB_ARCH/opt/app/diag_app/bin/"* "${MODULE_DEV_DIR}/opt/app/diag_app/bin"
        
        mk_deb_package.py --name "${MODULE_NAME}" \
                --pkg_type dev \
                --control "${OUT_DIR}/DEBIAN/control" \
                --ori_dir "${MODULE_DEV_DIR}" \
                --out_dir "${PRODUCT_DEB_DIR}"
    fi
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
