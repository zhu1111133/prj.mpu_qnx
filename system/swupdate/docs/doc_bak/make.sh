#!/bin/bash -e

BUILD_DIR="build"

# Prepare build folder
if [[ ! -f ${BUILD_DIR}/Makefile ]]; then
    mkdir -p ${BUILD_DIR}
    pushd ${BUILD_DIR}
    cmake ..
    popd
fi

# Generate documentation
pushd ${BUILD_DIR}
make
popd
