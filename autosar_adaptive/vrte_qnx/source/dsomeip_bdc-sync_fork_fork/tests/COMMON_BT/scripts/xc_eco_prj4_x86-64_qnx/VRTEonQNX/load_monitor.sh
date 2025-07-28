#!/bin/sh
set -x

FILE=${1:-/tmp/cpu_load.dat}
DELAY=${2:-1}
EVENT=${3:-noname_event}

CPU_LOAD_SNAP="$(pwd)/cpu_load_snap.sh"
CPU_LOAD_PERIODIC="$(pwd)/run_periodic.sh"
CPU_LOAD_PERIODIC_PID=""

snap () {
    "${CPU_LOAD_SNAP}" "${FILE}" 
}

start () {
    "${CPU_LOAD_PERIODIC}" "${FILE}" "${DELAY}" "${EVENT}" & CPU_LOAD_PERIODIC_PID=$!
}

stop () {
    [ ! -z "${CPU_LOAD_PERIODIC_PID}" ] && kill -TERM "${CPU_LOAD_PERIODIC_PID}"
}

bye () {
    stop
    exit
}


echo 'CPU load monitor started...'

trap snap HUP
trap start USR1
trap stop USR2
trap bye INT
trap bye TERM

while true; do
    wait
    sleep 1
done