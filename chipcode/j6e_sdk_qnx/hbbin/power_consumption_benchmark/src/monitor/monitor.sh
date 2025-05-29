#!/bin/bash

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PATH=$PATH:$SCRIPT_DIR/bin

cd $SCRIPT_DIR || exit 1

function usage () {
    echo -e "Usage: bash $0 [-m module|-e|-E module]
            -m module: monitor benchmark loading, support module: [all|bpu|codec|cpu|vdsp]
            -e: kill all benchmark and monitor
            -E module: kill module's monitor, support module: [all|bpu|codec|cpu|vdsp]"
}

function start_monitor_bpu () {
    sleep 1
    bash $SCRIPT_DIR/monitor_bpu.sh -s &
}

function start_monitor_codec () {
    sleep 1
    bash $SCRIPT_DIR/monitor_codec.sh -s &
}

function start_monitor_vdsp () {
    sleep 1
    bash $SCRIPT_DIR/monitor_vdsp.sh -s &
}

function start_monitor_all () {
    start_monitor_bpu
    start_monitor_codec
    start_monitor_vdsp
}

function kill_monitor_bpu () {
    pidin -p bash arg | grep monitor_bpu.sh | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done
}

function kill_monitor_codec () {
    pidin -p bash arg | grep monitor_codec.sh | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done
}

function kill_monitor_vdsp () {
    pidin -p bash arg | grep monitor_vdsp.sh | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done

    if [ "$(cat /sys/class/remoteproc/remoteproc1/state)" == 'running' ]; then
        echo 0 > /sys/class/misc/vdsp0/vdsp_ctrl/vdsp_loglevel
    fi
}

function kill_monitor_all () {
    kill_monitor_bpu
    kill_monitor_codec
    kill_monitor_vdsp
}

function kill_all () {
    kill_monitor_all
    bash monitor_bpu.sh -e
    bash monitor_codec.sh -e
    bash monitor_cpu.sh -e
    bash monitor_vdsp.sh -e
    bash monitor_gpu.sh -e
}

while getopts "m:eE:" opt; do
    case $opt in
        m)
            case $OPTARG in
            all)
                start_monitor_all
                ;;
            bpu)
                start_monitor_bpu
                ;;
            codec)
                start_monitor_codec
                ;;
            vdsp)
                start_monitor_vdsp
                ;;
            *)
                usage
                ;;
            esac
            ;;
        e)
            kill_all
            ;;
        E)
            case $OPTARG in
            all)
                kill_monitor_all
                ;;
            bpu)
                kill_monitor_bpu
                ;;
            codec)
                kill_monitor_codec
                ;;
            vdsp)
                kill_monitor_vdsp
                ;;
            *)
                usage
                ;;
            esac
            ;;
        \?)
            usage
            exit 1
            ;;
    esac
done
