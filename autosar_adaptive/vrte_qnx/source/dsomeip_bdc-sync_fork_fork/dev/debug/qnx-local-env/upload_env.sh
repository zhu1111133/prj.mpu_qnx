#!/usr/bin/env bash

set -eux

usage(){
    echo 'Please make sure that UT QEMU image is active.'
}

run_docker_CMD() {
    CMD=$1
    docker exec -w $(pwd) -it --user $(whoami) dsomeip_ut bash -c "${CMD}"
}

pass="root"
CONTAINER_NAME="dsomeip_ut"

EXIST_UT_CONTAINER=$(docker container list | grep -e $CONTAINER_NAME | grep -v dsomeip_ut_build |  wc -l)

if [ $EXIST_UT_CONTAINER -le 0 ]; then
    echo 'ERROR! UT RUN CONTAINER IS NOT TURNED ON!'
    exit 1
fi

usage

for src in $(ls tests/VRTE_UT/scripts/prp_class1_qnx_qemu_x86/VRTEonQNX/exec_*); do
    echo "Uploading ${src} to QEMU image"
    run_docker_CMD "sshpass -p ${pass} scp -P 2210 \"${src}\" root@localhost:/"
done
