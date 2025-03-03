#!/bin/sh
set -x

EVENT=${1:-noname_event}
DELAY=${2:-1}
FILE=${3:-/tmp/cpu_load.dat}
PID_FILE="/tmp/cpu_load.pid"



CPU_LOAD_SNAP="$(pwd)/cpu_load_snap.sh"
WATCH_PID=""

cleanup () {
    [ ! -z "${WATCH_PID}" ] && slay -s TERM "${WATCH_PID}"
    exit
}

WATCH_PID=$!

echo $WATCH_PID > "${PID_FILE}"

trap cleanup INT
trap cleanup TERM

while true; do
    "${CPU_LOAD_SNAP}" "${EVENT}" "${FILE}" &
    sleep $DELAY
done