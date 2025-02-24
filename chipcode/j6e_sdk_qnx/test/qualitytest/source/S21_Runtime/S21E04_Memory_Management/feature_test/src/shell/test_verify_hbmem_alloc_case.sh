#!/bin/bash
#
# Verify alloc multi process case
# Author: kun.xu
# License: None
# Copyright: None

source test_hbmem_shell_public.sh

case_num=$1
chmod +x hbmemOsTest

if [[ $case_num == "test_41014" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_flags_cache_single_process -b com -d 0 &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41015" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_flags_cache_single_process -b graph -d 0 &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41016" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_flags_cache_single_process -b com -d 1 &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41017" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_flags_cache_single_process -b graph -d 1 &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41065" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_many_alloc_small_mem_free_fd -a 10000 -d 0
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41066" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_many_alloc_small_mem_free_fd -a 10000 -d 1
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41067" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_many_alloc_large_mem_free_fd -a 40 -d 0
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41068" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_many_alloc_large_mem_free_fd -a 40 -d 1
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41069" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_yuv_alloc_mem_free_fd -a 1000 -d 0
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41070" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_yuv_alloc_mem_free_fd -a 1000 -d 1
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41071" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_rgb_alloc_mem_free_fd -a 1000 -d 0
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41072" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_rgb_alloc_mem_free_fd -a 1000 -d 1
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41073" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_raw_alloc_mem_free_fd -a 1000 -d 0
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41074" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_raw_alloc_mem_free_fd -a 1000 -d 1
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41083" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.multi_process_get_buf_info -b com -d 0 &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41084" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.multi_process_get_buf_info -b com -d 1 &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41085" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.multi_process_get_buf_info -b graph -d 0 &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41086" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.multi_process_get_buf_info -b graph -d 0 &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41087" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_get_buf_size_and_start_virt_addr_with_vaddr_process -b com &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41088" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_get_buf_size_and_start_virt_addr_with_vaddr_process -b graph &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41089" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.multi_process_alloc_mem -a 1000 -b com &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41090" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.multi_process_alloc_mem -a 10000 -b graph &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41092" ]];then
    for i in $(seq 0 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.multi_process_alloc_mem_with_heap -a 9 &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41094" ]];then
    for i in $(seq 0 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.multi_process_alloc_mem_with_heap -a 11 &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41095" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_alloc_large_mem_abnormal_exit &
    sleep 1.5
    killall hbmemOsTest
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41098" ]];then
    m_ret=0
    ion_cma=$(cat /sys/kernel/debug/ion/heaps/ion_cma | grep 'heap total' | awk -F ' ' '{print $5}')
    cma_reserved=$(cat /sys/kernel/debug/ion/heaps/cma_reserved | grep 'heap total' | awk -F ' ' '{print $5}')
    carveout=$(cat /sys/kernel/debug/ion/heaps/carveout | grep 'heap total' | awk -F ' ' '{print $5}')
    if [[ $ion_cma -ne 536870912 ]] && [[ $cma_reserved -ne 2147483648 ]] && [[ $carveout -ne 2147483648 ]];then
        let m_ret=m_ret+1
    fi
    ion_pool_start=$(dmesg | grep 'Reserverd ION' | grep ion-pool | awk -F 'start' '{print $2}' | awk -F ',' '{print $1}' |awk -F ' ' '{print $1}')
    ion_carveout_start=$(dmesg | grep 'Reserverd ION' | grep ion-carveout | awk -F 'start' '{print $2}' | awk -F ',' '{print $1}' |awk -F ' ' '{print $1}')
    ion_cma_start=$(dmesg | grep 'Reserverd ION' | grep ion-cma | awk -F 'start' '{print $2}' | awk -F ',' '{print $1}' |awk -F ' ' '{print $1}')
    if [[ $ion_pool_start -ne 0xc80000000 ]] && [[ $ion_carveout_start -ne 0x800000000 ]] && [[ $ion_cma_start -ne 0x400000000 ]];then
        let m_ret=m_ret+1
    fi
    ion_pool_size=$(dmesg | grep 'Reserverd ION' | grep ion-pool | awk -F 'start' '{print $2}' | awk -F ',' '{print $2}' |awk -F ' ' '{print $2}')
    ion_carveout_size=$(dmesg | grep 'Reserverd ION' | grep ion-carveout | awk -F 'start' '{print $2}' | awk -F ',' '{print $2}' |awk -F ' ' '{print $2}')
    ion_cma_size=$(dmesg | grep 'Reserverd ION' | grep ion-cma | awk -F 'start' '{print $2}' | awk -F ',' '{print $2}' |awk -F ' ' '{print $2}')
    if [[ $ion_pool_size -ne 0x80000000 ]] && [[ $ion_carveout_size -ne 0x80000000 ]] && [[ $ion_cma_size -ne 0x20000000 ]];then
        let m_ret=m_ret+1
    fi
    if [[ $m_ret -eq 0 ]];then
        test_pass "test_41098 check is PASS!"
    else
        test_err "test_41098 check is FAIL!"
    fi
fi

if [[ $case_num == "test_41099" ]];then
    cp ./hbmemOsTest ./hb_pid_0
    cp ./hbmemOsTest ./hb_pid_1
    cp ./hbmemOsTest ./hb_pid_2
    cp ./hbmemOsTest ./hb_pid_3
    ./hb_pid_0 --gtest_filter=ClassHbmemAllocInitial.multi_process_circulate_alloc_free &
    ./hb_pid_1 --gtest_filter=ClassHbmemAllocInitial.multi_process_circulate_alloc_free &
    ./hb_pid_2 --gtest_filter=ClassHbmemAllocInitial.multi_process_circulate_alloc_free &
    ./hb_pid_3 --gtest_filter=ClassHbmemAllocInitial.multi_process_circulate_alloc_free &
    sleep 10
    killall hb_pid_1
    killall hb_pid_2
    ./hb_pid_1 --gtest_filter=ClassHbmemAllocInitial.multi_process_circulate_alloc_free &
    ./hb_pid_2 --gtest_filter=ClassHbmemAllocInitial.multi_process_circulate_alloc_free &
    m_i=0
    while [ $m_i -le 50 ];do
        pid_result=$(ps | grep hb_pid | grep -v grep)
        if [[ "${pid_result}x" == "x" ]];then
            break;
        fi
        sleep 1
        let m_i++
    done
    check_mem_leak hb_pid
    rm hb_pid_*
fi

if [[ $case_num == "test_41109" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.get_buf_type_single_process -b com &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41110" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.get_buf_type_single_process -b graph &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41111" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.get_buf_type_single_process -b share_pool &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41112" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.get_buf_type_single_process -b graph_group &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41119" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.buf_type_convert_single_process -b com &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41120" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.buf_type_convert_single_process -b graph &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41121" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.buf_type_convert_single_process -b share_pool &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41145" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_graph_buf_group_multi_process_RAW &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41146" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_graph_buf_group_multi_process_YUV &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41147" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_graph_buf_group_multi_process_YUV
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41148" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_graph_buf_group_multi_process_RAW
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41154" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_graph_buf_group_multi_process_YUV &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41155" ]];then
    for i in $(seq 0 9);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.multi_process_alloc_graph_buf_group_different_flag &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41156" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.verify_graph_buf_group_multi_process_YUV &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41157" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.multi_process_graph_buf_group_get -d 0 &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41158" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.multi_process_graph_buf_group_get -d 1 &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41159" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.abnormal_alloc_graph_buf_group
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41166" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.single_process_verify_dma_copy -b com &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41167" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.single_process_verify_dma_copy -b graph &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41168" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.single_process_verify_dma_copy -b share_pool &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41189" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.import_com_buf_paddr_multi_alloc_4K
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41190" ]];then
    ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.import_com_buf_paddr_multi_alloc_100M
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41195" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.import_com_buf_paddr_multi_process_different_heap &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41196" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.import_com_buf_paddr_multi_alloc_100M &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41197" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.import_com_buf_paddr_multi_alloc_100M &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ $case_num == "test_41198" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest --gtest_filter=ClassHbmemAllocInitial.import_com_buf_paddr_multi_alloc_4K &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41218" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.com_buf_inc_fd_dec_vaddr &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41219" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.com_buf_inc_vaddr_dec_fd &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41220" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.com_buf_import_inc_dec_free -b com -c $i &
    done
    ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.com_buf_import_inc_dec_free -b com -c 0 &
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41221" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.com_buf_import_inc_free_dec -b com -c $i &
    done
    ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.com_buf_import_inc_free_dec -b com -c 0 &
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41222" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.graph_buf_inc_fd_dec_vaddr &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41223" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.graph_buf_inc_vaddr_dec_fd &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41224" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.graph_buf_import_inc_dec_free -b graph -c $i &
    done
    ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.graph_buf_import_inc_dec_free -b graph -c 0 &
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41225" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.graph_buf_import_inc_free_dec -b graph -c $i &
    done
    ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.graph_buf_import_inc_free_dec -b graph -c 0 &
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41226" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.share_pool_buf_inc_fd_dec_vaddr &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41227" ]];then
    for i in $(seq 1 9);do
        ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.share_pool_buf_import_inc_dec_free -b share_pool -c $i &
    done
    ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.share_pool_buf_import_inc_dec_free -b share_pool -c 0 &
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41228" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.non_hbmem_buf_inc_dec_free_vaddr &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41229" ]];then
    for i in $(seq 1 10);do
        ./hbmemOsTest  --gtest_filter=ClassHbmemAppLayerReferenceCount.non_hbmem_buf_inc_free_dec_vaddr &
    done
    check_process_has_ended
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41230" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemAppLayerReferenceCount.com_buf_import_main_abnormal_exit -b com -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemAppLayerReferenceCount.com_buf_import_main_abnormal_exit -b com -c 0 &
    sleep 2
    killall pid_0
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_1
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41231" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemAppLayerReferenceCount.com_buf_import_child_abnormal_exit -b com -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemAppLayerReferenceCount.com_buf_import_child_abnormal_exit -b com -c 0 &
    sleep 2
    killall pid_1
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_0
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41233" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemAppLayerReferenceCount.graph_buf_import_main_abnormal_exit -b graph -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemAppLayerReferenceCount.graph_buf_import_main_abnormal_exit -b graph -c 0 &
    sleep 2
    killall pid_0
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_1
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41234" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemAppLayerReferenceCount.graph_buf_import_child_abnormal_exit -b graph -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemAppLayerReferenceCount.graph_buf_import_child_abnormal_exit -b graph -c 0 &
    sleep 2
    killall pid_1
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_0
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41236" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemAppLayerReferenceCount.share_pool_buf_import_main_abnormal_exit -b share_pool -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemAppLayerReferenceCount.share_pool_buf_import_main_abnormal_exit -b share_pool -c 0 &
    sleep 2
    killall pid_0
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_1
    check_mem_leak hbmemOsTest
fi

if [[ "$case_num" == "test_41237" ]];then
    cp ./hbmemOsTest ./pid_0
    cp ./hbmemOsTest ./pid_1
    chmod +x ./pid_0
    chmod +x ./pid_1
    ./pid_1 --gtest_filter=ClassHbmemAppLayerReferenceCount.share_pool_buf_import_child_abnormal_exit -b share_pool -c 1 &
    ./pid_0 --gtest_filter=ClassHbmemAppLayerReferenceCount.share_pool_buf_import_child_abnormal_exit -b share_pool -c 0 &
    sleep 2
    killall pid_1
    echo 1 > ./kill_subprocess.log
    check_process_has_ended pid_0
    check_mem_leak hbmemOsTest
fi

