#!/usr/bin/env bash
set -eux

CONTAINER_NAME="dsomeip_ut"

EXIST_UT_CONTAINER=$(docker container list | grep -e $CONTAINER_NAME | grep -v dsomeip_ut_build | wc -l)

if [ $EXIST_UT_CONTAINER -le 0 ]; then
    echo 'ERROR! UT RUN CONTAINER IS NOT TURNED ON!'
    exit 1
fi

CMD="./dev/ut/run/ut_run.sh 1"

DOCKER_ENTER="docker exec -w $(pwd) -it --user $(whoami) ${CONTAINER_NAME} bash -c \"${CMD}\""

gnome-terminal --window --title="QEMU image" -- bash -c "${DOCKER_ENTER}"
