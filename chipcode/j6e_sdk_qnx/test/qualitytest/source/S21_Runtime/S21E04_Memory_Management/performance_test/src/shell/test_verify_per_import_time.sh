#!/bin/bash
#
# Verify multi process import use time
# Author: kun.xu
# License:
# Copyright

source common_log.sh

chmod +x hbmemPerTest
rm fifo_*
killall hbmemPerTest

case_num=$1

if [[ $case_num == "test_40201" ]];then
    m_break=0
    ./hbmemPerTest --gtest_filter=ClassHbmemPerformanceTest.hb_mem_empty_load_multi_process_import -b 1 &
    ./hbmemPerTest --gtest_filter=ClassHbmemPerformanceTest.hb_mem_empty_load_multi_process_import -b 0
    while true
    do
        pid=$(ps | grep hbmemPerTest | grep -v grep | wc -l)
        if [[ "${pid}x" == "0x" ]];then
            break;
        fi
        sleep 1
        let m_break=m_break+1
        if [[ $m_break -gt 1000 ]];then
            test_err "test_40201 timeout exit, FAIL"
        fi
    done
fi

if [[ $case_num == "test_40243" ]];then
    m_break=0
    ./hbmemPerTest  --gtest_filter=ClassHbmemPerformanceTest.import_buf_group_empty_load_process -b 1 &
    ./hbmemPerTest  --gtest_filter=ClassHbmemPerformanceTest.import_buf_group_empty_load_process -b 0 &
    while true
    do
        pid=$(ps | grep hbmemPerTest | grep -v grep | wc -l)
        if [[ "${pid}x" == "0x" ]];then
            break;
        fi
        sleep 1
        let m_break=m_break+1
        if [[ $m_break -gt 1000 ]];then
            test_err "test_40201 timeout exit, FAIL"
        fi
    done
fi

