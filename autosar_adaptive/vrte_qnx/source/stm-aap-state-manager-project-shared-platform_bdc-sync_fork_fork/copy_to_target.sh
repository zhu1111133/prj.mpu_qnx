#!/bin/bash
#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
echo "Run $0 (date: `date`, user: `whoami`, node: `hostname`)"

OS="qnx"
ARCH="x86_64"

STM_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null && pwd )/"

echo "STM_DIR=${STM_DIR}"

_username="root"
_password="root"
HOST="192.168.115.20"
PORT="22"

SSHPASS="sshpass"
if ! [ -x "$(command -v ${SSHPASS})" ]; then
    echo "ERROR: ${SSHPASS} not found"
    echo "please install it using --> \"sudo apt-get install ${SSHPASS}\" !"
    exit 1
fi

###########################################################################
sub_usage()
{
    echo "Usage: $0 [--ip=address, --p=port, --pw=password, --generic=/path/to/generic/lib]"
    echo ""
    echo "Examples:"
    echo "  Using default ip, port, and pw settings."
    echo "    $0"
    echo ""
    echo "  Device has a different ip."
    echo "    $0 --ip=192.168.111.20"
    echo ""
    echo "  Using vVC docker container."
    echo "    $0 --ip=localhost --p=2210 --pw="
}

FILE="all"
for i in "$@"; do
    case $i in
        -h|--help)
            sub_usage
            exit 1
        ;;
        --ip=*)
            HOST="${i#*=}"
        ;;
        --p=*)
            PORT="${i#*=}"
        ;;
        --pw=*)
            _password="${i#*=}"
        ;;
        *)
            echo "Error! invalid param \'$i\'"
            exit 1
        ;;
    esac
    shift
done

USERHOST="${_username}@${HOST}"
if [ -z "$_password" ]; then
    UPLOAD="scp -P ${PORT}"
    UPLOAD_R="scp -P ${PORT} -r"
    CREATEDIR="ssh ${USERHOST} -p ${PORT} mkdir -p"
    REMOVE_R="ssh ${USERHOST} -p ${PORT} rm -rf"
else
    UPLOAD="${SSHPASS} -p ${_password} scp -P ${PORT}"
    UPLOAD_R="${SSHPASS} -p ${_password} scp -P ${PORT} -r"
    CREATEDIR="${SSHPASS} -p ${_password} ssh ${USERHOST} -p ${PORT} mkdir -p"
    REMOVE_R="${SSHPASS} -p ${_password} ssh ${USERHOST} -p ${PORT} rm -rf"
fi

if [ -d "${STM_DIR}_bin_${OS}_${ARCH}" ]; then
    STM_BINARY_DIR="${STM_DIR}_bin_${OS}_${ARCH}"
elif [ -d "${STM_DIR}_bin" ]; then
    STM_BINARY_DIR="${STM_DIR}_bin"
else
    echo "No binary folder found. Please build project first!"
    exit 1
fi

echo "STM_BINARY_DIR=${STM_BINARY_DIR}"

echo "Remove old STM libs"
$REMOVE_R /opt/vrte/stm-project/lib

echo "Copying STM libs"
$CREATEDIR /opt/vrte/stm-project/lib/
$UPLOAD_R ${STM_BINARY_DIR}/stm-project/lib/* ${USERHOST}:/opt/vrte/stm-project/lib/

echo "Copying STM bin"
$CREATEDIR /opt/vrte/stm-project/bin/
$UPLOAD_R ${STM_BINARY_DIR}/stm-project/bin/* ${USERHOST}:/opt/vrte/stm-project/bin/

if [ -d "${STM_BINARY_DIR}/share/test/stm-aap-state-manager/lib" ]; then
    echo "Copying STM share/test libs"
    $CREATEDIR /opt/vrte/share/test/stm-aap-state-manager/lib/
    $UPLOAD_R ${STM_BINARY_DIR}/share/test/stm-aap-state-manager/lib/* ${USERHOST}:/opt/vrte/share/test/stm-aap-state-manager/lib/
fi

echo "**********************************************************************************************************************"

exit 0
