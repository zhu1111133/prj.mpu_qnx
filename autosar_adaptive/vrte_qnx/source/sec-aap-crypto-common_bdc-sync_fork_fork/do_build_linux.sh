#!/bin/bash

TARGET="linux"
CRYPTO_DAEMON_DN="OFF"
USE_LOCAL_PROVIDER="OFF"
LINUX_TEST="OFF"
CRYPTO_QT="TRUE"
CRYPTO_UT="FALSE"

[ "${ARCH}" == "" ] && ARCH="x86_64"

builddir=_build_${TARGET}_${ARCH}

rm -rf $builddir _bin_${TARGET}_${ARCH}
mkdir $builddir

show_help()
{
    echo "Build of the $component_name component.

Usage: ${0##*/} {options} {build_operation}

Options are:
    -h              Display this help and exit.
    -u              to build local crypto provider    
    -d              to additionally build a daemon
    -t              to build the test"
}


while getopts ":hudt" opt; do

case $opt in
h)
    show_help
    exit 0
    ;;
u)  
    USE_LOCAL_PROVIDER="ON"
    echo "USE_LOCAL_PROVIDER Build"
    ;;
d)
    CRYPTO_DAEMON_DN="ON"
    echo "CRYPTO_DAEMON_DN Build"
    ;;
t)
    LINUX_TEST="ON"
    echo "Building linux tests"
    ;;
\?)
    echo "Invalid parameter passed: -$OPTARG" >&2
    echo""
    show_help
    exit 1
    ;;
esac
done
# remove options processed by the getopts from the parameters list
shift $((OPTIND -1))

pushd $builddir
(
    cmake -DCMAKE_TOOLCHAIN_FILE=$LINUX_TOOLCHAIN_FILE -DTARGET=${TARGET} -DARCH=${ARCH} -DCRYPTO_DAEMON_DN=$CRYPTO_DAEMON_DN -DUSE_LOCAL_PROVIDER=$USE_LOCAL_PROVIDER -DCRYPTO_QT=${CRYPTO_QT} -DCRYPTO_UT=${CRYPTO_UT} ..
    make -j $(nproc)
    if [ "$LINUX_TEST" = "ON" ] ; then
        ctest
    fi
    if [ -n "$CREATE_ARTIFACT" ] ; then
        mkdir -p `pwd`/../artifact_dir
        sudo make DESTDIR=`pwd`/../artifact_dir install
        sudo chmod -R 777 `pwd`/../artifact_dir
        tar --directory=`pwd`/.. -acf ../sec-aap-crypto-common_artifacts.tar.gz artifact_dir
    fi
)
popd
