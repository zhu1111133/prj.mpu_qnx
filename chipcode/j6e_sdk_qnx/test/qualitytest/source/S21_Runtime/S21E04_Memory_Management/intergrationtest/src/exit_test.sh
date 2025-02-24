#!/bin/bash

if [[ $1 == "-h" ]] || [[ $1 == "--help" ]]; then
	#输出help内容
	echo "parameter1:"
	echo "		common: test for common buffer"
	echo "		graphic: test for graphic buffer"
	echo "		pool:test for memory pool"
	echo "		share_pool: test for share memory pool"
	echo "		graphic_group: test for graphic buffer group"
	echo "		all: test for all type"
	echo "parameter2:"
	echo "		{num}: Exit test total runtime"
	echo "parameter3:"
	echo "		thread_alloc: test for mutli thread alloc"
	echo "		process_alloc: test for mutli process alloc"
	echo "		thread_import: test for mutli thread import"
	echo "		process_import: test for mutli process import"
	echo "parameter4:"
	echo "		{num}: thread or process number"
	exit 0
fi

case_type=$1
runtime=$2
process_type=$3
process_num=$4
killall hbmemTest
COMMON_DIR=/app/testcase/S21_Runtime/S21E04_Memory_Management/bin/
SH_DIR=/app/testcase/S21_Runtime/S21E04_Memory_Management/testsuite/

function heaps_cat()
{
	cat_result=$(cat /sys/kernel/debug/ion/heaps/$1 | grep $2 | wc -l)
	echo $cat_result
}

function check_process()
{
	while [[ true ]]; do
		ps_hbmem=`ps | grep hbmemTest | grep -v grep `
		if [[ "${ps_hbmem}x" == "x" ]]; then
			break
		fi
		sleep 2
		echo "shell $1 Program running is not finished"
	done
}

function check_heap()
{
	ion_cma_0=$(heaps_cat ion_cma hbmemTest)
	carveout_0=$(heaps_cat carveout hbmemTest)
	cma_reserved_0=$(heaps_cat cma_reserved hbmemTest)
	if [[ $ion_cma_0 -ne 0 || $carveout_0 -ne 0 || $cma_reserved_0 -ne 0 ]]; then
		cat /sys/kernel/debug/ion/heaps/ion_cma | grep hbmemTest
		cat /sys/kernel/debug/ion/heaps/carveout | grep hbmemTest
		cat /sys/kernel/debug/ion/heaps/cma_reserved | grep hbmemTest
		echo "heaps is reduce, Failed"
		exit 1
	else
		echo "heaps is same , SUCCESS"
	fi
}

start_time=$(date +%s)
while true; do
	num=$(date +%s%N)
	random_wait_time=$((num % 10 + 3))
	echo "sleep time $i(s) = $random_wait_time"

	if [[ $process_type == "process_import" ]];then
		if [[ $case_type == "common" ]]; then
			echo "start process import exit test for common buffer, process num $process_num, test time $random_wait_time"
			${COMMON_DIR}hbmemTest --test_time=86400  --test_thread=$process_num --process=0 --gtest_filter=MemExitTest.test_hb_mem_import_com_buf_exit_multi_process &
			#sleep 1
			#进程从2号开始
			for i in $(seq 2 $(($process_num))); do
				sleep 1
				${COMMON_DIR}hbmemTest --test_time=86400  --process=$i --gtest_filter=MemExitTest.test_hb_mem_import_com_buf_exit_multi_process &
			done
		elif [[ $case_type == "graphic" ]]; then
			echo "start process import exit test for graphic buffer, process num $process_num, test time $random_wait_time"
			${COMMON_DIR}hbmemTest --test_time=86400  --test_thread=$process_num --process=0 --gtest_filter=MemExitTest.test_hb_mem_import_graph_buf_exit_multi_process &
			#sleep 1
			#进程从2号开始
			for i in $(seq 2 $(($process_num))); do
				sleep 1
				${COMMON_DIR}hbmemTest --test_time=86400  --process=$i --gtest_filter=MemExitTest.test_hb_mem_import_graph_buf_exit_multi_process &
			done
		elif [[ $case_type == "pool" ]]; then
			echo "pool don't support import"
		elif [[ $case_type == "share_pool" ]]; then
			echo "start process import exit test for share memory pool, process num $process_num, test time $random_wait_time"
			${COMMON_DIR}hbmemTest --test_time=86400  --test_thread=$process_num --process=0 --gtest_filter=MemExitTest.test_hb_mem_import_share_pool_buf_exit_multi_process &
			#sleep 1
			#进程从2号开始
			for i in $(seq 2 $(($process_num))); do
				sleep 1
				${COMMON_DIR}hbmemTest --test_time=86400  --process=$i --gtest_filter=MemExitTest.test_hb_mem_import_share_pool_buf_exit_multi_process &
			done
		elif [[ $case_type == "graphic_group" ]]; then
			echo "start process import exit test for graphic_group, process num $process_num, test time $random_wait_time"
			${COMMON_DIR}hbmemTest --test_time=86400  --test_thread=$process_num --process=0 --gtest_filter=MemExitTest.test_hb_mem_import_graph_buf_group_exit_multi_process &
			#sleep 1
			#进程从2号开始
			for i in $(seq 2 $(($process_num))); do
				sleep 1
				${COMMON_DIR}hbmemTest --test_time=86400 --process=$i --gtest_filter=MemExitTest.test_hb_mem_import_graph_buf_group_exit_multi_process &
			done
		else
			echo "Error type, please check the parameter whether in \"common, graphic, pool, share pool, graphic group\""
			exit 1
		fi
	else
		$SH_DIR/hbmem_stable_test.sh $case_type 86400 $process_type $process_num &
	fi
	sleep $random_wait_time
	killall hbmemTest
	sleep 2
	check_heap
	current_time=$(date +%s)
	elapsed_time=$((current_time - start_time))
	if [ $elapsed_time -ge $runtime ]; then
		break
	fi
done