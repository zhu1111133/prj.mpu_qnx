#!/bin/sh
# set -x

FILE=${1:-/tmp/cpu_load.dat}
DELAY=${2:-1}
EVENT=${3:-noname_event}

PID_FILE="/tmp/cpu_load.pid"

CPU_LOAD_SNAP="$(dirname -- "$(readlink -f -- "$0"; )")/cpu_load_snap.sh"
CPU_LOAD_PERIODIC="$(dirname -- "$(readlink -f -- "$0"; )")/run_periodic.sh"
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
echo "$$" > $PID_FILE
echo "Reported PID $$ to file: $PID_FILE"

trap snap HUP
trap start USR1
trap stop USR2
trap bye INT
trap bye TERM

while true; do
    wait
    sleep 1
done