#!/bin/bash
#
# Verify mulit process com_buf share
# Author: kun.xu
# License: None
# Copyright: None

case=$1
case_num=$((case%7))

rm fifo_*
killall pid_share

if [[ $case_num -eq 0 ]];then
    for i in $(seq 1 9);do
        ./pid_share --gtest_filter=ClassHbmemRandomKillTest.share_whole_process -b com -c $i &
    done
    ./pid_share --gtest_filter=ClassHbmemRandomKillTest.share_whole_process -b com -c 0 &
elif [[ $case_num -eq 1 ]];then
    for i in $(seq 1 9);do
        ./pid_share --gtest_filter=ClassHbmemRandomKillTest.share_whole_process -b graph -c $i &
    done
    ./pid_share --gtest_filter=ClassHbmemRandomKillTest.share_whole_process -b graph -c 0 &
elif [[ $case_num -eq 2 ]];then
    for i in $(seq 1 9);do
        ./pid_share --gtest_filter=ClassHbmemRandomKillTest.share_whole_process -b share_pool -c $i &
    done
    ./pid_share --gtest_filter=ClassHbmemRandomKillTest.share_whole_process -b share_pool -c 0 &
elif [[ $case_num -eq 3 ]];then
    for i in $(seq 1 9);do
        ./pid_share --gtest_filter=ClassHbmemRandomKillTest.hb_mem_performance_optimize_com_buf_multi_process -b com -c $i &
    done
    ./pid_share --gtest_filter=ClassHbmemRandomKillTest.hb_mem_performance_optimize_com_buf_multi_process -b com -c 0 &
elif [[ $case_num -eq 4 ]];then
    for i in $(seq 1 9);do
        ./pid_share --gtest_filter=ClassHbmemRandomKillTest.hb_mem_performance_optimize_com_buf_multi_process -b share_pool -c $i &
    done
    ./pid_share --gtest_filter=ClassHbmemRandomKillTest.hb_mem_performance_optimize_com_buf_multi_process -b share_pool -c 0 &
elif [[ $case_num -eq 5 ]];then
    for i in $(seq 1 9);do
        ./pid_share --gtest_filter=ClassHbmemRandomKillTest.hb_mem_performance_optimize_graph_buf_multi_process -b graph -c $i &
    done
    ./pid_share --gtest_filter=ClassHbmemRandomKillTest.hb_mem_performance_optimize_graph_buf_multi_process -b graph -c 0 &
elif [[ $case_num -eq 6 ]];then
    for i in $(seq 1 9);do
        ./pid_share --gtest_filter=ClassHbmemRandomKillTest.hb_mem_performance_optimize_graph_buf_group_multi_process -b graph_group -c $i &
    done
    ./pid_share --gtest_filter=ClassHbmemRandomKillTest.hb_mem_performance_optimize_graph_buf_group_multi_process -b graph_group -c 0 &
fi


