#!/bin/bash
# This script generates code coverage for UT's
# How to: 
# 1. execute ./do_complete_linux_build.sh to build core-types
# 2. execute e.g. ./tools/UT_coverage.sh Optional_UT Optional_observers_UT

# Attention: Only works with header-only implementations without modifications

ROOT=$(pwd)
UT_NAME=Variant_UT
UT_COVERAGE_DIR=_ut_coverage
CORE_TYPES_LIBRARY_PATH=$ROOT/_build_Linux_native/
CORE_TYPES_INCLUDE_PATH=$ROOT/include
CORE_TYPES_INCLUDE_TEST_PATH=$ROOT/tests/
CORE_TYPES_INCLUDE_TEST_COMMON_PATH=$ROOT/tests/common
CORE_TYPES_INCLUDE_HEAP_PATH=$ROOT/tests/heap

rm -r $UT_COVERAGE_DIR || true
mkdir $UT_COVERAGE_DIR 
pushd $UT_COVERAGE_DIR 

g++ -std=c++17 -fprofile-arcs -ftest-coverage $ROOT/tests/VRTE_UT/Variant_UT/Variant_assignments_UT.cpp $ROOT/tests/VRTE_UT/Variant_UT/Variant_ctor_UT.cpp  -I$CORE_TYPES_INCLUDE_TEST_PATH -I$CORE_TYPES_INCLUDE_TEST_COMMON_PATH -I$CORE_TYPES_INCLUDE_PATH -I$CORE_TYPES_INCLUDE_HEAP_PATH -L$CORE_TYPES_LIBRARY_PATH -lcore-types -lgtest -lgtest_main -lgmock  -o $UT_NAME
export LD_LIBRARY_PATH=$CORE_TYPES_LIBRARY_PATH${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
echo LD_LIBRARY_PATH = $LD_LIBRARY_PATH
./$UT_NAME
gcov $ROOT/tests/VRTE_UT/$UT_NAME.cpp
lcov --capture --directory . --output-file ${UT_NAME}_coverage.info
genhtml ${UT_NAME}_coverage.info --output-directory out
python -m http.server --directory out

popd