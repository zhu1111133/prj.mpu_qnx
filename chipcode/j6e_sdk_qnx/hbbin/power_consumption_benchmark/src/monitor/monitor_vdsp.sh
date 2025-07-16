#!/bin/bash

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PATH=$PATH:$SCRIPT_DIR/bin

OUTPUT_DIR=$SCRIPT_DIR/output
OUTPUT_FILE=$OUTPUT_DIR/vdsp_load
VDSP_LOAD_FILE="/sys/class/misc/vdsp0/vdsp_ctrl/loading"

function get_vdsp_load () {
    mkdir -p $OUTPUT_DIR
    touch $OUTPUT_FILE
    truncate -s 0 $OUTPUT_FILE

    while true; do
        if [ "$(cat /sys/class/remoteproc/remoteproc1/state)" == 'running' ]; then
            sleep 3
            echo 1 > /sys/class/misc/vdsp0/vdsp_ctrl/vdsp_loglevel
            break
        fi
    done

    while true ; do
        if [ "$(cat /sys/class/remoteproc/remoteproc1/state)" == 'offline' ]; then
            break
        fi
        echo -n "$(date): " >> $OUTPUT_FILE
        echo -n "vdsp load: " >> $OUTPUT_FILE
        cat $VDSP_LOAD_FILE >> $OUTPUT_FILE
        echo "" >> $OUTPUT_FILE
        sleep 1
    done
}

function kill_benchmark () {
    echo 'stop' > /sys/class/remoteproc/remoteproc1/state
}

while getopts "se" opt; do
    case $opt in
        s)
            get_vdsp_load
            ;;
        e)
            kill_benchmark
            ;;
        \?)
            exit 1
            ;;
    esac
done
