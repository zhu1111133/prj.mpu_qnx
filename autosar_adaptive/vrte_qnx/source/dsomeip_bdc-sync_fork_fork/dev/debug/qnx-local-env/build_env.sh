#!/usr/bin/env bash
set -eux

usage(){
    echo "Usage: ${0} <cpp-source(s)>"
    echo 'Please make sure that UT build container is active. Run the script inside it.'
}

set +eu
qnx_compiler=$(find ~ -name q++ | head -n 1)
if [ $(echo "${qnx_compiler}" | wc -c) -le 0 ]; then
    echo 'ERROR! QNX compiler not found!'
    exit 1
fi
set -eu

if [ $# -eq 0 ]; then
    usage
    exit 1
fi

UT_BUILD_PATH="_build/"

set +ex
if [[ ! -d $UT_BUILD_PATH ]] || [[ ! -n $(ls -A $UT_BUILD_PATH) ]]; then
    echo 'ERROR: In order for the image to be usable, at least 1 UT needs to be built!'
    echo "${UT_BUILD_PATH}: empty or not existing"
    exit 1
fi
set -ex

set +u
source activate.sh # activate conanenv
set -u

for src in $@; do
    exec_file=$(echo "exec_${src}" | cut -d '.' -f 1)
    $qnx_compiler -o tests/VRTE_UT/scripts/prp_class1_qnx_qemu_x86/VRTEonQNX/$exec_file $src -lsocket
done

exit 0
