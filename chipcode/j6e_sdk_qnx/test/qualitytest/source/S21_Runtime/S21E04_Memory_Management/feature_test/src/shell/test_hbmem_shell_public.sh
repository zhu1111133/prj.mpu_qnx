#!/bin/sh
#
# Shell public function
# Author: kun.xu
# License: None
# Copyright: None

source common_log.sh

#######################################
# Check memory leak
# Testcase Number:
# Arguments:
#   pid
# Outputs:
#   None
#######################################
function check_mem_leak(){
    # heap_result_1=`cat /sys/kernel/debug/ion/heaps/ion_cma | grep $1`
    # heap_result_2=`cat /sys/kernel/debug/ion/heaps/carveout | grep $1`
    # heap_result_3=`cat /sys/kernel/debug/ion/heaps/custom | grep $1`
    # heap_result_4=`cat /sys/kernel/debug/ion/heaps/cma_reserved | grep $1`
    # if [[ "${heap_result_1}x" == "x" ]] && [[ "${heap_result_2}x" == "x" ]] && [[ "${heap_result_3}x" == "x" ]] && [[ "${heap_result_4}x" == "x" ]];then
    #     test_info "case is no memory leak, PASS"
    # else
    #     test_err "case have memory leak, FAIL"
    # fi
    heap_result=$(cat /sys/kernel/debug/ion/heaps/all_heap_info | grep $1)
    if [[ $? -eq 0 ]];then
        test_err "case have memory leak, FAIL"
    else
        test_pass "case is no memory leak, PASS"
    fi
}

#######################################
# clean test environment
# Testcase Number:
# Arguments:
#   None
# Outputs:
#   None
#######################################
function clean_evn(){
    rm fifo_*
    rm pid_*
    rm *.log
    pid=$(ps | grep hbmemOsTest | grep -v grep | wc -l)
    if [[ "${pid}x" != "0x" ]];then
        killall hbmemOsTest
    fi
    pid=$(ps | grep pid_0 | grep -v grep | wc -l)
    if [[ "${pid}x" != "0x" ]];then
        killall pid_0
    fi
    pid=$(ps | grep pid_1 | grep -v grep | wc -l)
    if [[ "${pid}x" != "0x" ]];then
        killall pid_1
    fi
}

#######################################
# Determine if the process has ended
# Testcase Number:
# Arguments:
#   pid
# Outputs:
#   None
#######################################
function check_process_has_ended(){
    if [[ -z "$1" ]];then
        while true
        do
            pid=$(ps | grep hbmemOsTest | grep -v grep | wc -l)
            if [[ "${pid}x" == "0x" ]];then
                break;
            fi
            sleep 1
        done
    else
        while true
        do
            pid=$(ps | grep $1 | grep -v grep | wc -l)
            if [[ "${pid}x" == "0x" ]];then
                break;
            fi
            sleep 1
        done
    fi
}
