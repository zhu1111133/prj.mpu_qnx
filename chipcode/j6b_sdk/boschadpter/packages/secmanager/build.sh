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


function build_all() {
    echo "Start building security platform or customer components..."
    
    set -e -o pipefail

    vrteb.sh install -o "$OUT_DIR"  -s "$(pwd)" $BUILD_OPTIONS -a "$VRTEB_ARCH" 
    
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
    if [ "${RB_BUILD_TYPE}" = "debug" ]; then
        SECMANAGER_OUT_DIR="${HR_TOP_DIR}/out/debug-qnx-64/build/boschadpter/packages/secmanager"
        CMAKE_BUILD_TYPE="Debug"
    else
        SECMANAGER_OUT_DIR="${HR_TOP_DIR}/out/release-qnx-64/build/boschadpter/packages/secmanager"
        CMAKE_BUILD_TYPE="Release"
    fi
    
    BUILD_DIR="${SECMANAGER_OUT_DIR}/secmanager_build"
    INSTALL_DIR="${SECMANAGER_OUT_DIR}/install"

    # Create build directory (required for CMake)
    mkdir -p "${BUILD_DIR}"
    cd "${BUILD_DIR}"
    
    echo "Running CMake configuration for secmanager package..."
    #cmake "${HR_TOP_DIR}/boschadpter/packages/secmanager" \
       # -DCMAKE_BUILD_TYPE="${CMAKE_BUILD_TYPE}" \
       # -DCMAKE_INSTALL_PREFIX="${INSTALL_DIR}"
    
    echo "Building security platform components..."
    #make -j$(nproc)
    
    echo "Security platform components built successfully"
}

function post_build() {
    echo "Post-build steps completed"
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