#!/bin/sh

#echo 4 4 1 6 >/proc/sys/kernel/printk
#export LOGLEVEL=14

COMMON_DIR=/app/testcase/S21_Runtime/S21E04_Memory_Management/bin/
SH_DIR=/app/testcase/S21_Runtime/S21E04_Memory_Management/testsuite/

if [[ "$1" = "MemApiTest" ]];then
echo "Run $1"
${COMMON_DIR}hbmemTest  --gtest_filter=MemApiTest.*
elif [[ "$1" = "MemDeathTest" ]];then
echo "Run $1"
${COMMON_DIR}hbmemTest  --gtest_filter=MemDeathTest.*
elif [[ "$1" = "MemFunctionTest" ]];then
echo "Run $1"
${COMMON_DIR}hbmemTest  --gtest_filter=MemFunctionTest.*
elif [[ "$1" = "MemLoopTest" ]];then
echo "Run $1"
${COMMON_DIR}hbmemTest  --gtest_filter=MemLoopTest.*
elif [[ "$1" = "MemPerformanceTest" ]];then
echo "Run $1"
${COMMON_DIR}hbmemTest  --gtest_filter=MemPerformanceTest.*
elif [[ "$1" = "MemRangeTest" ]];then
echo "Run $1"
${COMMON_DIR}hbmemTest  --gtest_filter=Range*
${COMMON_DIR}hbmemTest  --gtest_filter=TestBisValuesCombine*
elif [[ "$1" = "MemScenarioTest" ]];then
echo "Run $1"
${COMMON_DIR}hbmemTest  --gtest_filter=MemScenarioTest.*
elif [[ "$1" = "MemExitTest" ]];then
echo "Run $1"
${SH_DIR}/exit_test.sh 1
elif [[ "$1" = "MemStableTest" ]];then
echo "Run $1"
${SH_DIR}/hbmem_stable_test.sh all 86400 thread_alloc 10
${SH_DIR}/hbmem_stable_test.sh all 86400 process_alloc 10
${SH_DIR}/hbmem_stable_test.sh all 86400 thread_import 10
${SH_DIR}/hbmem_stable_test.sh all 86400 process_import 10
else
echo "Run All"
${COMMON_DIR}hbmemTest  --gtest_filter=MemApiTest.*
${COMMON_DIR}hbmemTest  --gtest_filter=MemDeathTest.*
${COMMON_DIR}hbmemTest  --gtest_filter=MemFunctionTest.*
${COMMON_DIR}hbmemTest  --gtest_filter=MemLoopTest.*
${COMMON_DIR}hbmemTest  --gtest_filter=MemPerformanceTest.*
${COMMON_DIR}hbmemTest  --gtest_filter=Range*
${COMMON_DIR}hbmemTest  --gtest_filter=TestBisValuesCombine*
${COMMON_DIR}hbmemTest  --gtest_filter=MemScenarioTest.*

${SH_DIR}exit_test.sh 1 common
${SH_DIR}exit_test.sh 1 graphic
${SH_DIR}exit_test.sh 1 pool
${SH_DIR}exit_test.sh 1 share_pool
${SH_DIR}exit_test.sh 1 graphic_group

${COMMON_DIR}hbmemApiTest --gtest_filter=TestHb* --buf_type=com
${COMMON_DIR}hbmemApiTest --gtest_filter=TestHb* --buf_type=graph
${COMMON_DIR}hbmemApiTest --gtest_filter=TestHb* --buf_type=share_pool
${COMMON_DIR}hbmemApiTest --gtest_filter=TestHb* --buf_type=pool
${COMMON_DIR}hbmemApiTest --gtest_filter=TestHb*

${COMMON_DIR}hbmemTest --test_time=10 --gtest_filter=MemStableTest.test_hb_mem_alloc_com_buf_long_stable_multi_thread
${COMMON_DIR}hbmemTest --test_time=10 --gtest_filter=MemStableTest.test_hb_mem_alloc_graph_buf_long_stable_multi_thread
${COMMON_DIR}hbmemTest --test_time=20 --gtest_filter=MemStableTest.test_hb_mem_alloc_pool_buf_long_stable_multi_thread
${COMMON_DIR}hbmemTest --test_time=20 --gtest_filter=MemStableTest.test_hb_mem_alloc_share_pool_buf_long_stable_multi_thread

${SH_DIR}hbmem_stable_test.sh common 20 process_alloc 10
${SH_DIR}hbmem_stable_test.sh graphic 20 process_alloc 10
${SH_DIR}hbmem_stable_test.sh pool 20 process_alloc 10
${SH_DIR}hbmem_stable_test.sh share_pool 20 process_alloc 10
${SH_DIR}hbmem_stable_test.sh common 20 thread_import 10
${SH_DIR}hbmem_stable_test.sh graphic 20 thread_import 10
${SH_DIR}hbmem_stable_test.sh share_pool 20 thread_import 10
${SH_DIR}hbmem_stable_test.sh common 20 process_import 10
${SH_DIR}hbmem_stable_test.sh graphic 20 process_import 10
${SH_DIR}hbmem_stable_test.sh share_pool 20 process_import 10
${SH_DIR}hbmem_stable_test.sh all 20 thread_alloc 10
${SH_DIR}hbmem_stable_test.sh all 20 process_alloc 10
${SH_DIR}hbmem_stable_test.sh all 20 thread_import 10
${SH_DIR}hbmem_stable_test.sh all 20 process_import 10

fi

RunRet=$?

exit ${RunRet}

