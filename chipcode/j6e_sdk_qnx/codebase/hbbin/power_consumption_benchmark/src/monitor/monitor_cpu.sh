#!/bin/bash

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PATH=$PATH:$SCRIPT_DIR/bin

OUTPUT_DIR=$SCRIPT_DIR/output
OUTPUT_FILE=$OUTPUT_DIR/cpu_load
TMP_FILE=$OUTPUT_DIR/tmp_file

function get_cpu_load () {
    mkdir -p $OUTPUT_DIR
    touch $OUTPUT_FILE
    truncate -s 0 $OUTPUT_FILE

    while true; do
        echo -n "$(date): " >> $OUTPUT_FILE
        echo -n "cpu load: " >> $OUTPUT_FILE
        top -i 1 > $TMP_FILE
        while true; do
            load=$(cat $TMP_FILE | grep "CPU states:" | awk -F 'CPU states: ' '{print $2}' | awk '{print $1}')
            if [ x"$load" != x"" ]; then
                echo "$load" >> $OUTPUT_FILE
                break
            fi
            sleep 1
        done
        echo "" >> $OUTPUT_FILE
        sleep 1
    done
}

function kill_benchmark () {
    pidin | grep cpuloadgen | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done
}

while getopts "se" opt; do
    case $opt in
        s)
            get_cpu_load
            ;;
        e)
            kill_benchmark
            ;;
        \?)
            exit 1
            ;;
    esac
done
