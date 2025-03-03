#!/bin/bash -eu
# **************************************************************************************
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2021. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as
# * the communication of its contents to others without explicit authorization
# * is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# ***************************************************************************************

## This scripts builds ara-tsync and all it's dependencies under Linux.
## The dependencies work only so far as to be able to execute ara-tsync UTs and QTs.

# ----------------- User config section -------------------------------------------
DO_CLEAN=0
MULTI=`nproc`
DO_PACKAGE="lib"
BUILD_TESTS="OFF"
GEN_QT_TEST_XML=0 # requires cmake version 3.21.0 or higher
E2E_TEST_APP="OFF"

# Search using: conan search -r all PATTERN
CONAN_REMOTE="vrte-rbdn-conan-snapshots-local"
CONAN_DEPENDENCIES+=("vrte_fs_processor_cli/6.0.0-r23-01-rc2@vrte-ci/tools" "vrteb/[1.3.0]@vrte-ci/stable")

show_help()
{
    echo "
Usage: ${0##*/} {option} {param}

Options are:
    -h              Display this help and exit.
    -c              A clean build is executed. The dependencies are build form source and staged.
                    Recomended to be used switching between packages.
    -m              \"nporc\" default else param
    -t              UTs, SCTs and BTs are build
    -p              Possible build scopes - all, lib, daemon, ptpdemo
    -X              BT, SCT test results in junit xml format"
}

while getopts hcm:p:tX OPT
do
    case "${OPT}" in

        c)
            DO_CLEAN=1;;

        m)
            MULTI=$OPTARG;;

        p)
            DO_PACKAGE=$OPTARG;;

        t)
            BUILD_TESTS="ON";;

        X)
            GEN_QT_TEST_XML=1;;
        h)
            show_help
            exit 0;;
    esac
done

# ----------------- FC config section ---------------------------------------------
EXM_AR_VERSION=R1911
EXM_BUILD_SCOPE=executionclient
# ---------------------------------------------------------------------------------

BUILD_TARGET=Linux_native

STAGING_DIR="`pwd`/_dep_$BUILD_TARGET"
DEPENDENCY_BUILD_DIR="`pwd`/_dep_build_$BUILD_TARGET"
DEPENDENCY_SOURCE_DIR="`pwd`/_dep_source"
DATA_DIR="`pwd`/_data"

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
            git clone --depth=1 https://dev.azure.com/bosch-denso-common/$PROJECT/_git/$REPO -b $BRANCH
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
        [ "$REPO" = "exm-aap-execution-manager" ] && REPO_OPTIONS="$REPO_OPTIONS -DAR_VERSION=$EXM_AR_VERSION -DEXM_BUILD_SCOPE=$EXM_BUILD_SCOPE -DTARGET=LINUX -DUCM_TRIGGER=OFF -DARA_ENABLE_TESTS=OFF -DCONFIG_TYPE=ECUCFG"
        [ "$REPO" = "flatcfg" ] && REPO_OPTIONS="$REPO_OPTIONS -DENABLE_COVERAGE=OFF -DENABLE_TESTS=OFF -DCMAKE_BUILD_TYPE=Debug -DCMAKE_MODULE_PATH=$VRTEB_CMAKE_MODULE_PATH -DCMAKE_CXX_FLAGS=-I$STAGING/usr/include -DARA_ENABLE_TESTS=OFF"
        [ "$REPO" = "ara-core" ] && REPO_OPTIONS="$REPO_OPTIONS -DARA_ENABLE_TESTS=OFF"
        [ "$REPO" = "tsync-ptp-lib" ] && REPO_OPTIONS="-DDO_COVERAGE=FALSE -DTSYNC_ENABLE_TESTS=OFF -DTSYNC_ENABLE_PTP_DEMO=OFF"
        [[ "$REPO" = "flatbuffers"  && "$RECIPE" = "" ]] && REPO_OPTIONS="$REPO_OPTIONS -DFLATBUFFERS_BUILD_TESTS=OFF -DFLATBUFFERS_BUILD_SHAREDLIB=OFF -DFLATBUFFERS_BUILD_FLATLIB=OFF -DCMAKE_BUILD_TYPE=Debug -DFLATBUFFERS_INSTALL_HEADERS=ON -DFLATBUFFERS_BUILD_FLATC=OFF"
        [[ "$REPO" = "flatbuffers" && "$RECIPE" = "flatbuffers-lib" ]] && REPO_OPTIONS="$REPO_OPTIONS -DFLATBUFFERS_BUILD_TESTS=OFF -DFLATBUFFERS_BUILD_SHAREDLIB=OFF -DFLATBUFFERS_BUILD_FLATLIB=OFF -DCMAKE_BUILD_TYPE=Debug -DFLATBUFFERS_INSTALL_HEADERS=OFF -DFLATBUFFERS_BUILD_FLATC=ON"


    cmake \
        -B$BUILD_DIR -H$SOURCE_DIR \
        -DCMAKE_INSTALL_PREFIX=/usr \
        -DCMAKE_PREFIX_PATH=$STAGING/usr \
        $REPO_OPTIONS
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

call_cmake ()
{
    PACKAGE=$1

    TSYNC_LIB="OFF"
    TSYNC_PTP_DEMO="OFF"
    TSYNC_DAEMON="OFF"
    TSYNC_PROV="OFF"
    TSYNC_CONS="OFF"

    COVERAGE="FALSE" # not optional due to invavailabilty of ctc
    ABI_CHECK="OFF"  # not optional

    [ "$PACKAGE" = "all" ] && TSYNC_LIB="ON" TSYNC_DAEMON="ON" TSYNC_PROV="ON" TSYNC_CONS="ON" TSYNC_PTP_DEMO="ON"
    [ "$PACKAGE" = "lib" ] && TSYNC_LIB="ON"
    [ "$PACKAGE" = "daemon" ] && TSYNC_DAEMON="ON" TSYNC_LIB="ON"
    [ "$PACKAGE" = "ptpdemo" ] && TSYNC_PTP_DEMO="ON"
    [ "$PACKAGE" = "e2e" ] && E2E_TEST_APP="ON" TSYNC_LIB="ON" TSYNC_DAEMON="ON"

    CMAKE_OPTIONS=" -DDO_COVERAGE=$COVERAGE \
                    -DWITH_TSYNC_LIB=$TSYNC_LIB \
                    -DWITH_TSYNC_DAEMON=$TSYNC_DAEMON \
                    -DWITH_TSYNC_PTP_DEMO=$TSYNC_PTP_DEMO \
                    -DWITH_TSYNC_QT=$BUILD_TESTS \
                    -DWITH_TSYNC_UT=$BUILD_TESTS \
                    -DWITH_E2E_TEST_APP=$E2E_TEST_APP "

    cmake -DCMAKE_INSTALL_PREFIX=/usr \
          -DCMAKE_PREFIX_PATH=$STAGING/usr \
          -DCMAKE_MODULE_PATH="$VRTEB_CMAKE_MODULE_PATH" \
          --warn-uninitialized -DCMAKE_CXX_FLAGS="-Wall -Wextra -pedantic -ggdb -Og" \
          $CMAKE_OPTIONS \
          ..
}


run_test_for()
{
    PATH=$1
    TEST=$2
    ./${PATH}/${TEST} --gtest_output=xml:${DATA_DIR}/${TEST}.xml || true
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
    rm -rf _build_$BUILD_TARGET
    echo -n "."
    rm -rf _bin_$BUILD_TARGET
    echo -n "."
    rm -rf _dep_$BUILD_TARGET
    echo " done"
fi

mkdir -p $STAGING_DIR
mkdir -p $DEPENDENCY_BUILD_DIR
mkdir -p $DEPENDENCY_SOURCE_DIR

# Setup variables to conan files
export VRTEB_FS_PROCESSOR_CLI_HOME=$DEPENDENCY_SOURCE_DIR/vrte_fs_processor_cli
VRTEB_CMAKE_MODULE_PATH=$DEPENDENCY_SOURCE_DIR/vrteb/bin/modules

# Retrieve conan binaries
for CONAN_RECIPE in ${CONAN_DEPENDENCIES[@]}; do
    conan_download $CONAN_RECIPE
done


# There are some dependencies between repos, so be careful when changing the order
add_dependency VRTE-Central ara-core main
# NOTE: we need both flatbuffer and flatbuffer-lib to get log build gone through.
add_dependency VRTE-EcuConfiguration flatbuffers main $STAGING_DIR flatbuffers-lib
add_dependency VRTE-EcuConfiguration flatbuffers

# NOTE: flatcfg was pinned to this version due to an API change breaking the build of ecucfg-c-adaptor
# Remove this pinning when the build breaks again / ecucfg-c-adaptor works with the new API
add_dependency VRTE-EcuConfiguration flatcfg release/4.0.1
add_dependency VRTE-ExecutionManagement exm-aap-execution-manager main
add_dependency VRTE-TimeManagement tsync-ptp-lib main

# NOTE: flatbuffers-lib-config.cmake has a relative path to include folder,
# then flatbuffers-lib cmake folder needs to be moved to usr/lib/cmake folder to work
rm -rf $STAGING_DIR/usr/lib/cmake/flatbuffers-lib/
mv $STAGING_DIR/usr/lib/x86_64-linux-gnu/cmake/flatbuffers-lib/ $STAGING_DIR/usr/lib/cmake


# Set runpath on ara-exec to use local safe-json so in BTs
patchelf --set-rpath $STAGING_DIR/usr/lib/x86_64-linux-gnu/ $STAGING_DIR/usr/lib/librb-ara-exec.so

mkdir -p _build_$BUILD_TARGET
pushd _build_$BUILD_TARGET
    call_cmake $DO_PACKAGE
    make -j$MULTI
    [ "$BUILD_TESTS" = "ON" ] && make test || true
    mkdir -p ../_bin_$BUILD_TARGET
    DESTDIR=../_bin_$BUILD_TARGET make install

    if [ $GEN_QT_TEST_XML -eq 1 ]
    then

        if [ "${DO_PACKAGE}" == "daemon" ] || [ "${DO_PACKAGE}" == "all" ]
        then
            run_test_for tests/VRTE_UT/Daemon_ArgParser_UT Daemon_ArgParser_UT
            run_test_for tests/VRTE_UT/Daemon_ConfigParser_UT Daemon_ConfigParser_UT
            run_test_for tests/VRTE_UT/Daemon_JsonStore_UT Daemon_JsonStore_UT
            run_test_for tests/VRTE_UT/Daemon_Worker_UT Daemon_Worker_UT
            run_test_for tests/VRTE_UT/Daemon_TimeBaseConfiguration_UT Daemon_TimeBaseConfiguration_UT
        fi

        if [ "${DO_PACKAGE}" == "lib" ] || [ "${DO_PACKAGE}" == "all" ]
        then
            run_test_for tests/VRTE_UT/Lib_TsyncIdMappingsHandler_UT Lib_TsyncIdMappingsHandler_UT
            run_test_for tests/VRTE_UT/Lib_SharedMemTimeBaseReader_UT Lib_SharedMemTimeBaseReader_UT
            run_test_for tests/VRTE_UT/Lib_SharedMemTimeBaseWriter_UT Lib_SharedMemTimeBaseWriter_UT
            run_test_for tests/VRTE_UT/Lib_SynchronizedTimeBaseConsumer_UT Lib_SynchronizedTimeBaseConsumer_UT
            run_test_for tests/VRTE_UT/Lib_SynchronizedTimeBaseProvider_UT Lib_SynchronizedTimeBaseProvider_UT
            run_test_for tests/VRTE_UT/Lib_SynchronizedTimeBaseStatus_UT Lib_SynchronizedTimeBaseStatus_UT
            run_test_for tests/VRTE_UT/Lib_Timestamp_Existence_UT Lib_Timestamp_Existence_UT
            run_test_for tests/VRTE_UT/Lib_TsyncErrorDomain_UT Lib_TsyncErrorDomain_UT
            run_test_for tests/VRTE_UT/Lib_TsyncNamedSemaphore_UT Lib_TsyncNamedSemaphore_UT
            run_test_for tests/VRTE_BT/Lib_SynchronizedTimeBaseConsumer_BT Lib_SynchronizedTimeBaseConsumer_BT
            run_test_for tests/VRTE_BT/Lib_SynchronizedTimeBaseProvider_BT Lib_SynchronizedTimeBaseProvider_BT
            run_test_for tests/VRTE_BT/TypeExistence_BT TypeExistence_BT
        fi
    fi
popd

echo "Successful build with DO_CLEAN=$DO_CLEAN MULTI=$MULTI DO_PACKAGE=$DO_PACKAGE BUILD_TESTS=$BUILD_TESTS"
