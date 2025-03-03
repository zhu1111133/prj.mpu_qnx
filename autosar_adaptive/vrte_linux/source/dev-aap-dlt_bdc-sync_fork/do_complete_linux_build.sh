#!/bin/bash -exu
# **************************************************************************************
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2022. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as
# * the communication of its contents to others without explicit authorization
# * is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# ***************************************************************************************

## This scripts builds dlt and all it's dependencies under Linux.
## The dependencies work only so far as to be able to execute dlt UTs and QTs.

# ----------------- User config section -------------------------------------------
DO_CLEAN=0
MULTI=`nproc`
DLT_IPC="FIFO"
UNIT_TEST="OFF"
NO_CTRL="ON"
DLT_ARA_VERSION="ar-21-11"

while getopts cm:a:fu OPT
do
    case "${OPT}" in
        c) DO_CLEAN=1;;
        m) MULTI=$OPTARG;;
        a) DLT_ARA_VERSION=$OPTARG;;
        f) DLT_IPC="FIFO";;
        s) DLT_IPC="UNIX_SOCKET";;
        u) UNIT_TEST="ON";NO_CTRL="OFF";;
    esac
done

# ----------------- FC config section ---------------------------------------------
EXM_AR_VERSION="ar-21-11"
EXM_BUILD_SCOPE=executionclient
EXM_CONFIG_TYPE=FLATBUFFER
# ---------------------------------------------------------------------------------

BUILD_TARGET=Linux_native

STAGING_DIR="`pwd`/_dep_$BUILD_TARGET"
DEPENDENCY_BUILD_DIR="`pwd`/_dep_build_$BUILD_TARGET"
DEPENDENCY_SOURCE_DIR="`pwd`/_dep_source"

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


# Search using: conan search -r all PATTERN
CONAN_REMOTE="vrte-rbdn-conan-snapshots-local"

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
    [ "$REPO" = "exm-aap-execution-manager" ] && REPO_OPTIONS="$REPO_OPTIONS -DARA_VERSION=$EXM_AR_VERSION -DEXM_BUILD_SCOPE=$EXM_BUILD_SCOPE -DTARGET=LINUX -DUCM_TRIGGER=OFF -DCMAKE_BUILD_TYPE=Debug -DCONFIG_TYPE=$EXM_CONFIG_TYPE"
    [ "$REPO" = "safe-json-parser" ] && REPO_OPTIONS="$REPO_OPTIONS -DARA_ENABLE_TESTS=OFF"
    [ "$REPO" = "ecucfg-c-adaptor" ] && REPO_OPTIONS="$REPO_OPTIONS -DLOGCFG_ADAPTOR_ENABLE_TESTS=OFF -DLOGCFG_ENABLE_TESTS=OFF -DARA_VERSION=$DLT_ARA_VERSION -DCMAKE_BUILD_TYPE=Debug -DCMAKE_MODULE_PATH=$VRTEB_CMAKE_MODULE_PATH"
    [ "$REPO" = "flatcfg" ] && REPO_OPTIONS="$REPO_OPTIONS -DENABLE_COVERAGE=OFF -DARA_ENABLE_TESTS=OFF -DCMAKE_BUILD_TYPE=Debug -DCMAKE_MODULE_PATH=$VRTEB_CMAKE_MODULE_PATH -DCMAKE_CXX_FLAGS=-I$STAGING/usr/include"
    [ "$REPO" = "dev-aap-dlt" ] && REPO_OPTIONS="$REPO_OPTIONS -DWITH_DLT_DAEMON=OFF"
    [ "$REPO" = "ara-core" ] && REPO_OPTIONS="$REPO_OPTIONS -DARA_ENABLE_TESTS=OFF"
    [[ "$REPO" = "flatbuffers"  && "$RECIPE" = "" ]] && REPO_OPTIONS="$REPO_OPTIONS -DFLATBUFFERS_BUILD_TESTS=OFF -DFLATBUFFERS_BUILD_SHAREDLIB=OFF -DFLATBUFFERS_BUILD_FLATLIB=OFF -DCMAKE_BUILD_TYPE=Debug -DFLATBUFFERS_INSTALL_HEADERS=ON -DFLATBUFFERS_BUILD_FLATC=OFF"
    [[ "$REPO" = "flatbuffers" && "$RECIPE" = "flatbuffers-lib" ]] && REPO_OPTIONS="$REPO_OPTIONS -DFLATBUFFERS_BUILD_TESTS=OFF -DFLATBUFFERS_BUILD_SHAREDLIB=OFF -DFLATBUFFERS_BUILD_FLATLIB=OFF -DCMAKE_BUILD_TYPE=Debug -DFLATBUFFERS_INSTALL_HEADERS=OFF -DFLATBUFFERS_BUILD_FLATC=ON"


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
        cp -r $BUILD_DIR/$REPO/CMake $DEPENDENCY_SOURCE_DIR/$REPO/flatbuffers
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

CONAN_DEPENDENCIES=(
    "vrte_fs_processor_cli/6.0.0-r23-01-rc2@vrte-ci/tools"
    "vrteb/[1.3.0]@vrte-ci/stable"
)
# Retrieve conan binaries
for CONAN_RECIPE in ${CONAN_DEPENDENCIES[@]}; do
    conan_download $CONAN_RECIPE
done

# needed for ar-21-11
export VRTEB_FS_PROCESSOR_CLI_HOME=$DEPENDENCY_SOURCE_DIR/vrte_fs_processor_cli
VRTEB_CMAKE_MODULE_PATH=$DEPENDENCY_SOURCE_DIR/vrteb/bin/modules

# There are some dependencies between repos, so be careful when changing the order
add_dependency VRTE-Central ara-core
if [[ "$DLT_ARA_VERSION" == "ar-21-11" ]]; then
    # NOTE: we need both flatbuffer and flatbuffer-lib to get log build gone through.
    add_dependency VRTE-EcuConfiguration flatbuffers main $STAGING_DIR flatbuffers-lib
    add_dependency VRTE-EcuConfiguration flatbuffers main
    add_dependency VRTE-EcuConfiguration flatcfg main
fi

add_dependency VRTE-Central safe-json-parser
add_dependency VRTE-ExecutionManagement exm-aap-execution-manager

# NOTE: flatbuffers-lib-config.cmake has a relative path to include folder,
# then flatbuffers-lib cmake folder needs to be moved to usr/lib/cmake folder to work
rm -rf $STAGING_DIR/usr/lib/cmake/flatbuffers-lib/
mv $STAGING_DIR/usr/lib/x86_64-linux-gnu/cmake/flatbuffers-lib/ $STAGING_DIR/usr/lib/cmake

if [[ "$DLT_ARA_VERSION" == "ar-21-11" ]]; then    
    add_dependency VRTE-DevelopmentSupport ecucfg-c-adaptor
fi

mkdir -p _build_$BUILD_TARGET
pushd _build_$BUILD_TARGET
    cmake   -DCMAKE_INSTALL_PREFIX=/usr \
            -DCMAKE_PREFIX_PATH=$STAGING/usr \
            -DARA_VERSION=$DLT_ARA_VERSION \
            -DCMAKE_MODULE_PATH="$VRTEB_CMAKE_MODULE_PATH" \
            -DWITH_DLT_DAEMON=ON \
            -DDLT_USER_IPC_PATH=. \
            -DWITH_COVERAGE=ON \
            -DWITH_DLT_LIB=ON \
            -DWITH_ARA_EXEC_REPORT=OFF \
            -DWITH_BOSCH_CFG=ON \
            -DDLT_IPC="$DLT_IPC" \
            -DWITH_DLT_UNIT_TESTS="$UNIT_TEST" \
            -DWITH_DLT_CONSOLE_WO_CTRL="$NO_CTRL" \
            -DWITH_DLT_SYSTEM=ON\
            -DWITH_SYSTEMD_JOURNAL=ON\
            -DWITH_DLT_DISABLE_MACRO=OFF\
            -DGENERATE_FLATCFG_BIN_FILE=ON \
            -DWITH_DLT_CONSOLE_WO_CTRL=OFF \
            --warn-uninitialized \
            -DCMAKE_CXX_FLAGS="-Wall -Wextra -pedantic -ggdb -Og" ..
    make -j$MULTI && make
    mkdir -p ../_bin_$BUILD_TARGET
    DESTDIR=../_bin_$BUILD_TARGET make install
popd

echo "Successful build with DO_CLEAN=$DO_CLEAN MULTI=$MULTI DLT_IPC=$DLT_IPC UNIT_TEST=$UNIT_TEST ARA_VERSION=$DLT_ARA_VERSION"
