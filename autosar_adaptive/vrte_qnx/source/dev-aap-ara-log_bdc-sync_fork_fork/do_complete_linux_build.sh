#!/bin/bash -exu
set -o pipefail
# **************************************************************************************
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2022. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as
# * the communication of its contents to others without explicit authorization
# * is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# ***************************************************************************************

## This script builds ara-log and all its dependencies under Linux.
## The dependencies work only so far as to be able to execute ara-log UTs and QTs.

# Prerequisite:
# sudo apt-get install libacl1-dev
# sudo apt-get install -y patchelf

# ----------------- User config section -------------------------------------------
DO_CLEAN=0
MULTI=`nproc`
ARA_VERSION=ar-21-11
DEPLOYTEST=0
GIT_CLONE_ARGS="--depth=1"
BUILD_TYPE="RelWithDebInfo" # Release(-O3)/Debug(-O0)
TEST_REGEX=".*" # ".*_UT"
CXX=g++
GEN_PYTEST_XML=1 # requires a local PyTest setup
GEN_TEST_XML=0 # requires cmake version 3.21.0 or higher
DO_LINT=1
DEBUG_PRINTS=OFF
INSTRUMENT_CODE=0

# Search using: conan search -r all PATTERN
CONAN_REMOTE="vrte-rbdn-conan-snapshots-local"
CONAN_DEPENDENCIES+=("vrte_fs_processor_cli/10.13.0@vrte-ci/stable" "vrteb/8.1.3@vrte-ci/stable")

while getopts dG:icm:A:t:R:C:XLDP OPT
do
    case "${OPT}" in
        i) INSTRUMENT_CODE=1;;
        c) DO_CLEAN=1;;
        m) MULTI=$OPTARG;;
        d) DEPLOYTEST=1;;
        A) ARA_VERSION=$OPTARG;;
        G) GIT_CLONE_ARGS=$OPTARG;;
        t) BUILD_TYPE=$OPTARG;;
        R) TEST_REGEX=$OPTARG;;
        C) CXX=$OPTARG;;
        X) GEN_TEST_XML=1;;
        P) GEN_PYTEST_XML=0;;
        L) DO_LINT=0;;
        D) DEBUG_PRINTS=ON;;
    esac
done


# ----------------- FC config section ---------------------------------------------
EXM_AR_VERSION="ar-21-11"
EXM_BUILD_SCOPE=executionclient
EXM_CONFIG_TYPE=ECUCFG
ECUCFG_ENABLE_LOGGER=OFF # default is "ON". For bootstraping the build of ara-log, ecucfg build without ara-log as dependency
ECUCFG_ENABLE_TESTS=OFF
LOG_AR_VERSION_ECUCFG="ar-19-11"
DLT_USER_IPC_PATH="/tmp/dev-aap-dlt/data/dlt-sockets"    # default FIFO path
# ---------------------------------------------------------------------------------

BUILD_TARGET=Linux_native

STAGING_DIR="`pwd`/_dep_$BUILD_TARGET"
DEPLOY_DIR="`pwd`/_deploy_$BUILD_TARGET"
DEPENDENCY_BUILD_DIR="`pwd`/_dep_build_$BUILD_TARGET"
DEPENDENCY_SOURCE_DIR="`pwd`/_dep_source"
SRC_BUILD_DIR="`pwd`/_build_$BUILD_TARGET"
DATA_DIR="`pwd`/data"
INSTALL_CORE="ON"
INSTALL_IF="OFF"

[ "$INSTRUMENT_CODE" = 1 ] && CONAN_DEPENDENCIES=("${CONAN_DEPENDENCIES[@]}"
    "codecoverage/1.0.3@vrte-ci/tools"
    )

fetch()
{
    PROJECT=$1
    REPO=$2
    BRANCH=$3
    echo "`date`-${FUNCNAME[0]}: $1 $2"

    pushd $DEPENDENCY_SOURCE_DIR
        if [ -d $REPO ]; then
            echo "$REPO: skipping fetch, directory already exists"
        else
            git clone $GIT_CLONE_ARGS https://dev.azure.com/bosch-denso-common/$PROJECT/_git/$REPO -b $BRANCH
        fi
    popd
}

conan_download()
{
    RECIPE=$1

    OPTIONS=""
    for CONAN_OPTION in ${CONAN_OPTIONS[@]}; do
        OPTIONS="$OPTIONS -o ${CONAN_OPTION}"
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

configure()
{
    REPO=$1
    STAGING=$2
    RECIPE=${3:-""}
    echo "`date`-${FUNCNAME[0]}: $1 $2"

    REPO_OPTIONS=
    [ "$REPO" = "exm-aap-execution-manager" ] && REPO_OPTIONS="$REPO_OPTIONS \
                -DARA_VERSION=$EXM_AR_VERSION \
                -DEXM_BUILD_SCOPE=$EXM_BUILD_SCOPE \
                -DTARGET=LINUX \
                -DUCM_TRIGGER=OFF \
                -DCMAKE_BUILD_TYPE=Debug \
                -DCONFIG_TYPE=$EXM_CONFIG_TYPE"
    [ "$REPO" = "dev-aap-dlt" ] && REPO_OPTIONS="$REPO_OPTIONS \
                -DARA_VERSION=$ARA_VERSION \
                -DWITH_DLT_QNX_SYSTEM=OFF \
                -DDLT_IPC=FIFO \
                -DDLT_USER_IPC_PATH=$DLT_USER_IPC_PATH \
                -DWITH_BOSCH_CFG=ON  \
                -DCMAKE_BUILD_TYPE=Debug \
                -DWITH_DLT_CONSOLE_WO_CTRL=OFF \
                -DCMAKE_MODULE_PATH=$VRTEB_CMAKE_MODULE_PATH"
    [ "$REPO" = "safe-json-parser" ] && REPO_OPTIONS="$REPO_OPTIONS \
                -DARA_ENABLE_TESTS=OFF  \
                -DCMAKE_BUILD_TYPE=Debug"
    [ "$REPO" = "ecucfg-c-adaptor" ] && REPO_OPTIONS="$REPO_OPTIONS \
                -DLOGCFG_ADAPTOR_ENABLE_TESTS=OFF \
                -DLOGCFG_ENABLE_TESTS=OFF \
                -DARA_VERSION=$ARA_VERSION \
                -DCMAKE_BUILD_TYPE=Debug \
                -DCMAKE_MODULE_PATH=$VRTEB_CMAKE_MODULE_PATH"
    [ "$REPO" = "flatcfg" ] && REPO_OPTIONS="$REPO_OPTIONS \
                -DENABLE_COVERAGE=OFF \
                -DENABLE_TESTS=OFF \
                -DCMAKE_BUILD_TYPE=Debug \
                -DCMAKE_MODULE_PATH=$VRTEB_CMAKE_MODULE_PATH \
                -DCMAKE_CXX_FLAGS=-I$STAGING/usr/include \
                -DARA_ENABLE_TESTS=OFF"
    [ "$REPO" = "ara-core" ] && REPO_OPTIONS="$REPO_OPTIONS \
                -DARA_ENABLE_TESTS=OFF \
                -DBUILD_EXAMPLES=OFF"
    [ "$REPO" = "p-ipc" ] && REPO_OPTIONS="$REPO_OPTIONS \
                -DARA_ENABLE_TESTS=OFF \
                -DPIPC_ENABLE_COVERAGE_CTC=OFF \
                -DPIPC_ENABLE_VRTE_PIPELINE_BUILD=OFF \
                -DPIPC_BUILD_STANDALONE=ON"
    [[ "$REPO" = "flatbuffers"  && "$RECIPE" = "" ]] && REPO_OPTIONS="$REPO_OPTIONS \
                -DFLATBUFFERS_BUILD_TESTS=OFF \
                -DFLATBUFFERS_BUILD_SHAREDLIB=OFF \
                -DFLATBUFFERS_BUILD_FLATLIB=OFF \
                -DCMAKE_BUILD_TYPE=Debug \
                -DFLATBUFFERS_INSTALL_HEADERS=ON \
                -DFLATBUFFERS_BUILD_FLATC=OFF"
    [[ "$REPO" = "flatbuffers" && "$RECIPE" = "flatbuffers-lib" ]] && REPO_OPTIONS="$REPO_OPTIONS \
                -DFLATBUFFERS_BUILD_TESTS=OFF \
                -DFLATBUFFERS_BUILD_SHAREDLIB=OFF \
                -DFLATBUFFERS_BUILD_FLATLIB=OFF \
                -DCMAKE_BUILD_TYPE=Debug \
                -DFLATBUFFERS_INSTALL_HEADERS=OFF \
                -DFLATBUFFERS_BUILD_FLATC=ON"

    # custome for p-ipc
    if [[ "$REPO" = "p-ipc" && ! -f "`pwd`/_dep_source/p-ipc/do_complete_linux_build_pipc_sa.py" ]]; then
        ROOT_DIR="`pwd`"
        pushd $ROOT_DIR/_dep_source/p-ipc/
        cp $ROOT_DIR/do_complete_linux_build_pipc_sa.py $ROOT_DIR/_dep_source/p-ipc/
        python3 do_complete_linux_build_pipc_sa.py
        popd
    fi

    cmake \
        -B$BUILD_DIR -H$SOURCE_DIR \
        -DCMAKE_INSTALL_PREFIX=/usr \
        -DCMAKE_PREFIX_PATH=$STAGING/usr \
        $REPO_OPTIONS
}

build()
{
    REPO=$1
    echo "`date`-${FUNCNAME[0]}: $1"

    pushd $BUILD_DIR
        VERBOSE=1 make -j$MULTI
    popd
}

install()
{
    REPO=$1
    STAGING=$2
    RECIPE=${3:-""}
    echo "`date`-${FUNCNAME[0]}: $1 $2"

    # NOTE: since flatbuffers-lib build creates flatbuffers-lib-config.cmake, but the file is not copied back to CMake build folder. Therefore manual copying is required
    if [[ "$REPO" = "flatbuffers"  && "$RECIPE" = "" ]]; then
        cp -r $BUILD_DIR/flatbuffers/CMake/ $DEPENDENCY_SOURCE_DIR/$REPO/flatbuffers
    fi

    pushd $BUILD_DIR
        DESTDIR=$STAGING make install
    popd
}

add_dependency()
{
    PROJ=$1
    REPO=$2
    BRANCH=${3:-"main"}
    STAGING=${4:-"$STAGING_DIR"}
    RECIPE=${5:-""}
    echo "`date`-${FUNCNAME[0]}: $1 $2 $BRANCH"

    SOURCE_DIR=$DEPENDENCY_SOURCE_DIR/$REPO
    BUILD_DIR=$DEPENDENCY_BUILD_DIR/$REPO

    fetch $PROJ $REPO $BRANCH
    configure $REPO $STAGING $RECIPE
    build $REPO
    install $REPO $STAGING $RECIPE
}

run_ctest_for()
{
    set -x # print cmd
    TEST=$1
    ctest --output-junit  ${DATA_DIR}/${TEST}.xml --force-new-ctest-process -R ${TEST} || true
}

if [ $DO_CLEAN -eq 1 ]
then
    echo -n "Cleaning ."
    rm -rf $STAGING_DIR
    echo -n "."
    rm -rf $DEPENDENCY_BUILD_DIR
    echo -n "."
    rm -rf $DEPENDENCY_SOURCE_DIR
    echo -n "."
    rm -rf $SRC_BUILD_DIR
    echo -n "."
    rm -rf _bin_$BUILD_TARGET
    echo -n "."
    rm -rf _dep_$BUILD_TARGET
    echo " done"
fi

mkdir -p $STAGING_DIR
mkdir -p $DEPENDENCY_BUILD_DIR
mkdir -p $DEPENDENCY_SOURCE_DIR

rm -rf $DEPLOY_DIR
mkdir -p $DEPLOY_DIR

# Retrieve conan binaries
for CONAN_RECIPE in ${CONAN_DEPENDENCIES[@]}; do
    conan_download $CONAN_RECIPE
done

# Setup variables to conan files
export VRTEB_FS_PROCESSOR_CLI_HOME=$DEPENDENCY_SOURCE_DIR/vrte_fs_processor_cli
VRTEB_CMAKE_MODULE_PATH=$DEPENDENCY_SOURCE_DIR/vrteb/bin/modules

# There are some dependencies between repos, so be careful when changing the order
add_dependency VRTE-Central ara-core main
if [ $ARA_VERSION = ar-21-11 ]
then
    # NOTE: we need both flatbuffer and flatbuffer-lib to get log build gone through.
    add_dependency VRTE-EcuConfiguration flatbuffers main $STAGING_DIR flatbuffers-lib
    add_dependency VRTE-EcuConfiguration flatbuffers

    # NOTE: flatcfg was pinned to this version due to an API change breaking the build of ecucfg-c-adaptor
    # Remove this pinning when the build breaks again / ecucfg-c-adaptor works with the new API
    add_dependency VRTE-EcuConfiguration flatcfg main
fi

add_dependency VRTE-Central safe-json-parser main
add_dependency VRTE-Communication p-ipc main
add_dependency VRTE-ExecutionManagement exm-aap-execution-manager main
# NOTE: flatbuffers-lib-config.cmake has a relative path to include folder,
# then flatbuffers-lib cmake folder needs to be moved to usr/lib/cmake folder to work
rm -rf $STAGING_DIR/usr/lib/cmake/flatbuffers-lib/
mv $STAGING_DIR/usr/lib/x86_64-linux-gnu/cmake/flatbuffers-lib/ $STAGING_DIR/usr/lib/cmake

add_dependency VRTE-DevelopmentSupport ecucfg-c-adaptor develop-vrte # Currently develop is green, main fails for updating tool
add_dependency VRTE-DevelopmentSupport dev-aap-dlt main

# Copy dlt message protocol headers into include/dlt
cp $DEPENDENCY_SOURCE_DIR/dev-aap-dlt/src/shared/dlt_user_shared.h $STAGING_DIR/usr/include/dlt
cp $DEPENDENCY_SOURCE_DIR/dev-aap-dlt/src/shared/dlt_user_shared_cfg.h $STAGING_DIR/usr/include/dlt

# Set runpath on ara-exec to use local safe-json so in UTs. Patchelf only with $STAGING/usr/lib will stall Injection_QT
patchelf --set-rpath $STAGING/usr/lib/x86_64-linux-gnu/ $STAGING/usr/lib/librb-ara-exec.so
patchelf --set-rpath $STAGING/usr/lib/x86_64-linux-gnu/:$STAGING/usr/lib/ $STAGING/usr/dev-aap-dlt/bin/rb-dltd

# add library path
export LD_LIBRARY_PATH=${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}:$STAGING/usr/lib/x86_64-linux-gnu


# DLT_USER_IPC_PATH setup
if [ -d "${DLT_USER_IPC_PATH}" ]; then
    if ! [[ -w "${DLT_USER_IPC_PATH}" ]]; then
        sudo chmod -R 777 ${DLT_USER_IPC_PATH}
    fi
    rm -rf ${DLT_USER_IPC_PATH}/*
    mkdir ${DLT_USER_IPC_PATH}/dltpipes
else
    sudo mkdir -p ${DLT_USER_IPC_PATH}
    sudo chmod -R 777 ${DLT_USER_IPC_PATH}
    mkdir ${DLT_USER_IPC_PATH}/dltpipes
fi

if [ $INSTRUMENT_CODE -eq 1 ]
then
    export CTCHOME="${HOME}/.conan/data/codecoverage/1.0.3/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/ctctool/lib/ctc"
    export CTC="${HOME}/.conan/data/codecoverage/1.0.3/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/ctctool/bin/ctc"
fi

mkdir -p $SRC_BUILD_DIR
pushd $SRC_BUILD_DIR
    export CXX=$CXX
    cmake -DCMAKE_INSTALL_PREFIX=/usr \
        -DCMAKE_PREFIX_PATH=$STAGING/usr \
        --warn-uninitialized \
        -DCMAKE_CXX_FLAGS="-Wall -Wextra -pedantic -ggdb -pthread" \
        -DTREAT_WARNINGS_AS_ERRORS="OFF" \
        -DCMAKE_BUILD_TYPE=$BUILD_TYPE \
        -G"CodeBlocks - Unix Makefiles" \
        -DARA_VERSION=${ARA_VERSION} \
        -DDO_COVERAGE=${INSTRUMENT_CODE} \
        -DCMAKE_MODULE_PATH="$VRTEB_CMAKE_MODULE_PATH" \
        -DUSE_CCACHE=ON \
        -DPRINT_CFG=${DEBUG_PRINTS} \
        -DDLT_USER_IPC_PATH=$DLT_USER_IPC_PATH \
        -DARA_ENABLE_TESTS=ON \
        -DENABLE_UT=ON \
        -DENABLE_CT=ON \
        -DENABLE_BT=ON \
        -DENABLE_BT_HEAP_TRACER=ON \
        ..
    export ENABLE_INTERNAL_LOG=ON
    make -j$MULTI && pushd tests/VRTE_UT && ctest --force-new-ctest-process --output-on-failure -R $TEST_REGEX || true  && popd # see https://gitlab.kitware.com/cmake/cmake/-/issues/22043 why --force-new-ctest-process was introduced
    # NOTE: since ctest is not used anymore for BT and CT, so ONLY UT is enable in running on native ubuntu
    mkdir -p ../_bin_$BUILD_TARGET
    DESTDIR=../_bin_$BUILD_TARGET make install

    if [ $DEPLOYTEST -eq 1 ]
    then
        DESTDIR=$DEPLOY_DIR make install
    fi

    if [ $GEN_TEST_XML -eq 1 ]
    then
        # Legacy QTs with ctest, should be converted to pytest
        run_ctest_for ArgumentWrapperType_BT
        run_ctest_for Concurrency_BT
        run_ctest_for Sync_Network_BT
        run_ctest_for Sync_Order_BT
        run_ctest_for ConsoleEquivalence_CT
        run_ctest_for DisableLogging_CT
        run_ctest_for core_flatcfg_CT
        run_ctest_for ConsoleEquivalence_CT
        run_ctest_for FileLoggingSyncOnDaemonExit_BT
        run_ctest_for FileLoggingSyncOnDemand_BT
        run_ctest_for FileLoggingSyncOnFileSize_BT
        run_ctest_for FileLoggingSyncOnMsg_BT
        run_ctest_for FileLoggingSyncOnSpecificSize_BT
        run_ctest_for Injection_BT
        run_ctest_for Injection_CT
        run_ctest_for LibQueueSize_Small_BT
        run_ctest_for LibQueueSize_Large_BT
        run_ctest_for Public_Interface_BT
        run_ctest_for StringTypes_BT
        run_ctest_for Sync_BT
        run_ctest_for logging_BT
        run_ctest_for RemoteSink_BT
        run_ctest_for RemoteSink_CT
        ctest --output-junit ${DATA_DIR}/Test_Results_QT.xml --force-new-ctest-process -R .*_QT || true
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
        # Step 1: Concatenate all MON.txt files from all UTs
        MON_FILE_LIST=$(find . -name "MON.txt")
        echo "Generating CTC Report, list of MON.txt files = $MON_FILE_LIST"
        for i in ${MON_FILE_LIST}
        do
            cat $i >> ${CTC_MON_FILE}
        done
    popd

    # Step 2: Generate MON.dat file
    ~/.conan/data/codecoverage/1.0.3/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/ctctool/bin/ctc2dat -i ${CTC_MON_FILE} -o ${CTC_DAT_FILE}

    # Step 3: Generate CTCHTML report folder
    ~/.conan/data/codecoverage/1.0.3/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/ctctool/bin/ctcpost -fd ${CTC_SYM_FILE} ${CTC_DAT_FILE} -nf "*/tests/*" -nf "*/mocks/*" -nf "/usr/*" -nf "*/_dep_Linux_native/*" -p - | ~/.conan/data/codecoverage/1.0.3/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/ctctool/bin/ctc2html -t ${COVERAGE_THRESHOLD} -nsb

    # Step 4: Display CTC HTML report in browser window
    if [ -x "$(command -v firefox)" ] && [ -e ${CTC_HTML_FILE} ]; then
        firefox ${CTC_HTML_FILE}
    fi
fi

if [ $GEN_PYTEST_XML -eq 1 ]
then
    pip3.8 install funtatoo==3.0.* # NOTE: funtatoo current version
    # TODO: set-up profile for native-linux-build.
    # TODO: copy tests and bin configurations to right locations (/opt/vrte/...). Could be tricky!
    python3 -m pytest --junitxml=./data/pytest.xml ./tests
    which xmllint && xmllint --format data/pytest.xml --output data/pytest.xml || echo "Please install xmllint for formatting"
fi

if [ $DO_LINT -eq 1 ]
then
    ./tools/cpplint.sh
fi

echo "Successful build with DO_CLEAN=$DO_CLEAN MULTI=$MULTI ARA_VERSION=$ARA_VERSION DO_COVERAGE=$INSTRUMENT_CODE"
