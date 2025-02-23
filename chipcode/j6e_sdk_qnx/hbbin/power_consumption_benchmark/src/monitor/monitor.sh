#!/bin/bash

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PATH=$PATH:$SCRIPT_DIR/bin

cd $SCRIPT_DIR || exit 1

function usage () {
    echo -e "Usage: bash $0 [-s|-e|-E module]
            -s: monitor benchmark loading
            -e: kill all benchmark and monitor
            -E module: kill module's monitor, support module: [all|bpu|codec|cpu|ddr|temp|vdsp]"
}

function start_monitor_ddr () {
    sleep 1
    bash monitor_ddr.sh -s &
}

function start_monitor_temp () {
    sleep 1
    bash monitor_temp.sh -s &
}

function start_monitor () {
    start_monitor_ddr
    start_monitor_temp
}

function start_monitor_bpu () {
    sleep 1
    bash $SCRIPT_DIR/monitor_bpu.sh -s &
}

function start_monitor_codec () {
    sleep 1
    bash $SCRIPT_DIR/monitor_codec.sh -s &
}

function start_monitor_cpu () {
    sleep 1
    bash $SCRIPT_DIR/monitor_cpu.sh -s &
}

function start_monitor_vdsp () {
    sleep 1
    bash $SCRIPT_DIR/monitor_vdsp.sh -s &
}

function start_monitor_all () {
    start_monitor_ddr
    start_monitor_temp
    start_monitor_bpu
    start_monitor_codec
    start_monitor_cpu
    start_monitor_vdsp
}

function kill_monitor_bpu () {
    ps | grep monitor_bpu.sh | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done
}

function kill_monitor_codec () {
    ps | grep monitor_codec.sh | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done
}

function kill_monitor_cpu () {
    ps | grep monitor_cpu.sh | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done
}

function kill_monitor_ddr () {
    ps | grep monitor_ddr.sh | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done
    ps | grep hrut_ddr | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done
}

function kill_monitor_temp () {
    ps | grep monitor_temp.sh | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done
}

function kill_monitor_vdsp () {
    ps | grep monitor_vdsp.sh | grep -v grep | awk '{print $1}' |sort -u | while read pid; do
        kill -9 $pid
    done

    if [ "$(cat /sys/class/remoteproc/remoteproc1/state)" == 'running' ]; then
        echo 0 > /sys/class/misc/vdsp0/vdsp_ctrl/vdsp_loglevel
    fi
}

function kill_monitor_all () {
    kill_monitor_bpu
    kill_monitor_codec
    kill_monitor_cpu
    kill_monitor_ddr
    kill_monitor_temp
    kill_monitor_vdsp
}

function kill_all () {
    kill_monitor_all
    bash monitor_bpu.sh -e
    bash monitor_codec.sh -e
    bash monitor_cpu.sh -e
    bash monitor_vdsp.sh -e
    bash monitor_gpu.sh -e
    bash monitor_mdma.sh -e
}

while getopts "sm:eE:" opt; do
    case $opt in
        s)
            start_monitor
            ;;
        m)
            case $OPTARG in
            all)
                start_monitor_all
                ;;
            ddr)
                start_monitor_ddr
                ;;
            temp)
                start_monitor_temp
                ;;
            bpu)
                start_monitor_bpu
                ;;
            codec)
                start_monitor_codec
                ;;
            cpu)
                start_monitor_cpu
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
            cpu)
                kill_monitor_cpu
                ;;
            ddr)
                kill_monitor_ddr
                ;;
            temp)
                kill_monitor_temp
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
