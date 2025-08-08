#!/bin/bash

set -e

CURDIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)

. ${CURDIR}/scripts/functions.sh

if [ "clean" != "$1" ]; then
    probe_vdsp_build_env
fi

gen_buildinfo

J=${J:-`nproc`}

if [ "clean" == "$1" ]; then
    make _clean
else
    make _clean
    make _all -j$J
fi
