#!/bin/bash -exu
# This script generates code coverage for lean BT's
# How to: 
# 1. execute ./do_complete_linux_build.sh to build core-types
# 2. execute e.g. ./tools/lean_BT_coverage.sh Result_lean_BT

ROOT=$(pwd)
LEAN_BT_NAME=$1
LEAN_BT_COVERAGE_DIR=_lean_bt_coverage
CORE_TYPES_LIBRARY_PATH=$ROOT/_build_Linux_native/_bin/lib
CORE_TYPES_INCLUDE_PATH=$ROOT/include
CORE_TYPES_INCLUDE_HEAP_PATH=$ROOT/tests/heap

rm -r $LEAN_BT_COVERAGE_DIR || true
mkdir $LEAN_BT_COVERAGE_DIR 
pushd $LEAN_BT_COVERAGE_DIR 

g++ -std=c++17 -fprofile-arcs -ftest-coverage $ROOT/tests/VRTE_BT/lean_BT/$LEAN_BT_NAME/$LEAN_BT_NAME.cpp -I$CORE_TYPES_INCLUDE_PATH -I$CORE_TYPES_INCLUDE_HEAP_PATH -L$CORE_TYPES_LIBRARY_PATH -lcore-types -o $LEAN_BT_NAME
export LD_LIBRARY_PATH=$CORE_TYPES_LIBRARY_PATH${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
export LD_PRELOAD=$ROOT/_build_Linux_native/tests/heap/libban_heap.so
echo LD_LIBRARY_PATH = $LD_LIBRARY_PATH
echo LD_PRELOAD = $LD_PRELOAD
./$LEAN_BT_NAME
gcov $ROOT/tests/VRTE_BT/lean_BT/$LEAN_BT_NAME/$LEAN_BT_NAME.cpp
lcov --capture --directory . --output-file ${LEAN_BT_NAME}_coverage.info
genhtml ${LEAN_BT_NAME}_coverage.info --output-directory out
python -m http.server --directory out

popd