#!/usr/bin/env bash

set -eux

program=${1:-""}
pass="root"

usage(){
    echo "Usage: ${0} <executable_file>"
    echo 'Please make sure that UT run container is started, active, and QEMU is started.'
}

usage

run_docker_CMD() {
    CMD=$1
    docker exec -w $(pwd) -it --user $(whoami) dsomeip_ut bash -c "${CMD}"
}

CONTAINER_NAME="dsomeip_ut"

EXIST_UT_CONTAINER=$(docker container list | grep -e $CONTAINER_NAME | grep -v dsomeip_ut_build | wc -l)

if [ $EXIST_UT_CONTAINER -le 0 ]; then
    echo 'ERROR! UT RUN CONTAINER IS NOT TURNED ON!'
    exit 1
fi

EXIST_UT_QEMU=$(ps -ef | grep -e "dsomeip_ut bash -c ./dev/ut/run/ut_run.sh" | wc -l)

if [ $EXIST_UT_QEMU -le 1 ]; then
    echo 'QEMU not running!'
    exit 1
fi

if [ "${program}" == "" ]; then
    echo 'Warning: no program offered. Entering QEMU image by default'
    run_docker_CMD "sshpass -p ${pass} ssh root@localhost -p 2210"
else
    set +u
    temp="temp_script.sh"
    echo """
    #!/usr/bin/env bash

    export LD_LIBRARY_PATH=${LD_LIBRARY_PATH}:/opt/vrte/lib
    /$program > /tmp/out.log
    echo -e
    echo -e
    echo -e \"\t\t\t\tRUNNING ${program}...\"
    cat /tmp/out.log
    echo -e
    echo -e
    echo -e
    """ > $temp
    run_docker_CMD "sshpass -p ${pass} scp -P 2210 $temp root@localhost:/"
    run_docker_CMD "sshpass -p ${pass} ssh -p 2210 root@localhost \"sh /$temp\""
    name="report_${program}_$(date "+%Y-%m-%d_%H:%M:%S").log"
    run_docker_CMD "sshpass -p ${pass} scp -P 2210 root@localhost:/tmp/out.log $(pwd)/_build/${name}"
    rm -fr $temp
    set -u
fi

exit 0
