#!/bin/bash -exu
# This script generates code coverage for CT's
# How to: 
# 1. execute ./do_complete_linux_build.sh to build core-types
# 2. execute e.g. ./tools/CT_coverage.sh Future_Promise_CT Future_Promise_Memory_Consumption_CT

# Attention: Only works with header-only implementations without modifications

ROOT=$(pwd)
CT_DIR=$1
CT_NAME=$2
CT_NAME_COVERAGE_DIR=_ct_coverage
CORE_TYPES_LIBRARY_PATH=$ROOT/_build_Linux_native/_bin/lib
CORE_TYPES_INCLUDE_PATH=$ROOT/include

rm -r $CT_NAME_COVERAGE_DIR || true
mkdir $CT_NAME_COVERAGE_DIR 
pushd $CT_NAME_COVERAGE_DIR 

g++ -fprofile-arcs -ftest-coverage $ROOT/tests/VRTE_CT/$CT_DIR/$CT_NAME.cpp -I$CORE_TYPES_INCLUDE_PATH -L$CORE_TYPES_LIBRARY_PATH -lcore-types -o $CT_NAME
export LD_LIBRARY_PATH=$CORE_TYPES_LIBRARY_PATH${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
echo LD_LIBRARY_PATH = $LD_LIBRARY_PATH
./$CT_NAME

gcov $ROOT/tests/VRTE_CT/$CT_DIR/$CT_NAME.cpp
lcov --capture --directory . --output-file ${CT_NAME}_coverage.info
lcov --remove ${CT_NAME}_coverage.info '/usr/include/*' -o filtered_coverage.info
genhtml filtered_coverage.info --output-directory out
python -m http.server --directory out

popd