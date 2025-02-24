#!/bin/bash
#
# Verify stability random kill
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

#random kill time
time_rnd=$1
time_max=300
times_op=0

function check_log(){
    if [ "$1" == "x" ];then
        test_info "======= $2 check ---- PASS ======"
    else
        test_err "******* $2 check ---- FAIL *******"
		while [[ true ]]; do
			test_err "$2 check failed while "
			sleep 2
		done
    fi
}

function kill_ps(){
	ps_name=$1
	sleep 0.1
	ps_name_exit=`ps | grep $ps_name| grep -v grep |awk '{print $1}'`
	if [[ "${ps_name_exit}x" == "x" ]];then
		return 1
	else
		kill -9 `ps | grep $ps_name| grep -v grep |awk '{print $1}'`
		while [[ 1 ]]; do
			sleep 0.1
			ps_name_exit=`ps | grep $ps_name| grep -v grep |awk '{print $1}'`
			if [[ "${ps_name_exit}x" == "x" ]];then
				return 0
			else
				kill -9 `ps | grep $ps_name| grep -v grep |awk '{print $1}'`
			fi
		done
		return 0
	fi
}

if [[ "${time_rnd}x" == "x" ]]; then
	time_max=300
else
	time_max=$time_rnd
fi

./pid_alloc --gtest_filter=ClassHbmemRandomKillTest.alloc_whole_process -a 10000 -b com  > pid_alloc_0.log &
./pid_alloc --gtest_filter=ClassHbmemRandomKillTest.alloc_whole_process -a 10000 -b graph > pid_alloc_1.log &
./pid_share_pool --gtest_filter=ClassHbmemRandomKillTest.share_pool_whole_process -a 1000 > pid_share_pool.log &
./pid_pool --gtest_filter=ClassHbmemRandomKillTest.pool_whole_process -a 1000 > pid_pool.log &
./pid_queue --gtest_filter=ClassHbmemRandomKillTest.queue_whole_process -a 1000 -b com > pid_queue_0.log &
./pid_queue --gtest_filter=ClassHbmemRandomKillTest.queue_whole_process -a 1000 -b graph > pid_queue_1.log &
./test_com_pid_share.sh $time_max >> test_com_pid_share.log &
if [[ $# -lt 2 ]];then
    loop_num=500
else
    loop_num=$2
fi
m_i=0
while true; do
    rnd=$((RANDOM%$time_max+1))
    test_info "sleep $rnd to kill then check mem "
    sleep $rnd
    test_info " [$(date +%F) : $(date +%H:%M:%S.%N)] kill all test "
    kill_ps pid_alloc
    kill_ps pid_share_pool
    kill_ps pid_pool
    kill_ps pid_queue
    kill_ps test_com_pid_share.sh
    kill_ps pid_share

    result=$(cat pid_alloc_0.log | grep -iE "fail|error|timeout")
    check_log x$result "pid_alloc_0.log"

    result=$(cat pid_alloc_1.log | grep -iE "fail|error|timeout")
    check_log x$result "pid_alloc_1.log"

    result=$(cat pid_share_pool.log | grep -iE "fail|error|timeout")
    check_log x$result "pid_share_pool.log"

    result=$(cat pid_pool.log | grep -iE "fail|error|timeout")
    check_log x$result "pid_pool.log"

    result=$(cat pid_queue_0.log | grep -iE "fail|error|timeout")
    check_log x$result "pid_queue_0.log"

    result=$(cat pid_queue_1.log | grep -iE "fail|error|timeout")
    check_log x$result "pid_queue_1.log"

    result=$(cat test_com_pid_share.log | grep -iE "fail|error|timeout")
    check_log x$result "test_com_pid_share.log"
    let m_i++
    if [[ $m_i -gt $loop_num ]];then
        test_info "function rand kill exit"
    fi

    test_info " [$(date +%F) : $(date +%H:%M:%S.%N)] kill all test "s
    ./pid_alloc --gtest_filter=ClassHbmemRandomKillTest.alloc_whole_process -a 10000 -b com  >> pid_alloc_0.log &
    ./pid_alloc --gtest_filter=ClassHbmemRandomKillTest.alloc_whole_process -a 10000 -b graph >> pid_alloc_1.log &
    ./pid_share_pool --gtest_filter=ClassHbmemRandomKillTest.share_pool_whole_process -a 1000 >> pid_share_pool.log &
    ./pid_pool --gtest_filter=ClassHbmemRandomKillTest.pool_whole_process -a 1000 >> pid_pool.log &
    ./pid_queue --gtest_filter=ClassHbmemRandomKillTest.queue_whole_process -a 1000 -b com >> pid_queue_0.log &
    ./pid_queue --gtest_filter=ClassHbmemRandomKillTest.queue_whole_process -a 1000 -b graph >> pid_queue_1.log &
    ./test_com_pid_share.sh $time_max >> test_com_pid_share.log &
done
