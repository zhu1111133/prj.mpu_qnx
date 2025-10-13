#!/bin/bash

# Function to display help
show_help() {
    echo "Usage: $0 [CUSTOMER_NAME] [BUILD_TYPE]"
    echo ""
    echo "Copy RPU binary files from root repository to SDK folder"
    echo ""
    echo "Parameters:"
    echo "  CUSTOMER_NAME    Customer name (default: ppj_fvg4)"
    echo "                   Available options: ppj_fvg4, cpj_nissan"
    echo "  BUILD_TYPE       Build type (default: debug)"
    echo "                   Available options: debug, release"
    echo ""
    echo "Examples:"
    echo "  $0                           # Use defaults (ppj_fvg4, debug)"
    echo "  $0 cpj_nissan               # Use cpj_nissan customer, debug build"
    echo "  $0 cpj_nissan release       # Use cpj_nissan customer, release build"
    echo "  $0 --help                   # Show this help message"
    echo ""
}

# Check for help parameter
if [[ "$1" == "--help" || "$1" == "-h" ]]; then
    show_help
    exit 0
fi

# Parameters with default values
RB_CUSTOMER_NAME=${1:-ppj_fvg4}
BUILD_TYPE=${2:-debug}

export ROOT_PATH=$(realpath "$(pwd)/../..")
export RB_CUSTOMER_NAME
export PF_SDK_ROOT=${ROOT_PATH}/chipcode/j6b_sdk
export BUILD_TYPE
source ${ROOT_PATH}/build/core/copy_rpu_bin.sh
copy_rpu_bin