#!/bin/bash
#
# Verify stability
# Author: kun.xu
# License: None
# Copyright: None
source common_log.sh

cp ./hbmemStrTest ./pid_alloc
cp ./hbmemStrTest ./pid_share
cp ./hbmemStrTest ./pid_queue
cp ./hbmemStrTest ./pid_pool
cp ./hbmemStrTest ./pid_share_pool
chmod +x pid_*
rm *.log fifo_*
killall pid_alloc
killall pid_share
killall pid_queue
killall pid_pool
killall pid_share_pool

break_kill=0
loop_time=$1

function kill_process(){
    while true
    do
        pid=$(ps | grep 'pid_' | grep -v grep | wc -l)
        if [[ "${pid}x" == "0x" ]];then
            break;
        fi
        if [[ $break_kill -gt 1000 ]];then
            test_err "process abnormal, please check process, FAIL!!!"
        fi
        sleep 1
        let break_kill++
    done
}

for i in $(seq 1 $loop_time);do
    test_info "this is $i loop !!!"
    ./pid_alloc --gtest_filter=ClassHbmemRandomKillTest.alloc_whole_process -a 1000 -b com  > pid_alloc_0.log &
    ./pid_alloc --gtest_filter=ClassHbmemRandomKillTest.alloc_whole_process -a 1000 -b graph > pid_alloc_1.log &
    ./pid_share_pool --gtest_filter=ClassHbmemRandomKillTest.share_pool_whole_process -a 1000 > pid_share_pool.log &
    ./pid_pool --gtest_filter=ClassHbmemRandomKillTest.pool_whole_process -a 1000 > pid_pool.log &
    ./pid_queue --gtest_filter=ClassHbmemRandomKillTest.queue_whole_process -a 1000 -b com > pid_queue_0.log &
    ./pid_queue --gtest_filter=ClassHbmemRandomKillTest.queue_whole_process -a 1000 -b graph > pid_queue_1.log &
    ./test_com_pid_share.sh 0 > test_com_pid_share_0.log
    kill_process
    ./test_com_pid_share.sh 1 > test_com_pid_share_1.log
    kill_process
    ./test_com_pid_share.sh 2 > test_com_pid_share_2.log
    kill_process
    ./test_com_pid_share.sh 3 > test_com_pid_share_3.log
    kill_process
    ./test_com_pid_share.sh 4 > test_com_pid_share_4.log
    kill_process
    ./test_com_pid_share.sh 5 > test_com_pid_share_5.log
    kill_process
    ./test_com_pid_share.sh 6 > test_com_pid_share_6.log
    kill_process
    ls *.log > log.txt
    for i in $(cat log.txt);do
        result=`egrep "fail|error|timeout" $i`
        if [[ "${result}x" == "x" ]];then
            test_info "$i check PASS!!!"
        else
            test_err "$i check FAIL!!!"
            exit 1
        fi
    done;
    rm *.log fifo_*
done
