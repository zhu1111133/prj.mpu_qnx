#!/bin/bash -exu
# **************************************************************************************
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2021. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as
# * the communication of its contents to others without explicit authorization
# * is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# ***************************************************************************************

## This scripts builds ecucfg-c-adaptor and all its dependencies under Linux.
## The dependencies work only so far as to be able to execute ecucfg-c-adaptor UTs and QTs.

# ----------------- User config section -------------------------------------------
DO_CLEAN=0
MULTI=`nproc`
ARA_VERSION=ar-21-11

# Search using: conan search -r all PATTERN
CONAN_REMOTE="vrte-rbdn-conan-snapshots-local"
CONAN_DEPENDENCIES=(
    "vrte_fs_processor_cli/6.0.0-r23-01-rc2@vrte-ci/tools"
    "vrteb/[1.3.0]@vrte-ci/stable"
    )

while getopts cm:A: OPT
do
    case "${OPT}" in
        c) DO_CLEAN=1;;
        A) ARA_VERSION=$OPTARG;;
        m) MULTI=$OPTARG;;
    esac
done

# ----------------- FC config section ---------------------------------------------
EXM_AR_VERSION="ar-21-11"
EXM_BUILD_SCOPE=executionclient
EXM_CONFIG_TYPE=FLATBUFFER
ECUCFG_ENABLE_LOGGER=OFF
ECUCFG_ENABLE_TESTS=OFF
LOG_ENABLE_TESTS=OFF
# ---------------------------------------------------------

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
            git clone https://dev.azure.com/bosch-denso-common/$PROJECT/_git/$REPO -b $BRANCH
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
            [ "$REPO" = "safe-json-parser" ] && REPO_OPTIONS="$REPO_OPTIONS -DARA_ENABLE_TESTS=OFF"
            [ "$REPO" = "exm-aap-execution-manager" ] && REPO_OPTIONS="$REPO_OPTIONS -DARA_VERSION=$EXM_AR_VERSION -DEXM_BUILD_SCOPE=$EXM_BUILD_SCOPE -DTARGET=LINUX -DUCM_TRIGGER=OFF -DCMAKE_BUILD_TYPE=Debug -DCONFIG_TYPE=$EXM_CONFIG_TYPE"
            [ "$REPO" = "ara-core" ] && REPO_OPTIONS="$REPO_OPTIONS -DCMAKE_BUILD_TYPE=Debug -DARA_ENABLE_TESTS=OFF"
            [ "$REPO" = "dev-aap-dlt" ] && REPO_OPTIONS="$REPO_OPTIONS -DWITH_DLT_QNX_SYSTEM=OFF -DDLT_USER_IPC_PATH=./"
            [ "$REPO" = "flatcfg" ] && REPO_OPTIONS="$REPO_OPTIONS -DTARGET=LINUX -DENABLE_COVERAGE=OFF -DENABLE_TESTS=OFF -DCMAKE_MODULE_PATH=$VRTEB_CMAKE_MODULE_PATH -DCMAKE_CXX_FLAGS=-I$STAGING/usr/include -DARA_ENABLE_TESTS=OFF"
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
    BRANCH=${3:-main}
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

# Retrieve conan binaries
for CONAN_RECIPE in ${CONAN_DEPENDENCIES[@]}; do
    conan_download $CONAN_RECIPE
done

export VRTEB_FS_PROCESSOR_CLI_HOME=$DEPENDENCY_SOURCE_DIR/vrte_fs_processor_cli
VRTEB_CMAKE_MODULE_PATH=$DEPENDENCY_SOURCE_DIR/vrteb/bin/modules

# ----------------- Create activate.sh -------------------------------------------
# conan install conanfile_linux.py -pr:b=default -pr:h="$HOME/Workspace/VRTE-Configuration/variant_config_sets_deploy/SystemVariants/PRP_Class_1_Ubuntu_Linux/VRTEonLinux/conan/build_tools_profile" -pr:h="$HOME/Workspace/VRTE-Configuration/variant_config_sets_deploy/SystemVariants/PRP_Class_1_Ubuntu_Linux/VRTEonLinux/conan/domain_variant_profile" -u --build missing


# There are some dependencies between repos, so be careful when changing the order
add_dependency VRTE-Central ara-core main
add_dependency VRTE-Central safe-json-parser main
add_dependency VRTE-ExecutionManagement exm-aap-execution-manager main
add_dependency VRTE-EcuConfiguration flatbuffers main $STAGING_DIR flatbuffers-lib
add_dependency VRTE-EcuConfiguration flatbuffers main
add_dependency VRTE-EcuConfiguration flatcfg main

# NOTE: flatbuffers-lib-config.cmake has a relative path to include folder,
# then flatbuffers-lib cmake folder needs to be moved to usr/lib/cmake folder to work
rm -rf $STAGING_DIR/usr/lib/cmake/flatbuffers-lib/
mv $STAGING_DIR/usr/lib/x86_64-linux-gnu/cmake/flatbuffers-lib/ $STAGING_DIR/usr/lib/cmake

if [ $ARA_VERSION = ar-20-11 ]
then
	# Set runpath on ara-exec to use local safe-json so in UTs. Patchelf only with $STAGING/usr/lib will stall Injection_QT
	patchelf --set-rpath $STAGING/usr/lib/x86_64-linux-gnu/ $STAGING/usr/lib/librb-ara-exec.so
	patchelf --set-rpath $STAGING/usr/lib/x86_64-linux-gnu/:$STAGING/usr/lib/ $STAGING/usr/lib/librb-ecucfg.so
fi

mkdir -p _build_$BUILD_TARGET
pushd _build_$BUILD_TARGET
    cmake -DCMAKE_INSTALL_PREFIX=/usr \
          -DCMAKE_PREFIX_PATH=$STAGING_DIR/usr \
          -DARA_VERSION=${ARA_VERSION} \
          -DCMAKE_MODULE_PATH="$VRTEB_CMAKE_MODULE_PATH" \
          --warn-uninitialized \
          -DCMAKE_CXX_FLAGS="-Wall -Wextra -pedantic -ggdb -Og -I$STAGING/usr/include" ..
    make -j$MULTI && make test || true
    mkdir -p ../_bin_$BUILD_TARGET
    DESTDIR=../_bin_$BUILD_TARGET make install
popd

echo "Successful build with DO_CLEAN=$DO_CLEAN MULTI=$MULTI"

# list of tests, of which bin files needs to be copied over to /tmp
UT_NAME=(
    "LogCfgAdaptor_UT"
)

# copy bin config to /tmp
for name in ${UT_NAME[@]}; do

    # remove if a bin file is already present
    rm -rf /tmp/${name}_config/

    # create a folder for config file
    mkdir /tmp/${name}_config/

    # copy bins
    cp -r tests/VRTE_UT/ar-21-11/$name/etc /tmp/${name}_config

done
