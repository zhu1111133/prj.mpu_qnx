#!/bin/bash

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PATH=$PATH:$SCRIPT_DIR/bin

OUTPUT_DIR=$SCRIPT_DIR/output
JPU_OUTPUT_FILE=$OUTPUT_DIR/jpu_load
JPU_LOG_FILE="/sys/kernel/debug/jpu/loading"
VPU_OUTPUT_FILE=$OUTPUT_DIR/vpu_load
VPU_LOG_FILE="/sys/kernel/debug/vpu/loading"


function get_jpu_load () {
    echo -n "$(date): " >> $JPU_OUTPUT_FILE
    echo -n "jpu load: " >> $JPU_OUTPUT_FILE
    head -c 10 $JPU_LOG_FILE | strings -n 1 >> $JPU_OUTPUT_FILE
}

function get_vpu_load () {
    echo -n "$(date): " >> $VPU_OUTPUT_FILE
    echo -n "vpu load: " >> $VPU_OUTPUT_FILE
    head -c 10 $VPU_LOG_FILE | strings -n 1  >> $VPU_OUTPUT_FILE
}

function get_codec_load () {
    mkdir -p $OUTPUT_DIR
    touch $JPU_OUTPUT_FILE $VPU_OUTPUT_FILE

    truncate -s 0 $JPU_OUTPUT_FILE
    truncate -s 0 $VPU_OUTPUT_FILE
    while true; do
        if ! ps | grep multimedia_test | grep -v grep > /dev/null; then
            break
        fi
        get_jpu_load
        get_vpu_load
        sleep 1
    done
}

function kill_benchmark () {
    pidin | grep multimedia_test | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done
}

while getopts "se" opt; do
    case $opt in
        s)
            get_codec_load
            ;;
        e)
            kill_benchmark
            ;;
        \?)
            exit 1
            ;;
    esac
done
