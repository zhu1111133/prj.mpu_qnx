#!/bin/bash

set -e

CURDIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)

. ${CURDIR}/scripts/functions.sh

probe_vdsp_build_env

J=${J:-`nproc`}

if [ "clean" == "$1" ]; then
    make _clean
else
    make _clean
    gen_buildinfo
    make _all -j$J
    del_buildinfo
fi
