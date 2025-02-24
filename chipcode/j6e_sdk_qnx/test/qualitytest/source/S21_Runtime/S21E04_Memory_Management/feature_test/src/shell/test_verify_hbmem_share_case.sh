#!/bin/bash
# Verify hbmem share case
# Author: kun.xu
# License:
# Copyright

source test_hbmem_shell_public.sh

case_num=$1

chmod +x hbmemOsTest
clean_evn

if [[ "$case_num" == "test_42001" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_get_share_cnt -b com -c $i -d 0 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_get_share_cnt -b com -c 0 -d 0
    check_process_has_ended
fi

if [[ "$case_num" == "test_42003" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_get_share_cnt -b com -c $i -d 1 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_get_share_cnt -b com -c 0 -d 1
    check_process_has_ended
fi

if [[ "$case_num" == "test_42005" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_get_share_cnt -b graph -c $i -d 0 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_get_share_cnt -b graph -c 0 -d 0
    check_process_has_ended
fi

if [[ "$case_num" == "test_42007" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_get_share_cnt -b graph -c $i -d 1 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_get_share_cnt -b graph -c 0 -d 1
    check_process_has_ended
fi

if [[ "$case_num" == "test_42009" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_get_share_cnt -b share_pool -c $i -d 0 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_get_share_cnt -b share_pool -c 0 -d 0
    check_process_has_ended
fi

if [[ "$case_num" == "test_42011" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_get_share_cnt -b share_pool -c $i -d 1 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_get_share_cnt -b share_pool -c 0 -d 1
    check_process_has_ended
fi

if [[ "$case_num" == "test_42021" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_wait_import_share_cnt -b share_pool -c $i -d 0 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_wait_import_share_cnt -b share_pool -c 0 -d 0
    check_process_has_ended
fi

if [[ "$case_num" == "test_42031" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_wait_import_share_cnt -b share_pool -c $i -d 1 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareWaitTest.verify_multi_process_wait_import_share_cnt -b share_pool -c 0 -d 1
    check_process_has_ended
fi

if [[ "$case_num" == "test_42038" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b com -c $i -d 0 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b com -c 0 -d 0
    check_process_has_ended
fi

if [[ "$case_num" == "test_42039" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b com -c $i -d 1 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b com -c 0 -d 1
    check_process_has_ended
fi

if [[ "$case_num" == "test_42040" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b share_pool -c $i -d 0 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b share_pool -c 0 -d 0
    check_process_has_ended
fi

if [[ "$case_num" == "test_42041" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b share_pool -c $i -d 1 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b share_pool -c 0 -d 1
    check_process_has_ended
fi

if [[ "$case_num" == "test_42042" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b graph -c $i -d 0 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b graph -c 0 -d 0
    check_process_has_ended
fi

if [[ "$case_num" == "test_42043" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b graph -c $i -d 1 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b graph -c 0 -d 1
    check_process_has_ended
fi

if [[ "$case_num" == "test_42046" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemShareImportTest.child_process_abnormal_exit -b com -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemShareImportTest.child_process_abnormal_exit -b com -c 0 &
    sleep 2
    killall pid_1
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_0
fi

if [[ "$case_num" == "test_42047" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemShareImportTest.main_process_abnormal_exit -b com -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemShareImportTest.main_process_abnormal_exit -b com -c 0 &
    sleep 2
    killall pid_0
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_1
fi

if [[ "$case_num" == "test_42048" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemShareImportTest.child_process_abnormal_exit -b graph -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemShareImportTest.child_process_abnormal_exit -b graph -c 0 &
    sleep 2
    killall pid_1
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_0
fi

if [[ "$case_num" == "test_42049" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemShareImportTest.main_process_abnormal_exit -b graph -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemShareImportTest.main_process_abnormal_exit -b graph -c 0 &
    sleep 2
    killall pid_0
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_1
fi

if [[ "$case_num" == "test_42068" ]];then
    ./hbmemOsTest --gtest_filter=HbMemGetProcessPidTest.hb_mem_multi_process_get_pid_com_buf -a 2 -b com -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemGetProcessPidTest.hb_mem_multi_process_get_pid_com_buf -a 2 -b com -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42069" ]];then
	./hbmemOsTest --gtest_filter=HbMemGetProcessPidTest.hb_mem_multi_process_get_pid_com_buf -a 2 -b share_pool -c 1 &
	./hbmemOsTest --gtest_filter=HbMemGetProcessPidTest.hb_mem_multi_process_get_pid_com_buf -a 2 -b share_pool -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42070" ]];then
	./hbmemOsTest --gtest_filter=HbMemGetProcessPidTest.hb_mem_multi_process_get_pid_graph_buf -a 2 -b graph -c 1 &
	./hbmemOsTest --gtest_filter=HbMemGetProcessPidTest.hb_mem_multi_process_get_pid_graph_buf -a 2 -b graph -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42071" ]];then
	./hbmemOsTest --gtest_filter=HbMemGetProcessPidTest.hb_mem_multi_process_get_pid_com_buf_trends -a 2 -b com -c 1 &
	./hbmemOsTest --gtest_filter=HbMemGetProcessPidTest.hb_mem_multi_process_get_pid_com_buf_trends -a 2 -b com -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42072" ]];then
	./hbmemOsTest --gtest_filter=HbMemGetProcessPidTest.hb_mem_multi_process_get_pid_com_buf_trends -a 2 -b share_pool -c 1 &
	./hbmemOsTest --gtest_filter=HbMemGetProcessPidTest.hb_mem_multi_process_get_pid_com_buf_trends -a 2 -b share_pool -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42073" ]];then
	./hbmemOsTest --gtest_filter=HbMemGetProcessPidTest.hb_mem_multi_process_get_pid_graph_buf_trends -a 2 -b graph -c 1 &
	./hbmemOsTest --gtest_filter=HbMemGetProcessPidTest.hb_mem_multi_process_get_pid_graph_buf_trends -a 2 -b graph -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42074" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
	./pid_1 --gtest_filter=HbMemGetProcessPidTest.main_process_abnormal_exit -b com -c 1 &
	./pid_0 --gtest_filter=HbMemGetProcessPidTest.main_process_abnormal_exit -b com -c 0 &
    sleep 1
    killall pid_0
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_1
fi

if [[ "$case_num" == "test_42075" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
	./pid_1 --gtest_filter=HbMemGetProcessPidTest.child_process_abnormal_exit -b com -c 1 &
	./pid_0 --gtest_filter=HbMemGetProcessPidTest.child_process_abnormal_exit -b com -c 0 &
    sleep 1
    killall pid_1
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_0
fi

if [[ "$case_num" == "test_42076" ]];then
    for i in $(seq 1 16 );do
        ./hbmemOsTest --gtest_filter=HbMemGetProcessPidTest.hb_mem_16_process_get_pid_com_buf -a 17 -b com -c $i &
    done
    ./hbmemOsTest --gtest_filter=HbMemGetProcessPidTest.hb_mem_16_process_get_pid_com_buf -a 17 -b com -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42086" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_1 -b com -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_1 -b com -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42087" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_2 -b com -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_2 -b com -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42088" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_3 -b com -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_3 -b com -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42089" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_4 -b com -c $i &
    done
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_4 -b com -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42090" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_5 -b com -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_5 -b com -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42091" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    ./pid_1 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_6 -b com -c 1 &
    ./pid_0 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_6 -b com -c 0 &
    sleep 1
    killall pid_0
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_1
fi

if [[ "$case_num" == "test_42092" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    ./pid_1 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_7 -b com -c 1 &
    ./pid_0 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_7 -b com -c 0 &
    sleep 1
    killall pid_1
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_0
fi

if [[ "$case_num" == "test_42097" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_5 -b com -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_5 -b com -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42098" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_6 -b com -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_6 -b com -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42099" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_7 -b com -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_7 -b com -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42100" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_8 -b com -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_8 -b com -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42105" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_5 -b com -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_5 -b com -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42106" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_6 -b com -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_6 -b com -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42107" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_7 -b com -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_7 -b com -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42108" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_8 -b com -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_8 -b com -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42111" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_heap -b com -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_heap -b com -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42114" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_heap -b com -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_heap -b com -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42117" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_heap -b com -c 1 -d 2 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_heap -b com -c 0 -d 2 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42127" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_1 -b share_pool -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_1 -b share_pool -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42128" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_2 -b share_pool -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_2 -b share_pool -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42129" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_3 -b share_pool -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_3 -b share_pool -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42130" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_4 -b share_pool -c $i &
    done
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_4 -b share_pool -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42131" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_5 -b share_pool -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_5 -b share_pool -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42132" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    ./pid_1 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_6 -b share_pool -c 1 &
    ./pid_0 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_6 -b share_pool -c 0 &
    sleep 1
    killall pid_0
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_1
fi

if [[ "$case_num" == "test_42133" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    ./pid_1 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_7 -b share_pool -c 1 &
    ./pid_0 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_7 -b share_pool -c 0 &
    sleep 1
    killall pid_1
    echo 1 > ./kill_subprocess.log
    sync
    check_process_has_ended pid_0
fi

if [[ "$case_num" == "test_42138" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_5 -b share_pool -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_5 -b share_pool -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42139" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_6 -b share_pool -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_6 -b share_pool -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42140" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_7 -b share_pool -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_7 -b share_pool -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42141" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_8 -b share_pool -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_8 -b share_pool -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42146" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_5 -b share_pool -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_5 -b share_pool -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42147" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_6 -b share_pool -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_6 -b share_pool -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42148" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_7 -b share_pool -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_7 -b share_pool -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42149" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_8 -b share_pool -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_timeout_8 -b share_pool -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42152" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_heap -b share_pool -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_heap -b share_pool -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42155" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_heap -b share_pool -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_heap -b share_pool -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42158" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_heap -b share_pool -c 1 -d 2 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_com_buf_multi_process_heap -b share_pool -c 0 -d 2 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42168" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_1 -b graph -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_1 -b graph -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42169" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_2 -b graph -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_2 -b graph -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42170" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_3 -b graph -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_3 -b graph -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42171" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_4 -b graph -c $i &
    done
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_4 -b graph -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42172" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_5 -b graph -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_5 -b graph -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42173" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    ./pid_1 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_6 -b graph -c 1 &
    ./pid_0 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_6 -b graph -c 0 &
    sleep 1
    killall pid_0
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_1
fi

if [[ "$case_num" == "test_42174" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    ./pid_1 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_7 -b graph -c 1 &
    ./pid_0 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_7 -b graph -c 0 &
    sleep 1
    killall pid_1
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_0
fi

if [[ "$case_num" == "test_42179" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_5 -b graph -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_5 -b graph -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42180" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_6 -b graph -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_6 -b graph -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42181" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_7 -b graph -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_7 -b graph -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42182" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_8 -b graph -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_8 -b graph -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42187" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_5 -b graph -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_5 -b graph -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42188" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_6 -b graph -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_6 -b graph -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42189" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_7 -b graph -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_7 -b graph -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42190" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_8 -b graph -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_timeout_8 -b graph -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42193" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_heap -b graph -c 1 -d 0 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_heap -b graph -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42196" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_heap -b graph -c 1 -d 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_heap -b graph -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42199" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_heap -b graph -c 1 -d 2 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_multi_process_heap -b graph -c 0 -d 2 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42202" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b graph_group -c $i -d 1 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b graph_group -c 0 -d 1
    check_process_has_ended
fi

if [[ "$case_num" == "test_42203" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b graph_group -c $i -d 0 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemShareImportTest.hb_mem_share_os_process_common -b graph_group -c 0 -d 0
    check_process_has_ended
fi

if [[ "$case_num" == "test_42204" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemShareImportTest.main_process_abnormal_exit -b graph_group -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemShareImportTest.main_process_abnormal_exit -b graph_group -c 0 &
    sleep 2
    killall pid_0
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_1
fi

if [[ "$case_num" == "test_42205" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
	./pid_1 --gtest_filter=HbMemGetProcessPidTest.child_process_abnormal_exit -b graph_group -c 1 &
	./pid_0 --gtest_filter=HbMemGetProcessPidTest.child_process_abnormal_exit -b graph_group -c 0 &
    sleep 1
    killall pid_1
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_0
fi

if [[ "$case_num" == "test_42215" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_group_multi_process_1 -b graph_group -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_group_multi_process_1 -b graph_group -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42216" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_group_multi_process_2 -b graph_group -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_group_multi_process_2 -b graph_group -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42217" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_group_multi_process_3 -b graph_group -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_group_multi_process_3 -b graph_group -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42218" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_group_multi_process_4 -b graph_group -c $i &
    done
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_group_multi_process_4 -b graph_group -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42219" ]];then
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_group_multi_process_5 -b graph_group -c 1 &
    ./hbmemOsTest --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_group_multi_process_5 -b graph_group -c 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_42220" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    ./pid_1 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_group_multi_process_6 -b graph_group -c 1 &
    ./pid_0 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_group_multi_process_6 -b graph_group -c 0 &
    sleep 2
    killall pid_0
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_1
fi

if [[ "$case_num" == "test_42221" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    ./pid_1 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_group_multi_process_7 -b graph_group -c 1 &
    ./pid_0 --gtest_filter=HbMemSharePerformanceOs.hb_mem_performance_optimize_graph_buf_group_multi_process_7 -b graph_group -c 0 &
    sleep 2
    killall pid_1
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_0
fi
clean_evn
