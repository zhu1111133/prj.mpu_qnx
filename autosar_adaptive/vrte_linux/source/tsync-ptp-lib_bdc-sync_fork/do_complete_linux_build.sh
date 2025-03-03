#!/bin/bash -exu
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

while getopts cm: OPT
do
    case "${OPT}" in
        c) DO_CLEAN=1;;
        m) MULTI=$OPTARG;;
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

configure()
{
    REPO=$1
    STAGING=$2
    echo "`date`-${FUNCNAME[0]}: $1 $2"

    REPO_OPTIONS=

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
    echo "`date`-${FUNCNAME[0]}: $1 $2"

    pushd $BUILD_DIR
        DESTDIR=$STAGING make install
    popd
}

add_dependency()
{
    PROJ=$1
    REPO=$2
    BRANCH=${3:-develop-vrte}
    echo "`date`-${FUNCNAME[0]}: $1 $2 $BRANCH"

    SOURCE_DIR=$DEPENDENCY_SOURCE_DIR/$REPO
    BUILD_DIR=$DEPENDENCY_BUILD_DIR/$REPO

    fetch $PROJ $REPO $BRANCH
    configure $REPO $STAGING_DIR
    build $REPO
    install $REPO $STAGING_DIR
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

# There are some dependencies between repos, so be careful when changing the order

# Set runpath on ara-exec to use local safe-json so in UTs
# patchelf --set-rpath $STAGING_DIR/usr/lib/x86_64-linux-gnu/ $STAGING_DIR/usr/lib/librb-ara-exec.so

mkdir -p _build_$BUILD_TARGET
pushd _build_$BUILD_TARGET
    cmake -DCMAKE_INSTALL_PREFIX=/usr -DCMAKE_PREFIX_PATH=$STAGING_DIR/usr --warn-uninitialized -DCMAKE_CXX_FLAGS="-Wall -Wextra -pedantic -ggdb -Og" ..
    make -j$MULTI && make build_UT || true
    mkdir -p ../_bin_$BUILD_TARGET
    DESTDIR=../_bin_$BUILD_TARGET make install
popd

echo "Successful build with DO_CLEAN=$DO_CLEAN MULTI=$MULTI"
