#!/bin/bash -e

set -eo pipefail

VERSION="0.0.4"  # Version of the script
AUTHOR="Xu Qi"   # Author of the script

# Global Variables
BUILD_TYPE="app"           # Default build type (app, test, gtest, doc, format, poco,utils)
CLEAN_BUILD=false          # Flag to indicate whether to clean the build directory
DEBUG_FLAG="OFF"           # Debug mode flag (OFF by default)
ARCH_NAME="x86_64"         # Default architecture (x86_64)
OS_NAME="linux"            # Default operating system (linux)
PLATFORM="${OS_NAME}_${ARCH_NAME}"    # Platform is a combination of architecture and OS
VRTE_BUILD="OFF"           # Flag to enable VRTE build (OFF by default)
PROJECT=""

ROOT_DIR=$(pwd)                           # The root directory of the project (current working directory)
BUILD_TEMP_PATH="${ROOT_DIR}/build/${BUILD_TYPE}/${OS_NAME}_${ARCH_NAME}"  # Temporary build path
CMAKE_PATH="${ROOT_DIR}"                  # Path to CMake project



# Display help message
show_help() {
    cat <<EOF
Usage: build.sh [OPTIONS]

Options:
  -h                    Show this help message and exit
  -t TYPE               Specify the build type (app, test, gtest, doc, format, poco)
                        Default is 'app' if not specified.
  -c                    Clean the build directory before starting the build
  -d                    Enable debug mode
  -a ARCHITECTURE       Specify the build architecture (x86_64, aarch64)
                        Default is 'x86_64' if not specified.
  -o OS                 Specify the operating system (linux, qnx)
                        Default is 'linux' if not specified.
  -v                    Enable VRTE build
  -p PROJECT            Specify the project name (jetour, zeeker, chery)
                        Default is empty if not specified.
EOF
}

# Parse command-line arguments
parse_args() {
    while getopts ":ht:cdva:o:p:" opt; do
        case ${opt} in
            h) show_help; exit 0 ;;         # Show help and exit
            t) BUILD_TYPE=$OPTARG ;;        # Set build type
            c) CLEAN_BUILD=true ;;          # Set clean build flag
            d) DEBUG_FLAG="ON" ;;           # Enable debug mode
            v) VRTE_BUILD="ON" ;;           # Enable VRTE build
            a) ARCH_NAME=$OPTARG ;;         # Set architecture (x86_64, aarch64)
            o) OS_NAME=$OPTARG ;;           # Set operating system (linux, qnx)
            p) PROJECT=$OPTARG ;;           # Set project name
            \?) echo "Invalid option: -$OPTARG" >&2; show_help; exit 1 ;;  # Handle invalid option
            :) echo "Option -$OPTARG requires an argument." >&2; show_help; exit 1 ;;  # Handle missing argument
        esac
    done
    PLATFORM="${OS_NAME}_${ARCH_NAME}"  # Combine OS and architecture to form platform name
    BUILD_TEMP_PATH="${ROOT_DIR}/build/${BUILD_TYPE}/${PLATFORM}"  # Update build path
}

# Update build configuration based on the build type and options
update_config() {
    case ${BUILD_TYPE} in
        app)    APPEND_CXX_OPTIONS+=" -DENABLE_BUILD_APP=ON -DENABLE_BUILD_TEST=OFF" ;;   # App build type
        recovery) APPEND_CXX_OPTIONS+=" -DENABLE_BUILD_APP=OFF -DENABLE_RECOVERY=ON" ;;
        utils)  APPEND_CXX_OPTIONS+=" -DENABLE_BUILD_APP=OFF -DENABLE_BUILD_TEST=OFF  -DENABLE_UTILS=ON" ;;   # App build type
        poco)   APPEND_CXX_OPTIONS+=" -DENABLE_BUILD_APP=OFF -DENABLE_3RDPARTY_POCO=ON -DENABLE_UTILS=OFF" ;;   # poco build type
        test)   APPEND_CXX_OPTIONS+=" -DENABLE_BUILD_TEST=ON -DENABLE_BUILD_APP=OFF" ;;    # examples build type
        gtest)  APPEND_CXX_OPTIONS+=" -DENABLE_GTEST=ON" ;;  # GTest build type
        doc)    APPEND_CXX_OPTIONS+=" "  # No additional options for docs
                CMAKE_PATH="${ROOT_DIR}/docs/"  # Set CMake path to docs
                VRTE_BUILD="OFF"  # Disable VRTE for docs
                ;;
        format) APPEND_CXX_OPTIONS+=" " ;;  # No additional options for format
        *)      echo "Error: Invalid build type '${BUILD_TYPE}'" >&2; show_help; exit 1 ;;  # Handle invalid build type
    esac

    echo ""
    # Set VRTE and Debug flags
    [[ ${VRTE_BUILD} == "ON" ]] && APPEND_CXX_OPTIONS+=" -DENABLE_AUTOSAR=ON" || APPEND_CXX_OPTIONS+=" -DENABLE_AUTOSAR=OFF"
    [[ ${DEBUG_FLAG} == "ON" ]] && APPEND_CXX_OPTIONS+=" -DENABLE_DEBUG=ON" || APPEND_CXX_OPTIONS+=" -DENABLE_DEBUG=OFF"
    APPEND_CXX_OPTIONS+=" -DTARGET_PLATFORMS_OS=${PLATFORM} -DENABLE_BUILD_IN_PROJ=ON"  # Additional configuration options
    INSTALL_PATH="${ROOT_DIR}/build/${OS_NAME}_${ARCH_NAME}"     # Path where built files will be installed
    APPEND_CXX_OPTIONS+=" -DCMAKE_INSTALL_PREFIX=${INSTALL_PATH}"  # Additional CMake options
}

# Execute build command: configure with CMake, compile with make, and install
build_cmd() {
    rm -rf ${INSTALL_PATH}  # Clean previous installation
    if [[ ${VRTE_BUILD} == "ON" ]]; then  # If VRTE build is enabled

        source "${ROOT_DIR}/tools/env_setup.sh" ${ARCH_NAME} ${OS_NAME} ${PROJECT} # Set up the environment for QNX
        mkdir -p "${BUILD_TEMP_PATH}"

        if [[ ${OS_NAME} == "qnx" ]]; then
            vrteb.sh install -o ${BUILD_TEMP_PATH} -s ${ROOT_DIR} -a ${OS_NAME}_${ARCH_NAME} -experimental --c ${APPEND_CXX_OPTIONS} ${CMAKE_VARIABLE}  # Run VRTE build command
        else
            vrteb.sh install -o ${BUILD_TEMP_PATH} -s ${ROOT_DIR} -a linux_ubuntu_aarch64 -experimental --c ${APPEND_CXX_OPTIONS} ${CMAKE_VARIABLE}  # Run VRTE build command
        fi
    else  # For normal build
        # If OS_NAME is qnx, set up environment
        if [[ ${OS_NAME} == "qnx" ]]; then
            source "${ROOT_DIR}/tools/env_setup.sh" ${ARCH_NAME} ${OS_NAME} ${PROJECT} # Set up the environment for QNX
            APPEND_CXX_OPTIONS+=" -DENABLE_QNX=ON"
        fi

        APPEND_CXX_OPTIONS+=" -DCMAKE_TOOLCHAIN_FILE=./cmake/toolchain/${OS_NAME}_${ARCH_NAME}-toolchain.cmake"  # Set toolchain file for aarch64
        cmake -S ${CMAKE_PATH} -B ${BUILD_TEMP_PATH} ${APPEND_CXX_OPTIONS}  # Run CMake to configure the build
        pushd ${BUILD_TEMP_PATH}  # Navigate to the build directory
        make -j$(nproc)  # Build using all available CPU cores
        make install  # Install the built files
        popd  # Return to the previous directory
    fi
}

# Build the specified target
build() {
    update_config  # Update build configuration
    echo "Building ${BUILD_TYPE} for ${PLATFORM}..."  # Output the build status
    build_cmd  # Execute the build command
}

# Build documentation
build_doc() {
    echo "Building documentation..."  # Output the status
    update_config  # Update build configuration
    cmake -S ${CMAKE_PATH} -B ${ROOT_DIR}/build/${BUILD_TYPE} ${APPEND_CXX_OPTIONS}  # Configure documentation build
    pushd ${ROOT_DIR}/build/${BUILD_TYPE}  # Navigate to the build directory
    make -j$(nproc)  # Build the documentation
    popd  # Return to the previous directory
}

# Format the source code
format_code() {
    echo "Formatting code..."  # Output the status
    bash "${ROOT_DIR}/tools/format-code.sh" "${ROOT_DIR}/src/"  # Run the code formatting script
}

# Clean the build directory
clean_build() {
    echo "Cleaning build directory..."  # Output the status
    rm -rf "${ROOT_DIR}/build"  # Delete the build directory
}

# Main script execution
main() {
    export VERBOSE=1
    parse_args "$@"  # Parse command-line arguments
    [[ ${CLEAN_BUILD} == true ]] && clean_build && exit 0  # If cleaning, exit after cleaning

    # Build based on the build type
    case ${BUILD_TYPE} in
        app|recovery|poco|test|gtest|utils)    build ;;  # Build for app, miniz, test, or gtest
        doc)                          build_doc ;;  # Build documentation
        format)                       format_code ;;  # Format code
        *)                            echo "Error: Invalid build type '${BUILD_TYPE}'" >&2; show_help; exit 1 ;;  # Handle invalid build type
    esac
}

main "$@"  # Run the main function
