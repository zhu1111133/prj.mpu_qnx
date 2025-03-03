#!/bin/bash
#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
echo "Run $0 (date: `date`, user: `whoami`, node: `hostname`)"

# Copy build artifacts from stm_generic to stm_project.
#
# The purpose of this script is to copy build artifacts to a local stm_project directly without pushing it first and
# letting stm_project receive the binaries via artifactory.
#
# Usage ./scripts/copy_to_project <my-stm_project-dir>

BASE_PATH="$( cd "$( dirname "${BASH_SOURCE[0]}" )/.." >/dev/null 2>&1 && pwd )"
PROJECT_PATH="$( cd "$( dirname "${BASH_SOURCE[0]}" )/../../stm_project" >/dev/null 2>&1 && pwd )"
if [ "$#" -gt 0 ]; then
    PROJECT_PATH="$1"
fi
echo "Destination: $PROJECT_PATH"

if ! [ -d "${PROJECT_PATH}/_dep_QNX_x86_64" -o -d "${PROJECT_PATH}/_dep_QNX_aarch64" ]; then
    echo "Error: \"${PROJECT_PATH}\" is not an stm_project directory or ./do_checkout_dependencies.sh was not yet run in it."
    exit 1
fi

if ! [ -d "${BASE_PATH}/_bin_qnx_x86_64" -o -d "${BASE_PATH}/_bin_qnx_aarch64" ]; then
    echo "No build artifacts found! Please run ./do_build_qnx.sh first."
    exit 1
fi

# Arguments:
#  1 ... Source
#  2 ... Destination (will be removed first unless #3 is provided)
#  3 ... Alternative remove path.
copy() {
    # Remove existing files.
    if [ "2" -lt "$#" ]; then
        # An explicit remove directory has been provided.
        echo "rm -rf ${PROJECT_PATH}/_dep_QNX_x86_64/$3"
        rm -rf ${PROJECT_PATH}/_dep_QNX_x86_64/$3
        echo "rm -rf ${PROJECT_PATH}/_dep_QNX_aarch64/$3"
        rm -rf ${PROJECT_PATH}/_dep_QNX_aarch64/$3
    else
        if [ -d "${PROJECT_PATH}/_dep_QNX_x86_64/$2" ]; then
            echo "rm -rf ${PROJECT_PATH}/_dep_QNX_x86_64/$2"
            rm -rf "${PROJECT_PATH}/_dep_QNX_x86_64/$2"
        fi
        if [ -d "${PROJECT_PATH}/_dep_QNX_aarch64/$2" ]; then
            echo "rm -rf ${PROJECT_PATH}/_dep_QNX_aarch64/$2"
            rm -rf "${PROJECT_PATH}/_dep_QNX_aarch64/$2"
        fi
    fi

    if [ -d "${BASE_PATH}/_bin_qnx_x86_64" ]; then
        mkdir -p "${PROJECT_PATH}/_dep_QNX_x86_64/$2"
        rsync -ca --info=NAME "${BASE_PATH}"/_bin_qnx_x86_64/$1 "${PROJECT_PATH}/_dep_QNX_x86_64/$2"
    fi

    if [ -d "${BASE_PATH}/_bin_qnx_aarch64" ]; then
        mkdir -p "${PROJECT_PATH}/_dep_QNX_aarch64/$2"
        rsync -ca --info=NAME "${BASE_PATH}"/_bin_qnx_aarch64/$1 "${PROJECT_PATH}/_dep_QNX_aarch64/$2"
    fi
}

# Remove old header files.
if [ -d "${PROJECT_PATH}/_dep_QNX_x86_64/include/stm-generic/include" ]; then
    rm -rf "${PROJECT_PATH}/_dep_QNX_x86_64/include/stm-generic/include"
fi
if [ -d "${PROJECT_PATH}/_dep_QNX_aarch64/include/stm-generic/include" ]; then
    rm -rf "${PROJECT_PATH}/_dep_QNX_aarch64/include/stm-generic/include"
fi
if [ -d "${PROJECT_PATH}/_dep_QNX_x86_64/include/stm-generic/mocks" ]; then
    rm -rf "${PROJECT_PATH}/_dep_QNX_x86_64/include/stm-generic/mocks"
fi
if [ -d "${PROJECT_PATH}/_dep_QNX_aarch64/include/stm-generic/mocks" ]; then
    rm -rf "${PROJECT_PATH}/_dep_QNX_aarch64/include/stm-generic/mocks"
fi

echo "Copy library files..."
copy stm-generic/lib/* stm-generic/lib

echo "Copy header files..."
copy include/stm-generic/include/* include/stm-generic/include
copy include/stm-generic/mocks/* include/stm-generic/mocks

echo "Copy package files..."
copy lib/cmake/stm-generic/* lib/cmake/stm-generic
