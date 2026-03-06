#!/bin/bash

echo "Build secmanager package..."

. core-utils.sh

TARGET_COMP_DIR="../../system/security"

function setup_env() {
    echo "$HR_TOP_DIR/out/tmp_environment_variables.sh"

    if [ -e "$HR_TOP_DIR/out/tmp_environment_variables.sh" ]; then 
        echo "source tmp environment variables ..."
        source "$HR_TOP_DIR/out/tmp_environment_variables.sh" 
    fi

    set_out_path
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
   mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/secmanager
   cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/* ${RB_INSTALL_PATH}/opt/
}

function build_all() {
    echo "Start building security platform or customer components..."
    
    set -e -o pipefail

    vrteb.sh install -o "$OUT_DIR"  -s "$(pwd)" $BUILD_OPTIONS -a "$VRTEB_ARCH" 
    
   if [ $? -eq 0 ]; then
       install_package
    fi

    # Check if required environment variables are set
    if [ -z "${HR_TOP_DIR}" ]; then
        echo "Error: HR_TOP_DIR environment variable is not set"
        exit 1
    fi
    
    if [ -z "${OUT_DIR}" ]; then
        echo "Error: OUT_DIR environment variable is not set"
        exit 1
    fi
    
    # Build security platform using CMake
   # if [ "${RB_BUILD_TYPE}" = "debug" ]; then
    #    SECMANAGER_OUT_DIR="${HR_TOP_DIR}/out/debug-qnx-64/build/boschadpter/packages/secmanager"
     #   CMAKE_BUILD_TYPE="Debug"
    #else
     #   SECMANAGER_OUT_DIR="${HR_TOP_DIR}/out/release-qnx-64/build/boschadpter/packages/secmanager"
    #    CMAKE_BUILD_TYPE="Release"
    #fi
    
   # BUILD_DIR="${SECMANAGER_OUT_DIR}/secmanager_build"
    #INSTALL_DIR="${SECMANAGER_OUT_DIR}/install"

    # Create build directory (required for CMake)
    #mkdir -p "${BUILD_DIR}"
    #cd "${BUILD_DIR}"
    
    echo "Running CMake configuration for secmanager package..."
    #cmake "${HR_TOP_DIR}/boschadpter/packages/secmanager" \
       # -DCMAKE_BUILD_TYPE="${CMAKE_BUILD_TYPE}" \
       # -DCMAKE_INSTALL_PREFIX="${INSTALL_DIR}"
    
    echo "Building security platform components..."
    #make -j$(nproc)
    
    echo "Security platform components built successfully"
}

function post_build() {
    echo "Install binary and configuration files ..."
    SRC_DIR=`pwd`
    cp -r "$SRC_DIR/DEBIAN" "$OUT_DIR" 

    export MODULE_NAME=secmanager
    MODULE_RUNTIME_DIR="${OUT_DIR}/${MODULE_NAME}_runtime"
    MODULE_DEV_DIR="${OUT_DIR}/${MODULE_NAME}_dev"

    if [ "${HB_PKG_VRTE_RUNTIME_DEB}" == "y" ]; then
        mkdir -p "${MODULE_RUNTIME_DIR}/opt/app/secmanager/fchsec_app/bin"

    # Copy binaries (only if bin directory exists - when BUILD_FCH_TEST=y)
    if [ -d "${OUT_DIR}/_bin_$VRTEB_ARCH/bin" ] && [ "$(ls -A ${OUT_DIR}/_bin_$VRTEB_ARCH/bin 2>/dev/null)" ]; then
        cp -rf "${OUT_DIR}/_bin_$VRTEB_ARCH/bin/"* "${MODULE_RUNTIME_DIR}/opt/app/secmanager/fchsec_app/bin"
    else
        echo "Skipping bin copy - no test executable built (BUILD_FCH_TEST=OFF)"
    fi
    
        mkdir -p "${MODULE_RUNTIME_DIR}/opt/app/secmanager/keyinjection/bin"

    # Copy binaries
    echo "Failing after this"
    cp -rf "${OUT_DIR}/_bin_$VRTEB_ARCH/bin/"* "${MODULE_RUNTIME_DIR}/opt/app/secmanager/keyinjection/bin"


    mk_deb_package.py --name "${MODULE_NAME}" \
                --pkg_type runtime \
                --control "${OUT_DIR}/DEBIAN/control" \
                --ori_dir "${MODULE_RUNTIME_DIR}" \
                --out_dir "${PRODUCT_DEB_DIR}"
    fi

    if [ "${HB_PKG_VRTE_DEV_DEB}" == "y" ]; then
        mkdir -p "${MODULE_RUNTIME_DIR}/opt/app/secmanager/fchsec_app/bin"

    # Copy binaries (only if bin directory exists - when BUILD_FCH_TEST=y)
    if [ -d "${OUT_DIR}/_bin_$VRTEB_ARCH/bin" ] && [ "$(ls -A ${OUT_DIR}/_bin_$VRTEB_ARCH/bin 2>/dev/null)" ]; then
        cp -rf "${OUT_DIR}/_bin_$VRTEB_ARCH/bin/"*  "${MODULE_RUNTIME_DIR}/opt/app/secmanager/fchsec_app/bin"
    else
        echo "Skipping bin copy for dev package - no test executable built (BUILD_FCH_TEST=OFF)"
    fi
    
        mkdir -p "${MODULE_RUNTIME_DIR}/opt/app/secmanager/keyinjection/bin"

    # Copy binaries
    cp -rf "${OUT_DIR}/_bin_$VRTEB_ARCH/bin/"*  "${MODULE_RUNTIME_DIR}/opt/app/secmanager/keyinjection/bin"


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
    echo "Nothing happened"
fi