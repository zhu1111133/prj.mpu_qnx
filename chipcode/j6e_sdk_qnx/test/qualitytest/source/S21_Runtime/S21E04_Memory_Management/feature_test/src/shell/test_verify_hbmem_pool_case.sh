#!/bin/bash
# Verify hbmem pool case
# Author: kun.xu
# License:
# Copyright

source test_hbmem_shell_public.sh

case_num=$1

chmod +x hbmemOsTest
clean_evn

if [[ "$case_num" == "test_44006" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemPoolOs.pool_multi_process_get_pool_info &
    done
    check_process_has_ended
fi

if [[ "$case_num" == "test_44007" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemPoolOs.pool_multi_process_alloc &
    done
    check_process_has_ended
fi

if [[ "$case_num" == "test_44008" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemPoolOs.pool_main_process_exited_abnormally -b share_pool -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemPoolOs.pool_main_process_exited_abnormally -b share_pool -c 0 &
    sleep 2
    killall pid_0
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_1
fi

if [[ "$case_num" == "test_44009" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemPoolOs.pool_child_process_exited_abnormally -b share_pool -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemPoolOs.pool_child_process_exited_abnormally -b share_pool -c 0 &
    sleep 2
    killall pid_1
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_0
fi

if [[ "$case_num" == "test_44023" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemPoolOs.share_pool_main_process_secure_destroy_pool -b share_pool -c 1 &
    ./hbmemOsTest --gtest_filter=ClassHbmemPoolOs.share_pool_main_process_secure_destroy_pool -b share_pool -c 0
    check_process_has_ended
fi

if [[ "$case_num" == "test_44024" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemPoolOs.share_pool_main_process_abnormal_destroy_pool -b share_pool -c 1 &
    ./hbmemOsTest --gtest_filter=ClassHbmemPoolOs.share_pool_main_process_abnormal_destroy_pool -b share_pool -c 0
    check_process_has_ended
fi

if [[ "$case_num" == "test_44025" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemPoolOs.share_pool_multi_process_verify_equality_alloc_free_alloc -b share_pool -c 1 &
    ./hbmemOsTest --gtest_filter=ClassHbmemPoolOs.share_pool_multi_process_verify_equality_alloc_free_alloc -b share_pool -c 0
    check_process_has_ended
fi

if [[ "$case_num" == "test_44026" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemPoolOs.share_pool_verify_multi_process_alloc_and_get -a 10 &
    done
    check_process_has_ended
fi

if [[ "$case_num" == "test_44027" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemPoolOs.share_pool_verify_multi_process_alloc_and_wr -a 10 &
    done
    check_process_has_ended
fi

if [[ "$case_num" == "test_44028" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemPoolOs.ten_process_secure_serial_parallel -b share_pool -c $i -d 0 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemPoolOs.ten_process_secure_serial_parallel -b share_pool -c 0 -d 0 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_44029" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemPoolOs.ten_process_secure_serial_parallel -b share_pool -c $i -d 1 &
    done
    ./hbmemOsTest --gtest_filter=ClassHbmemPoolOs.ten_process_secure_serial_parallel -b share_pool -c 0 -d 1 &
    check_process_has_ended
fi

if [[ "$case_num" == "test_44030" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemPoolOs.share_pool_main_process_abnormal_exit -b share_pool -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemPoolOs.share_pool_main_process_abnormal_exit -b share_pool -c 0 &
    sleep 2
    killall pid_0
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_1
fi

if [[ "$case_num" == "test_44031" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemPoolOs.share_pool_child_process_abnormal_exit -b share_pool -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemPoolOs.share_pool_child_process_abnormal_exit -b share_pool -c 0 &
    sleep 2
    killall pid_1
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_0
fi

clean_evn
