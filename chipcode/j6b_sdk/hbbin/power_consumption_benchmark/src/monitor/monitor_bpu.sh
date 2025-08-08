#!/bin/bash

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PATH=$PATH:$SCRIPT_DIR/bin

OUTPUT_DIR=$SCRIPT_DIR/output
OUTPUT_FILE=$OUTPUT_DIR/bpu_load
LOG_FILE="/sys/devices/system/bpu/ratio"

function get_bpu_load () {
    mkdir -p $OUTPUT_DIR
    touch $OUTPUT_FILE
    truncate -s 0 $OUTPUT_FILE

    while true; do
        if ! ps | grep bpu_os_test | grep -v grep > /dev/null; then
            break
        fi
        echo -n "$(date): " >> $OUTPUT_FILE
        echo -n "bpu load: " >> $OUTPUT_FILE
        cat $LOG_FILE >> $OUTPUT_FILE
        sleep 1
    done
}

function kill_benchmark () {
    pidin | grep bpu_os_test | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done
}

while getopts "se" opt; do
    case $opt in
        s)
            get_bpu_load
            ;;
        e)
            kill_benchmark
            ;;
        \?)
            exit 1
            ;;
    esac
done
