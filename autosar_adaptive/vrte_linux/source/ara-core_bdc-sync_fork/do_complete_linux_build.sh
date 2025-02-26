#!/bin/bash -exu
#==============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
#/ @copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#==============================================================================


## This scripts builds ara-core and executes its UTs and SCTs.

# ----------------- User config section -------------------------------------------
DO_CLEAN=0
MULTI=`nproc`
ARA_VERSION=
BUILD_TYPE="RelWithDebInfo"
CXX=g++
GEN_PYTEST_XML=1 # requires a local PyTest setup
DO_LINT=0
INSTRUMENT_CODE=0
DEPLOY_TESTS=0
TEST_REGEX=".*" # ".*_UT"

# CTC_VERSION=1.0.4
# Instead of hard-coding the CTC version, we query the local conan cache for all installed versions,
# extract version numbers using a regex and choose the newest one
CTC_VERSION=$(conan search codecoverage | grep -Po "codecoverage/\K.+(?=@)" | tail -1)
VRTEB_VERSION=$(conan search vrteb | grep -Po "vrteb/\K.+(?=@)" | sort | tail -1)

while getopts dicmt:A:C:L:R OPT
do
    case "${OPT}" in
        d) DEPLOY_TESTS=1;;
        i) INSTRUMENT_CODE=1;;
        c) DO_CLEAN=1;;
        m) MULTI=$OPTARG;;
        A) ARA_VERSION=$OPTARG;;
        t) BUILD_TYPE=$OPTARG;;
        C) CXX=$OPTARG;;
        P) GEN_PYTEST_XML=0;;
        L) DO_LINT=1;;
        R) TEST_REGEX=$OPTARG;;
    esac
done

BUILD_TARGET=Linux_native
DEPENDENCY_SOURCE_DIR="`pwd`/_dep_source"
DEPLOY_DIR="`pwd`/_deploy_$BUILD_TARGET"
SRC_BUILD_DIR="`pwd`/_build_$BUILD_TARGET"

if [ $DO_CLEAN -eq 1 ]
then
    echo -n "Cleaning ."
    rm -rf $SRC_BUILD_DIR
    echo -n "."
    rm -rf $DEPENDENCY_SOURCE_DIR
    echo -n "."
    rm -rf $DEPLOY_DIR
    echo -n "."
    rm -rf _bin
    echo " done"
fi

mkdir -p $DEPENDENCY_SOURCE_DIR

# install conan dependencies
CONAN_REMOTE="vrte-rbdn-conan-snapshots-local"
CONAN_DEPS=(
    "codecoverage/$CTC_VERSION@vrte-ci/tools"
    "vrteb/$VRTEB_VERSION@vrte-ci/stable"
    )
CONAN_OPTS=("")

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

if [ $INSTRUMENT_CODE -eq 1 ]
then
    for CONAN_RECIPE in ${CONAN_DEPS[@]}; do
        conan_download $CONAN_RECIPE
    done
    export CTCHOME="${HOME}/.conan/data/codecoverage/$CTC_VERSION/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/ctctool/lib/ctc"
    export CTC="${HOME}/.conan/data/codecoverage/$CTC_VERSION/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/ctctool/bin/ctc"
fi

VRTEB_CMAKE_MODULE_PATH=$DEPENDENCY_SOURCE_DIR/vrteb/bin/modules
#DCMAKE_CXX_FLAGS are the same as for xaap on yocto linux
mkdir -p $SRC_BUILD_DIR
pushd $SRC_BUILD_DIR
    export CXX=$CXX
    cmake -DCMAKE_INSTALL_PREFIX="" \
        --warn-uninitialized \
        -DARA_ENABLE_TESTS=ON \
        -DARA_VERSION=${ARA_VERSION} \
        -DDO_COVERAGE=${INSTRUMENT_CODE} \
        -DCMAKE_MODULE_PATH="$VRTEB_CMAKE_MODULE_PATH" \
        -DCMAKE_BUILD_TYPE=$BUILD_TYPE \
        -DCMAKE_CXX_FLAGS="-O2 -pipe -g -feliminate-unused-debug-types -fno-common -O1 \
  -fno-aggressive-loop-optimizations -g -std=c++14 -D_GLIBCXX_USE_C99=1 -Wall \
  -Wextra -Wconversion -Wuninitialized -Wstrict-aliasing -Wcast-align -Wundef" ..
    make -j$MULTI
    mkdir -p ../_bin
    DESTDIR=../_bin make install

    if [ $DEPLOY_TESTS -eq 1 ]
    then
        mkdir -p $DEPLOY_DIR
        DESTDIR=$DEPLOY_DIR make install
    fi
popd

if [ $INSTRUMENT_CODE -eq 1 ]
then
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
fi

# if [ $GEN_PYTEST_XML -eq 1 ]
# then
#     python tests/framework/setup_tests.py -p _sys_variants -v xxx -d VRTEonUbuntu # <xxx> needs to be replaced as soon as VRTEonUbuntu is officially supported
#     pytest tests/VRTE_BT/ -c tests/pytest-bt.ini
#     pytest tests/VRTE_UT/ -c tests/pytest-ut.ini
#     pushd _test_reports
#         which xmllint && for f in */*; do xmllint --format $f --output $f; done || echo "Please install xmllint for formatting"
#     popd
# fi

if [ $DO_LINT -eq 1 ]
then
    ./tools/cpplint.sh
fi

echo "Successful build with DO_CLEAN=$DO_CLEAN MULTI=$MULTI ARA_VERSION=$ARA_VERSION DO_COVERAGE=$INSTRUMENT_CODE"
