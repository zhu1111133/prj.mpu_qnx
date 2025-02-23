#!/bin/bash

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PATH=$PATH:$SCRIPT_DIR/bin

function kill_benchmark() {
    ps | grep screen | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done
    ps | grep gles2-gears | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done
}

while getopts "e" opt; do
    case $opt in
    e)
        kill_benchmark
        ;;
    \?)
        exit 1
        ;;
    esac
done
