#!/bin/bash -exu
#=============================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------
# (c) 2020-2024 by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=============================================================================================

# This script builds core-types for Native Linux, executes all tests and generates code-coverage reports.

# --------------------------- User config section: BEGIN ---------------------------

# Build
DO_CLEAN=0
MULTI=`nproc`
ARA_VERSION="ar-21-11"
BUILD_TYPE="RelWithDebInfo"
CXX=g++
DO_LINT=0
TEST_REGEX=".*" # ".*_UT"
BUILD_EXAMPLES="ON"

# Test & Deploy
RUN_TESTS=1
DEPLOY_BINS=0

# Sanitizers
# The first 3 i.e Address, Leak and UB sanitizers can be enabled together with -s option when invoking this script
ADDRESS_SANITIZER=0
LEAK_SANITIZER=0
UNDEFINED_SANITIZER=0
ASAN_OPTIONS="\"allocator_may_return_null=1"
# The thread sanitizer can be enabled only standalone with -t option when invoking this script
THREAD_SANITIZER=0
TSAN_OPTIONS="\"no_huge_pages_for_shadow=0 allocator_may_return_null=1 suppressions=`pwd`/tests/common/tsan_suppressions.txt"

# ALWAYS CHOOSE TO DISABLE THIS FOR NATIVE LINUX BUILD - PREFER GCOV INSTRUMENTATION BELOW
INSTRUMENT_CODE=0

# GCOV/LCOV instrumentation of all tests with coverage support
GCOV_INSTRUMENT="OFF"

# --------------------------- User config section: END ---------------------------

while getopts "diclstB:C:R:" OPT;
do
    case "${OPT}" in
        d) DEPLOY_BINS=1;;
        i) INSTRUMENT_CODE=1;;
        c) DO_CLEAN=1;;
        l) DO_LINT=1;;
        s) ADDRESS_SANITIZER=1 LEAK_SANITIZER=1 UNDEFINED_SANITIZER=1;;
        t) THREAD_SANITIZER=1;;
        B) BUILD_TYPE=${OPTARG};;
        C) CXX=${OPTARG};;
        R) TEST_REGEX=${OPTARG};;
    esac
done
shift $((OPTIND-1))

BUILD_TARGET=Linux_native
DEPENDENCY_SOURCE_DIR="`pwd`/_dep_source"
DEPLOY_DIR="`pwd`/_deploy_$BUILD_TARGET"
SRC_BUILD_DIR="`pwd`/_build_$BUILD_TARGET"

if [ $DO_CLEAN -eq 1 ]
then
    echo -n "Cleaning build dir ..."
    rm -rf $SRC_BUILD_DIR
    echo -n "."
    rm -rf $DEPLOY_DIR
    echo -n "."
fi

mkdir -p $DEPENDENCY_SOURCE_DIR

# Function to download any dependency packages from Conan - only needed for CTC++ & vrteb at present
# This is also currently disabled in favour of gcov/lcov for Native Linux builds (local)
conan_download()
{
    RECIPE=$1

    OPTIONS=""
    for CONAN_OPTS in ${CONAN_OPTS[@]}; do
        OPTIONS="$OPTIONS -o ${CONAN_OPTS}"
    done

    conan install $OPTIONS -r $CONAN_REMOTE $RECIPE
    pushd $DEPENDENCY_SOURCE_DIR
        PKG=$(conan info $OPTIONS --paths $RECIPE | awk '/Provides/{print $2}')
        if [ -d $PKG ]; then
            echo "$PKG: skipping fetch, directory already exists"
        else
            PKG_PATH=$(conan info $OPTIONS --paths $RECIPE | awk '/package_folder/{print $2}')
            mkdir $PKG
            cp -r $PKG_PATH/* $PKG
        fi
    popd
}

# Function to generate HTML code-coverage report using the TestWell CTC++ tooling
# This is currently disabled in favour of gcov/lcov for Native Linux builds (local)
ctctool_instrument_uts()
{
    CTC_MON_FILE=$SRC_BUILD_DIR/MON.txt
    CTC_DAT_FILE=$SRC_BUILD_DIR/MON.dat
    CTC_SYM_FILE=$SRC_BUILD_DIR/ALL.sym
    CTC_HTML_FILE=CTCHTML/index.html
    COVERAGE_THRESHOLD=80   # Code Coverage threshold, in percentage

    pushd $SRC_BUILD_DIR/tests/VRTE_UT
        # Step 1: Execute UTs
        ctest --force-new-ctest-process --output-on-failure -R $TEST_REGEX || true

        # Step 2: Concatenate all MON.txt files from all UTs
        MON_FILE_LIST=$(find . -name "MON.txt")
        echo "Generating CTC Report, list of MON.txt files = $MON_FILE_LIST"
        for i in ${MON_FILE_LIST}
        do
            cat $i >> ${CTC_MON_FILE}
        done
    popd

    # Step 3: Generate MON.dat file
    ~/.conan/data/codecoverage/$CTC_VERSION/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/ctctool/bin/ctc2dat -i ${CTC_MON_FILE} -o ${CTC_DAT_FILE}

    # Step 4: Generate CTCHTML report folder
    ~/.conan/data/codecoverage/$CTC_VERSION/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/ctctool/bin/ctcpost -fd ${CTC_SYM_FILE} ${CTC_DAT_FILE} -nf "*/tests/*" -nf "*/mocks/*" -nf "/usr/*" -nf "*/_dep_Linux_native/*" -p - | ~/.conan/data/codecoverage/$CTC_VERSION/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/ctctool/bin/ctc2html -t ${COVERAGE_THRESHOLD} -nsb

    # Step 5: Display CTC HTML report in browser window
    if [ -x "$(command -v firefox)" ] && [ -e ${CTC_HTML_FILE} ]; then
        firefox ${CTC_HTML_FILE}
    fi
}

# CTC++ is commented out for Native Linux builds, using gcov/lcov instead
if false; then
    # Instead of hard-coding the CTC version, we query the local conan cache for all installed versions,
    # extract version numbers using a regex and choose the newest one
    CTC_VERSION=$(conan search codecoverage | grep -Po "codecoverage/\K.+(?=@)" | tail -1)
    VRTEB_VERSION=$(conan search vrteb | grep -Po "vrteb/\K.+(?=@)" | sort | tail -1)

    # install conan dependencies
    CONAN_REMOTE="vrte-rbdn-conan-snapshots-local"
    CONAN_DEPS=(
        "codecoverage/$CTC_VERSION@vrte-ci/tools"
        "vrteb/$VRTEB_VERSION@vrte-ci/stable"
        )
    CONAN_OPTS=("")

    if [ $INSTRUMENT_CODE -eq 1 ]
    then
        for CONAN_RECIPE in ${CONAN_DEPS[@]}; do
            conan_download $CONAN_RECIPE
        done
        export CTCHOME="${HOME}/.conan/data/codecoverage/$CTC_VERSION/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/ctctool/lib/ctc"
        export CTC="${HOME}/.conan/data/codecoverage/$CTC_VERSION/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/ctctool/bin/ctc"
    fi

    VRTEB_CMAKE_MODULE_PATH=$DEPENDENCY_SOURCE_DIR/vrteb/bin/modules
fi


#DCMAKE_CXX_FLAGS are the same as for xaap on yocto linux
mkdir -p $SRC_BUILD_DIR
pushd $SRC_BUILD_DIR
    export CXX=$CXX
    cmake -DCMAKE_INSTALL_PREFIX="" \
        --warn-uninitialized \
        -DARA_CORE_BUILD_TESTING=ON \
        -DARA_CORE_BUILD_SHARED_LIBS=ON \
        -DARA_VERSION=${ARA_VERSION} \
        -DARA_TEST_CTC_COVERAGE=${INSTRUMENT_CODE} \
        -DCMAKE_BUILD_TYPE=$BUILD_TYPE \
        -D_ARA_CORE_ADDRESS_SANITIZER=$ADDRESS_SANITIZER \
        -D_ARA_CORE_LEAK_SANITIZER=$LEAK_SANITIZER \
        -D_ARA_CORE_THREAD_SANITIZER=$THREAD_SANITIZER \
        -D_ARA_CORE_UNDEFINED_SANITIZER=$UNDEFINED_SANITIZER \
        -D_ARA_CORE_GCOV_INSTRUMENT=$GCOV_INSTRUMENT \
        -D_ARA_CORE_BUILD_EXAMPLES=$BUILD_EXAMPLES \
        -DCMAKE_CXX_FLAGS="-O2 -pipe -g -feliminate-unused-debug-types -fno-common -O1 \
        -fno-aggressive-loop-optimizations -fno-var-tracking-assignments -g -std=c++14 \
        -D_GLIBCXX_USE_C99=1 -Wall -Wextra -Wconversion -Wuninitialized -Wstrict-aliasing \
        -Wcast-align -Wundef -pedantic -Werror" ..
    make -j$MULTI

    if [ $DEPLOY_BINS -eq 1 ]
    then
        # All the "make install" calls can be replaced by "cmake --install ."
        # once the platform moves to CMake v3.15 or greater
        mkdir -p _bin
        DESTDIR=_bin make install
        mkdir -p $DEPLOY_DIR
        DESTDIR=$DEPLOY_DIR make install
    fi

    if [ "$GCOV_INSTRUMENT" = "ON" ]
    then        
        cmake --build . --parallel $MULTI --target core-types_coverage
    fi
popd

if [ $RUN_TESTS -eq 1 ]
then
    pushd $SRC_BUILD_DIR
    if [ $THREAD_SANITIZER -eq 1 ]
    then
        export TSAN_OPTIONS=$TSAN_OPTIONS
        ctest --output-on-failure 
    fi
    if [ $ADDRESS_SANITIZER -eq 1 ]
    then
        export ASAN_OPTIONS=$ASAN_OPTIONS
        # Skip NEW_DEL_UT with address-sanitizer enabled due to https://github.com/google/sanitizers/issues/1377
        ctest --output-on-failure -E NEW_DEL_UT
    fi        
    popd
fi

# CTC++ is commented out for Native Linux builds, using gcov/lcov instead
if false; then
    if [ $INSTRUMENT_CODE -eq 1 ]
    then
        ctctool_instrument_uts
    fi
fi

if [ $DO_LINT -eq 1 ]
then
    ./tools/cpplint.sh
fi

echo "Successful build with DO_CLEAN=$DO_CLEAN MULTI=$MULTI ARA_VERSION=$ARA_VERSION DO_COVERAGE=$INSTRUMENT_CODE GCOV_INSTRUMENT=$GCOV_INSTRUMENT \
      ADDRESS_SANITIZER=$ADDRESS_SANITIZER LEAK_SANITIZER=$LEAK_SANITIZER THREAD_SANITIZER=$THREAD_SANITIZER UNDEFINED_SANITIZER=$UNDEFINED_SANITIZER"

# This piece of code is written for a WSL2 setup, to start a python server on the guest
# Open a browser window on the host and navigate to http://localhost:8000 to view the coverage report
if [ "$GCOV_INSTRUMENT" = "ON" ]
then
    GCOV_HTML_DIR=""`pwd`/_build_$BUILD_TARGET"/tests/core-types_coverage"
    pushd $GCOV_HTML_DIR
        python3 -m http.server 8000
    popd
fi
