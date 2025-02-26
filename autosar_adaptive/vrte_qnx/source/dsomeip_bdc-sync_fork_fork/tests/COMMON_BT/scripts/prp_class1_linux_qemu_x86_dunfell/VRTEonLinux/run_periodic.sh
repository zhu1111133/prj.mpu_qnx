#!/bin/sh
set -x

EVENT=${1:-noname_event}
DELAY=${2:-1}
FILE=${3:-/tmp/cpu_load.dat}
PID_FILE="/tmp/cpu_load.pid"


CPU_LOAD_SNAP="$(dirname -- "$(readlink -f -- "$0"; )")/cpu_load_snap.sh"
WATCH_PID=""

cleanup () {
    [ ! -z "${WATCH_PID}" ] && kill -TERM "${WATCH_PID}"
    exit
}

watch -n "${DELAY}" "${CPU_LOAD_SNAP}" "${EVENT}" "${FILE}" &
WATCH_PID=$!

echo $WATCH_PID > "${PID_FILE}" 

trap cleanup INT
trap cleanup TERM

watch -n ${DELAY} ${CPU_LOAD_SNAP} ${EVENT} ${FILE}