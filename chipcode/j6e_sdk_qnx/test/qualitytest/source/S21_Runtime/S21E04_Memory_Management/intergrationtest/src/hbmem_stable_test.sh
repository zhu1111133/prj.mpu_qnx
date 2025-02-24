#!/bin/sh

#帮助信息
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
	echo "		{time}: input the stability test time(s)"
	echo "parameter3:"
	echo "		thread_alloc: test for mutli thread alloc"
	echo "		process_alloc: test for mutli process alloc"
	echo "		thread_import: test for mutli thread import"
	echo "		process_import: test for mutli process import"
	echo "parameter4:"
	echo "		{num}: thread or process number"
	exit 0
fi

#实际命令处理
case_type=$1
case_time=$2
process_type=$3
process_num=$4

COMMON_DIR=/app/testcase/S21_Runtime/S21E04_Memory_Management/bin/
SH_DIR=/app/testcase/S21_Runtime/S21E04_Memory_Management/testsuite/

killall hbmemTest
rm -rf fifo_*

sleep 1

#根据case类型判断
if [[ $case_type == "common" ]]; then
	#判断是线程还是进程case
	#common buffer多线程alloc 长稳测试
	if [[ $process_type == "thread_alloc" ]]; then
		echo "start thread alloc test for common buffer, thread num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_alloc_com_buf_long_stable_multi_thread

	#common buffer多进程alloc 长稳测试
	elif [[ $process_type == "process_alloc" ]]; then
		echo "start process alloc test for common buffer, process num $process_num, test time $case_time"
		for i in $(seq 1 $(($process_num))); do
			${COMMON_DIR}hbmemTest --test_time=$case_time --gtest_filter=MemStableTest.test_hb_mem_alloc_com_buf_long_stable_multi_process &
		done

	#common buffer多线程import 长稳测试
	elif [[ $process_type == "thread_import" ]]; then
		echo "start thread import test for common buffer, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_import_com_buf_long_stable_multi_thread

	#common buffer多进程import 长稳测试
	elif [[ $process_type == "process_import" ]]; then
		echo "start process import test for common buffer, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --process=0 --gtest_filter=MemStableTest.test_hb_mem_import_com_buf_long_stable_multi_process &
		#sleep 1
		#进程从2号开始
		for i in $(seq 2 $(($process_num))); do
			sleep 1
			${COMMON_DIR}hbmemTest --test_time=$case_time --process=$i --gtest_filter=MemStableTest.test_hb_mem_import_com_buf_long_stable_multi_process &
		done

	else
		echo "Please check the paramter3, whether in \"thread_alloc, process_alloc, thread_import, process_import\""
		exit 1
	fi

elif [[ $case_type == "graphic" ]]; then
	#graphic buffer多线程alloc 长稳测试
	if [[ $process_type == "thread_alloc" ]]; then
		echo "start thread alloc test for graphic buffer, thread num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_alloc_graph_buf_long_stable_multi_thread

	#graphic buffer多进程alloc 长稳测试
	elif [[ $process_type == "process_alloc" ]]; then
		echo "start process alloc test for graphic buffer, process num $process_num, test time $case_time"
		for i in $(seq 1 $(($process_num))); do
			${COMMON_DIR}hbmemTest --test_time=$case_time --gtest_filter=MemStableTest.test_hb_mem_alloc_graph_buf_long_stable_multi_process &
		done

	#graphic buffer多线程import 长稳测试
	elif [[ $process_type == "thread_import" ]]; then
		echo "start thread import test for graphic buffer, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_import_graph_buf_long_stable_multi_thread

	#graphic buffer多进程import 长稳测试
	elif [[ $process_type == "process_import" ]]; then
		echo "start process import test for graphic buffer, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --process=0 --gtest_filter=MemStableTest.test_hb_mem_import_graph_buf_long_stable_multi_process &
		#sleep 1
		#进程从2号开始
		for i in $(seq 2 $(($process_num))); do
			sleep 1
			${COMMON_DIR}hbmemTest --test_time=$case_time --process=$i --gtest_filter=MemStableTest.test_hb_mem_import_graph_buf_long_stable_multi_process &
		done
	else
		echo "Please check the paramter3, whether in \"thread_alloc, process_alloc, thread_import, process_import\""
		exit 1
	fi

elif [[ $case_type == "pool" ]]; then
	#memory pool多线程alloc 长稳测试
	if [[ $process_type == "thread_alloc" ]]; then
		echo "start thread alloc test for memory pool, thread num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_alloc_pool_buf_long_stable_multi_thread

	#memory pool多进程alloc 长稳测试
	elif [[ $process_type == "process_alloc" ]]; then
		echo "start process alloc test for memory pool, process num $process_num, test time $case_time"
		for i in $(seq 1 $(($process_num))); do
			${COMMON_DIR}hbmemTest --test_time=$case_time --gtest_filter=MemStableTest.test_hb_mem_alloc_pool_buf_long_stable_multi_process &
		done

	elif [[ $process_type == "thread_import" ]]; then
		echo "pool don't support import"

	elif [[ $process_type == "process_import" ]]; then
		echo "pool don't support import"

	else
		echo "Please check the paramter3, whether in \"thread_alloc, process_alloc\""
		exit 1
	fi

elif [[ $case_type == "share_pool" ]]; then
	#share memory pool多线程alloc 长稳测试
	if [[ $process_type == "thread_alloc" ]]; then
		echo "start thread alloc test for share memory pool, thread num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_alloc_share_pool_buf_long_stable_multi_thread

	#share memory pool多进程alloc 长稳测试
	elif [[ $process_type == "process_alloc" ]]; then
		echo "start process alloc test for share memory pool, process num $process_num, test time $case_time"
		for i in $(seq 1 $(($process_num))); do
			${COMMON_DIR}hbmemTest --test_time=$case_time --gtest_filter=MemStableTest.test_hb_mem_alloc_share_pool_buf_long_stable_multi_process &
			${COMMON_DIR}hbmemTest --test_time=$case_time --gtest_filter=MemStableTest.test_hb_mem_alloc_share_pool_buf_long_stable_multi_process_2 &
		done

	#share memory pool多线程import 长稳测试
	elif [[ $process_type == "thread_import" ]]; then
		echo "start thread import test for share memory pool, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_import_share_pool_buf_long_stable_multi_thread

	#share memory pool多进程import 长稳测试
	elif [[ $process_type == "process_import" ]]; then
		echo "start process import test for share memory pool, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --process=0 --gtest_filter=MemStableTest.test_hb_mem_import_share_pool_buf_long_stable_multi_process &
		#sleep 1
		#进程从2号开始
		for i in $(seq 2 $(($process_num))); do
			sleep 1
			${COMMON_DIR}hbmemTest --test_time=$case_time --process=$i --gtest_filter=MemStableTest.test_hb_mem_import_share_pool_buf_long_stable_multi_process &
		done
	else
		echo "Please check the paramter3, whether in \"thread_alloc, process_alloc, thread_import, process_import\""
	fi
elif [[ $case_type == "graphic_group" ]]; then
	#graphic_group多线程alloc 长稳测试
	if [[ $process_type == "thread_alloc" ]]; then
		echo "start thread alloc test for graphic_group, thread num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_alloc_graph_buf_group_long_stable_multi_thread

	#graphic_group多进程alloc 长稳测试
	elif [[ $process_type == "process_alloc" ]]; then
		echo "start process alloc test for graphic_group, process num $process_num, test time $case_time"
		for i in $(seq 1 $(($process_num))); do
			${COMMON_DIR}hbmemTest --test_time=$case_time --gtest_filter=MemStableTest.test_hb_mem_alloc_graph_buf_group_long_stable_multi_process &
		done

	#graphic_group多线程import 长稳测试
	elif [[ $process_type == "thread_import" ]]; then
		echo "start thread import test for graphic_group, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_import_graph_buf_group_long_stable_multi_thread

	#graphic_group多进程import 长稳测试
	elif [[ $process_type == "process_import" ]]; then
		echo "start process import test for graphic_group, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --process=0 --gtest_filter=MemStableTest.test_hb_mem_import_graph_buf_group_long_stable_multi_process &
		#sleep 1
		#进程从2号开始
		for i in $(seq 2 $(($process_num))); do
			sleep 1
			${COMMON_DIR}hbmemTest --test_time=$case_time --process=$i --gtest_filter=MemStableTest.test_hb_mem_import_graph_buf_group_long_stable_multi_process &
		done
	else
		echo "Please check the paramter3, whether in \"thread_alloc, process_alloc, thread_import, process_import\""
	fi
elif [[ $case_type == "all" ]]; then
	#all type多线程alloc 长稳测试
	if [[ $process_type == "thread_alloc" ]]; then
		echo "start thread alloc test for common buffer, thread num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_alloc_com_buf_long_stable_multi_thread &
		echo "start thread alloc test for graphic buffer, thread num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_alloc_graph_buf_long_stable_multi_thread &
		echo "start thread alloc test for memory pool, thread num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_alloc_pool_buf_long_stable_multi_thread &
		echo "start thread alloc test for share memory pool, thread num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_alloc_share_pool_buf_long_stable_multi_thread &
		echo "start thread alloc test for graphic group, thread num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_alloc_graph_buf_group_long_stable_multi_thread &

	#all type多进程alloc 长稳测试
	elif [[ $process_type == "process_alloc" ]]; then
		echo "start process alloc test for common buffer, process num $process_num, test time $case_time"
		for i in $(seq 1 $(($process_num))); do
			${COMMON_DIR}hbmemTest --test_time=$case_time --gtest_filter=MemStableTest.test_hb_mem_alloc_com_buf_long_stable_multi_process &
		done

		echo "start process alloc test for graphic buffer, process num $process_num, test time $case_time"
		for i in $(seq 1 $(($process_num))); do
			${COMMON_DIR}hbmemTest --test_time=$case_time --gtest_filter=MemStableTest.test_hb_mem_alloc_graph_buf_long_stable_multi_process &
		done

		echo "start process alloc test for memory pool, process num $process_num, test time $case_time"
		for i in $(seq 1 $(($process_num))); do
			${COMMON_DIR}hbmemTest --test_time=$case_time --gtest_filter=MemStableTest.test_hb_mem_alloc_pool_buf_long_stable_multi_process &
		done

		echo "start process alloc test for share memory pool, process num $process_num, test time $case_time"
		for i in $(seq 1 $(($process_num))); do
			${COMMON_DIR}hbmemTest --test_time=$case_time --gtest_filter=MemStableTest.test_hb_mem_alloc_share_pool_buf_long_stable_multi_process &
		done

		echo "start process alloc test for graphic group, process num $process_num, test time $case_time"
		for i in $(seq 1 $(($process_num))); do
			${COMMON_DIR}hbmemTest --test_time=$case_time --gtest_filter=MemStableTest.test_hb_mem_alloc_graph_buf_group_long_stable_multi_process &
		done

	#all type多线程import 长稳测试
	elif [[ $process_type == "thread_import" ]]; then
		echo "start thread import test for common buffer, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_import_com_buf_long_stable_multi_thread &

		echo "start thread import test for graphic buffer, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_import_graph_buf_long_stable_multi_thread &

		echo "start thread import test for share memory pool, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_import_share_pool_buf_long_stable_multi_thread &

		echo "start thread import test for graphic group, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --gtest_filter=MemStableTest.test_hb_mem_import_graph_buf_group_long_stable_multi_thread &

	#all type多进程import 长稳测试
	elif [[ $process_type == "process_import" ]]; then
		echo "start process import test for common buffer, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --process=0 --gtest_filter=MemStableTest.test_hb_mem_import_com_buf_long_stable_multi_process &
		#sleep 1
		#进程从2号开始
		for i in $(seq 2 $(($process_num))); do
			sleep 1
			${COMMON_DIR}hbmemTest --test_time=$case_time --process=$i --gtest_filter=MemStableTest.test_hb_mem_import_com_buf_long_stable_multi_process &
		done

		echo "start process import test for graphic buffer, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --process=0 --gtest_filter=MemStableTest.test_hb_mem_import_graph_buf_long_stable_multi_process &
		#sleep 1
		#进程从2号开始
		for i in $(seq 2 $(($process_num))); do
			sleep 1
			${COMMON_DIR}hbmemTest --test_time=$case_time --process=$i --gtest_filter=MemStableTest.test_hb_mem_import_graph_buf_long_stable_multi_process &
		done

		echo "start process import test for share memory pool, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --process=0 --gtest_filter=MemStableTest.test_hb_mem_import_share_pool_buf_long_stable_multi_process &
		#sleep 1
		#进程从2号开始
		for i in $(seq 2 $(($process_num))); do
			sleep 1
			${COMMON_DIR}hbmemTest --test_time=$case_time --process=$i --gtest_filter=MemStableTest.test_hb_mem_import_share_pool_buf_long_stable_multi_process &
		done

		echo "start process import test for graphic group, process num $process_num, test time $case_time"
		${COMMON_DIR}hbmemTest --test_time=$case_time --test_thread=$process_num --process=0 --gtest_filter=MemStableTest.test_hb_mem_import_graph_buf_group_long_stable_multi_process &
		#sleep 1
		#进程从2号开始
		for i in $(seq 2 $(($process_num))); do
			sleep 1
			${COMMON_DIR}hbmemTest --test_time=$case_time --process=$i --gtest_filter=MemStableTest.test_hb_mem_import_graph_buf_group_long_stable_multi_process &
		done

	else
		echo "Please check the paramter3, whether in \"thread_alloc, process_alloc, thread_import, process_import\""
		exit 1
	fi
else
	echo "Error type, please check the parameter whether in \"common, graphic, pool, share pool, graphic group\""
	exit 1
fi

#因为测试进程是后台进程，脚本启动后台进程之后会删除对应的fifo文件，所以先要脚本睡眠一段时间，确保fifo中的数据已经被读取
sleep $case_time
rm -rf fifo_*
sync
