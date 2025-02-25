#!/bin/bash

ROOT_DIR=$(pwd)
echo ROOT_DIR=${ROOT_DIR}
VERSION="0.0.2"
AUTHOR="Xu Qi"

# Initialize variables
BUILD_TYPE="app"  # Default build type is app
CLEAN_BUILD=false
DEBUG_FLAG="OFF"  # Default is no debug
PLATFORM="x86_64"  # Default platform
VRTE_BUILD="OFF"  # Default is no Autosar

BUILD_TEMP_PATH=${ROOT_DIR}/build/${BUILD_TYPE}/${PLATFORM}
CMAKE_PATH=${ROOT_DIR}
INSTALL_PATH=${ROOT_DIR}/build/out/
APPEND_CXX_OPTIONS=" -DCMAKE_INSTALL_PREFIX=${INSTALL_PATH}"

# Function to display help message
show_help() {
    echo "Usage: build.sh [OPTIONS] ${VERSION}"
    echo ""
    echo "Options:"
    echo "  -h                Show this help message and exit"
    echo "  -t TYPE           Specify the build type (app, test, gtest, doc, format, miniz)"
    echo "                    Default is 'app' if not specified."
    echo "  -c                Clean the build directory"
    echo "  -d                Enable debug mode"
    echo "  -p PLATFORM       Specify the build platform (x86_64, aarch64)"
    echo "                    Default is 'x86_64' if not specified."
    echo "  -v                Enable VRTE build"
    echo ""
}


update_config() {
    if [[ ${BUILD_TYPE} == "app" ]]; then
        APPEND_CXX_OPTIONS+=" -DENABLE_BUILD_APP=ON"
        APPEND_CXX_OPTIONS+=" -DENABLE_BUILD_TEST=OFF"
        BUILD_TEMP_PATH=${ROOT_DIR}/build/${BUILD_TYPE}/${PLATFORM}
    elif [[ ${BUILD_TYPE} == "miniz" ]]; then
        APPEND_CXX_OPTIONS+=" -DENABLE_BUILD_APP=OFF"
        APPEND_CXX_OPTIONS+=" -DENABLE_BUILD_UTIL=OFF"
        APPEND_CXX_OPTIONS+=" -DENABLE_3RDPARTY_ZIP=ON"
        BUILD_TEMP_PATH=${ROOT_DIR}/build/${BUILD_TYPE}/${PLATFORM}
    elif [[ ${BUILD_TYPE} == "test" ]]; then
        APPEND_CXX_OPTIONS+=" -DENABLE_BUILD_APP=OFF"
        APPEND_CXX_OPTIONS+=" -DENABLE_BUILD_TEST=ON"
    elif [[ ${BUILD_TYPE} == "gtest" ]]; then
        APPEND_CXX_OPTIONS+=" -DENABLE_GTEST=ON"
    elif [[ ${BUILD_TYPE} == "doc" ]]; then
        APPEND_CXX_OPTIONS+=" "
        CMAKE_PATH=${ROOT_DIR}/docs/
        BUILD_TEMP_PATH=${ROOT_DIR}/build/${BUILD_TYPE}/
        VRTE_BUILD="OFF" 
    elif [[ ${BUILD_TYPE} == "format" ]]; then
        APPEND_CXX_OPTIONS+=" "
    fi

    if [[ ${VRTE_BUILD} == "ON" ]]; then
        APPEND_CXX_OPTIONS+=" -DENABLE_AUTOSAR=ON"
    else
        APPEND_CXX_OPTIONS+=" -DENABLE_AUTOSAR=OFF"
    fi

    if [[ ${DEBUG_FLAG} == "ON" ]]; then
        APPEND_CXX_OPTIONS+=" -DENABLE_DEBUG=ON"
    else
        APPEND_CXX_OPTIONS+=" -DENABLE_DEBUG=OFF"
    fi


    APPEND_CXX_OPTIONS+=" -DTARGET_PLATFORMS_OS=${PLATFORM}"
    APPEND_CXX_OPTIONS+=" -DENABLE_BUILD_IN_PROJ=ON"

}

build_cmd() {
    rm -rf ${INSTALL_PATH}
    if [[ ${VRTE_BUILD} == "ON" ]]; then
        source  ${ROOT_DIR}/tools/env_setup.sh ${PLATFORM}
        BUILD_TEMP_PATH=${ROOT_DIR}/build/${BUILD_TYPE}/${PLATFORM}
        vrteb.sh install -o ${BUILD_TEMP_PATH} -s ${ROOT_DIR} -a linux_ubuntu_${PLATFORM} --c ${APPEND_CXX_OPTIONS}
    else
        if [[ ${PLATFORM} == "aarch64" ]]; then
        APPEND_CXX_OPTIONS+=" -DCMAKE_TOOLCHAIN_FILE=./cmake/aarch64-toolchain.cmake"
        fi
        BUILD_TEMP_PATH=${ROOT_DIR}/build/${BUILD_TYPE}/${PLATFORM}
        cmake -S ${CMAKE_PATH} -B ${BUILD_TEMP_PATH} ${APPEND_CXX_OPTIONS} 
        pushd ${BUILD_TEMP_PATH}
        make -j32
        make install
        popd
    fi 
}

# Functions for each build type
build() {
    update_config
    echo "Building ${BUILD_TYPE} ${PLATFORM}..."
    build_cmd
}


build_doc() {
    echo "Building documentation..."

    update_config
    rm -rf ${INSTALL_PATH}
    BUILD_TEMP_PATH=${ROOT_DIR}/build/${BUILD_TYPE}/
    cmake -S ${CMAKE_PATH} -B ${BUILD_TEMP_PATH} ${APPEND_CXX_OPTIONS}
    pushd ${BUILD_TEMP_PATH}
    make -j32
    popd

    # random_port=$((50000 + RANDOM % 15536))

    # pushd ${BUILD_TEMP_PATH}/html
    #     (lsof -ti:$random_port | xargs -r kill -9; nohup python -m http.server $random_port &) &>/dev/null &
    #     xdg-open "http://$(hostname -A | awk '{print $1}'):$random_port"
    # popd

}

format_code() {
    echo "Formating Code..."
    bash ${ROOT_DIR}/tools/format-code.sh ${ROOT_DIR}/src/
}


# Parse command line arguments
while getopts ":ht:cdp:v" opt; do
    case ${opt} in
        h )
            show_help
            exit 0
            ;;
        t )
            BUILD_TYPE=$OPTARG
            ;;
        c )
            CLEAN_BUILD=true
            ;;
        d )
            DEBUG_FLAG="ON"
            ;;
        p )
            PLATFORM=$OPTARG
            ;;
        v  )
            VRTE_BUILD="ON"
            ;;
        \? )
            echo "Invalid option: -$OPTARG" 1>&2
            show_help
            exit 1
            ;;
        : )
            echo "Invalid option: -$OPTARG requires an argument" 1>&2
            show_help
            exit 1
            ;;
    esac
done

# Define build directory
BUILD_DIR="build"

# If clean build is requested, perform clean up
if [ "$CLEAN_BUILD" = true ]; then
    echo "Cleaning build directory..."
    rm -rf $BUILD_DIR
    exit 0
fi



# Call the appropriate function based on the build type
case $BUILD_TYPE in
    app )
        build
        ;;
    miniz )
        build
        ;;
    test )
        build
        ;;
    gtest )
        build_gtest
        ;;
    doc )
        build_doc
        ;;
    format )
        format_code
        ;;
    * )
        echo "Error: Invalid build type '$BUILD_TYPE'" 1>&2
        show_help
        exit 1
        ;;
esac
