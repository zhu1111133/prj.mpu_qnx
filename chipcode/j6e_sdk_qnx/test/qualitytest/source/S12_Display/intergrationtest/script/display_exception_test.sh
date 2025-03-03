#!/bin/bash

if [ "$1" = "idu01_writeback_killstart" ]; then
        loop=1
        while [ 1 ]
        do
                dmesg -C
                echo "exception case1 loop[$loop]:begin"
                num=$(date +%s%N)
                random_wait_time=$((num % 10 + 1))
                /app/testcase/S12_Display/testsuite/script/display_test.sh -a vnode_soc -c plane4_saturation_csi_yuv422_4k_30fps -d 3 -C -l 9999999 &
                echo "sleep time $i(s) = $random_wait_time"
                sleep $random_wait_time
                killall displayVnodeTest
                sleep 1
                /app/testcase/S12_Display/testsuite/script/display_test.sh -a vnode_soc -c plane4_saturation_csi_yuv422_4k_30fps -d 3 -M -l 1
                if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
                echo Command Result: $result;
                if [ $ret -eq "1" ];then exit $ret;fi;
                dmesg | grep "Find fusa"
                if [ "$?" -eq "1" ];then result="Fusa check Successful";ret=0;else result="Fusa check Failure";ret=1;fi;
                 echo Command Result: $result;
                if [ $ret -eq "1" ];then exit $ret;fi;
                echo "exception case1 loop[$loop]:end"
               let loop=1+$loop
        done

elif [ "$1" = "matrix_idu01_loopback_killstart" ]; then
        loop=1
        while [ 1 ]
        do
                dmesg -C
                echo "==================matrix_idu01_loopback_killstart loop[$loop]:begin=================="
                num=$(date +%s%N)
                random_wait_time=$((num % 10 + 1))
                /app/sample/S83_Sample/S83E04_Module/display_sample/bin/display_sample -d 3 -l 999999 -L 1 -m 49152 \
                                -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/matrix_idu01_plane1_nv12_csi01_yuv422_max9295_max96712_rx0_1080p_30fps/ \
                                -p /app/sample/S83_Sample/S83E04_Module/display_sample/res/nv16_1920x1080.yuv &
                proc1_pic=`jobs -p`
                echo "sleep time $i(s) = $random_wait_time"
                sleep $random_wait_time
                killall display_sample
                wait $proc1_pic
                sleep 1
                /app/testcase/S12_Display/testsuite/script/display_test.sh -a vnode_matrix -c matrix_display_loopback_sample_tx01_test
                if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
                echo Command Result: $result;
                if [ $ret -eq "1" ];then exit $ret;fi;
                dmesg | grep "Find fusa"
                if [ "$?" -eq "1" ];then result="Fusa check Successful";ret=0;else result="Fusa check Failure";ret=1;fi;
                 echo Command Result: $result;
                if [ $ret -eq "1" ];then exit $ret;fi;
                 echo "================== matrix_idu01_loopback_killstart loop[$loop]:end =================="
               let loop=1+$loop
        done

elif [ "$1" = "evm_idu01_loopback_killstart" ]; then
        loop=1
        while [ 1 ]
        do
                dmesg -C
                echo "exception case1 loop[$loop]:begin"
                num=$(date +%s%N)
                random_wait_time=$((num % 10 + 1))
                /app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -a vnode_evm -c plane1_nv12_csi_yuv422_max9295_max9296_rx_1080p_30fps -l 99999999999 &
                proc1_pic=`jobs -p`
                /app/testcase/S12_Display/testsuite/script/display_test.sh -d 2 -a vnode_evm -c plane1_nv12_csi_yuv422_max9295_max9296_rx_1080p_30fps -l 99999999999 &
                proc2_pic=`jobs -p`
                echo "sleep time $i(s) = $random_wait_time"
                sleep $random_wait_time
                killall displayVnodeTest
                wait $proc1_pic
                wait $proc2_pic
                sleep 1
                /app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -a vnode_evm -c plane1_nv12_csi_yuv422_max9295_max9296_rx_1080p_30fps -l 5 -M
                if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
                echo Command Result: $result;
                if [ $ret -eq "1" ];then exit $ret;fi;
                dmesg | grep "Find fusa"
                if [ "$?" -eq "1" ];then result="Fusa check Successful";ret=0;else result="Fusa check Failure";ret=1;fi;
                 echo Command Result: $result;
                if [ $ret -eq "1" ];then exit $ret;fi;
                echo "exception case1 loop[$loop]:end"
               let loop=1+$loop
        done
elif [ "$1" = "evm_idu01_loopback_2process_initdeinit" ]; then

        loop=1
        while [ 1 ]
        do
                dmesg -C
                echo "exception case1 loop[$loop]:begin"
                /app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -a vnode_evm -c plane1_nv12_csi_yuv422_max9295_max9296_rx_1080p_30fps -l 5 -M
                if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
                echo Command Result: $result;
                /app/testcase/S12_Display/testsuite/script/display_test.sh -d 2 -a vnode_evm -c plane1_nv12_csi_yuv422_max9295_max9296_rx_1080p_30fps -l 5 -M
                if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
                echo Command Result: $result;
                if [ $ret -eq "1" ];then exit $ret;fi;
                dmesg | grep "Find fusa"
                if [ "$?" -eq "1" ];then result="Fusa check Successful";ret=0;else result="Fusa check Failure";ret=1;fi;
                echo Command Result: $result;
                if [ $ret -eq "1" ];then exit $ret;fi;
                echo "exception case1 loop[$loop]:end"
               let loop=1+$loop
        done

elif [ "$1" = "idu01_oneshot_writeback_killstart" ]; then

        loop=1
        while [ 1 ]
        do
                 dmesg -C
                echo "exception case1 loop[$loop]:begin"
                num=$(date +%s%N)
                random_wait_time=$((num % 10 + 1))
                /app/testcase/S12_Display/testsuite/script/display_test.sh -a vnode_soc -c plane1_nv12_wb_nv12_1080p_oneshot -l 1000000 -d3 &
                echo "sleep time $i(s) = $random_wait_time"
                sleep $random_wait_time
                killall displayVnodeTest
                sleep 1
                /app/testcase/S12_Display/testsuite/script/display_test.sh -a vnode_soc -c plane1_nv12_wb_nv12_1080p_oneshot -l 10 -d3
                if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
                echo Command Result: $result;
                if [ $ret -eq "1" ];then exit $ret;fi;
                dmesg | grep "Find fusa"
                if [ "$?" -eq "1" ];then result="Fusa check Successful";ret=0;else result="Fusa check Failure";ret=1;fi;
                dmesg | grep "iommu pte fetch failed"
                if [ "$?" -eq "1" ];then result="Smmu check Successful";ret=0;else result="Smmu check Failure";ret=1;fi;
                echo Command Result: $result;
                if [ $ret -eq "1" ];then exit $ret;fi;
                echo "exception case1 loop[$loop]:end"
               let loop=1+$loop
        done

elif [ "$1" = "matrix_idu01_loopback_2process_initdeinit" ]; then

        loop=1
        while [ 1 ]
        do
                dmesg -C
                echo "exception case1 loop[$loop]:begin"
                /app/testcase/S12_Display/testsuite/script/display_test.sh -a vnode_matrix -c plane1_nv16_csi_max9295e_max96712_rx0_1080p_30fps -l 5 -M -d 1
                if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
                echo Command Result: $result;
                /app/testcase/S12_Display/testsuite/script/display_test.sh -a vnode_matrix -c plane1_nv16_csi_max9295e_max96712_rx0_1080p_30fps -l 5 -M -d 2
                if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
                echo Command Result: $result;
                if [ $ret -eq "1" ];then exit $ret;fi;
                dmesg | grep "Find fusa"
                if [ "$?" -eq "1" ];then result="Fusa check Successful";ret=0;else result="Fusa check Failure";ret=1;fi;
                echo Command Result: $result;
                if [ $ret -eq "1" ];then exit $ret;fi;
                echo "exception case1 loop[$loop]:end"
               let loop=1+$loop
        done

elif [ "$1" = "matrix_11v_gpu_drm_initdeinit" ]; then

         loop=1
        while [ 1 ]
        do
                 dmesg -C
                echo "+++++++++++++++++ matrix_11v_gpu_drm_initdeinit loop[$loop]:begin +++++++++++++++++"
                /app/testcase/S12_Display/testsuite/script/display_test.sh -a vnode_matrix -c gpu_11v_sample_test
                if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
                echo Command Result: $result;
                if [ $ret -eq "1" ];then exit $ret;fi;
                dmesg | grep "Find fusa"
                if [ "$?" -eq "1" ];then result="Fusa check Successful";ret=0;else result="Fusa check Failure";exit 1;fi;
                dmesg | grep "iommu pte fetch failed"
                if [ "$?" -eq "1" ];then result="Smmu check Successful";ret=0;else result="Smmu check Failure";exit 1;fi;
                echo Command Result: $result;
                if [ $ret -eq "1" ];then exit $ret;fi;
                echo "---------------- matrix_11v_gpu_drm_initdeinit loop[$loop]:end ----------------"
                sleep 1
               let loop=1+$loop
        done
elif [ "$1" = "camera_exception_case" ]; then
        loop=1
        while [ 1 ]
        do
                dmesg -C
                echo "exception case1 loop[$loop]:begin"
                num=$(date +%s%N)
                random_wait_time=$((num % 10 + 1))
                /app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh /app/testcase/S12_Display/testsuite/cfg/vnode/matrix/2V_ISX031_OVX3C_RX0/ r10000 &
                echo "sleep time $i(s) = $random_wait_time"
                sleep $random_wait_time
                killall hbn_camera_test
                sleep 1
                /app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh /app/testcase/S12_Display/testsuite/cfg/vnode/matrix/2V_ISX031_OVX3C_RX0 r1
                if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";exit 1;fi;

                echo "exception case1 loop[$loop]:end"
                let loop=1+$loop
        done

elif [ "$1" = "camera_exception_case1" ]; then
        loop=1
        while [ 1 ]
        do
                dmesg -C
                logcat -c
                echo "exception case1 loop[$loop]:begin"
                num=$(date +%s%N)
                random_wait_time=$((num % 10 + 2 ))
                /app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh /app/testcase/S12_Display/testsuite/cfg/vnode/matrix/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1/ r100 &
                echo "sleep time $i(s) = $random_wait_time"
                sleep $random_wait_time
                killall hbn_camera_test
                sleep 5
                dmesg -C
                logcat -c
                /app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh /app/testcase/S12_Display/testsuite/cfg/vnode/matrix/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1/ r3
                if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";exit 1;fi;

                echo "exception case1 loop[$loop]:end"
                let loop=1+$loop
        done

elif [[ "$1" == "suspend_resume"* ]]; then
        suspend_resume_cnt=${1:14}
        for loop in $(seq 1 ${suspend_resume_cnt:-1000}); do
                dmesg -C
                echo "testcase: $1 loop[$loop]:begin $(date +"%Y-%m-%d_%H:%m:%S")"
                /app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -a vnode_soc -c plane4_channel_base_cfg_enable_wb_yuv422_1080p_30fps -C -l 5
                echo mem > /sys/power/state
                echo "testcase: $1 loop[$loop]:end $(date +"%Y-%m-%d_%H:%m:%S")"
        done

elif [[ "$1" == "cat_test" ]]; then
        cat /dev/idu0_ich0
        cat /dev/idu0_ich1
        cat /dev/idu0_ich2
        cat /dev/idu0_ich3
        cat /dev/idu0_ich4
        cat /dev/idu0_ich5
        cat /dev/idu0_och0
        cat /dev/idu0_och1
        cat /dev/idu0_och2
        cat /dev/idu1_ich0
        cat /dev/idu1_ich1
        cat /dev/idu1_ich2
        cat /dev/idu1_ich3
        cat /dev/idu1_ich4
        cat /dev/idu1_ich5
        cat /dev/idu1_och0
        cat /dev/idu1_och1
        cat /dev/idu1_och2
        cat /dev/idu1_och2

        echo 1 > /dev/idu0_ich0
        echo 1 > /dev/idu0_ich1
        echo 1 > /dev/idu0_ich2
        echo 1 > /dev/idu0_ich3
        echo 1 > /dev/idu0_ich4
        echo 1 > /dev/idu0_ich5
        echo 1 > /dev/idu0_och0
        echo 1 > /dev/idu0_och1
        echo 1 > /dev/idu0_och2
        echo 1 > /dev/idu1_ich0
        echo 1 > /dev/idu1_ich1
        echo 1 > /dev/idu1_ich2
        echo 1 > /dev/idu1_ich3
        echo 1 > /dev/idu1_ich4
        echo 1 > /dev/idu1_ich5
        echo 1 > /dev/idu1_och0
        echo 1 > /dev/idu1_och1
        echo 1 > /dev/idu1_och2
        echo 1 > /dev/idu1_och2

        cat /sys/kernel/debug/idu_vnode0/dump_file
        cat /sys/kernel/debug/idu_vnode1/dump_file
        echo 30 > /sys/kernel/debug/idu_vnode0/dump_file
        echo 31 > /sys/kernel/debug/idu_vnode0/dump_file
        echo 30 > /sys/kernel/debug/idu_vnode1/dump_file
        echo 31 > /sys/kernel/debug/idu_vnode1/dump_file

        echo 1 > /sys/kernel/debug/idu_vnode0/config_log_enable
        echo 0 > /sys/kernel/debug/idu_vnode0/config_log_enable
        cat /sys/kernel/debug/idu_vnode0/config_log_enable

        echo 1 > /sys/kernel/debug/idu_vnode1/config_log_enable
        echo 0 > /sys/kernel/debug/idu_vnode1/config_log_enable
        cat /sys/kernel/debug/idu_vnode1/config_log_enable

        cat /sys/kernel/debug/idu_hw0/config
        echo 1 > /sys/kernel/debug/idu_hw0/config
        cat /sys/kernel/debug/idu_hw1/config
        echo 1 > /sys/kernel/debug/idu_hw1/config

        echo 1 > /sys/kernel/debug/idu_hw0/trace_log
        echo 0 > /sys/kernel/debug/idu_hw0/trace_log
        cat /sys/kernel/debug/idu_hw0/trace_log
        echo 1 > /sys/kernel/debug/idu_hw1/trace_log
        echo 0 > /sys/kernel/debug/idu_hw1/trace_log
        cat /sys/kernel/debug/idu_hw0/trace_log

        echo 1 > /sys/kernel/debug/idu_hw0/palette
        echo 0 > /sys/kernel/debug/idu_hw0/palette
        cat /sys/kernel/debug/idu_hw0/palette
        echo 1 > /sys/kernel/debug/idu_hw1/palette
        echo 0 > /sys/kernel/debug/idu_hw1/palette
        cat /sys/kernel/debug/idu_hw0/palette

        cat /sys/kernel/debug/mipi_csi_dev0/*
        cat /sys/kernel/debug/mipi_csi_dev1/*

        cat /sys/kernel/debug/mipi_dsi_host0/*
        cat /sys/kernel/debug/mipi_dsi_host1/*

        cat /sys/kernel/debug/mipi_tx_dphy/*

        echo 1 > /sys/devices/platform/soc/372c0000.mipi_tx_dphy/clkprepare
        cat /sys/devices/platform/soc/372c0000.mipi_tx_dphy/clkprepare
        echo 0 > /sys/devices/platform/soc/372c0000.mipi_tx_dphy/clkprepare

        echo 1 > /sys/devices/platform/soc/372c0000.mipi_tx_dphy/dataprepare
        cat /sys/devices/platform/soc/372c0000.mipi_tx_dphy/dataprepare
        echo 0 > /sys/devices/platform/soc/372c0000.mipi_tx_dphy/dataprepare

        echo 1 > /sys/devices/platform/soc/372c0000.mipi_tx_dphy/dsi_tx_shadow_control
        cat /sys/devices/platform/soc/372c0000.mipi_tx_dphy/dsi_tx_shadow_control
        echo 0 > /sys/devices/platform/soc/372c0000.mipi_tx_dphy/dsi_tx_shadow_control

        echo 1 > /sys/devices/platform/soc/372c0000.mipi_tx_dphy/tx_shadow_control_show
        cat /sys/devices/platform/soc/372c0000.mipi_tx_dphy/tx_shadow_control_show
        echo 0 > /sys/devices/platform/soc/372c0000.mipi_tx_dphy/tx_shadow_control_show

        echo 1 > /sys/devices/platform/soc/372c0000.mipi_tx_dphy/clkzero
        cat /sys/devices/platform/soc/372c0000.mipi_tx_dphy/clkzero
        echo 0 > /sys/devices/platform/soc/372c0000.mipi_tx_dphy/clkzero

        echo 1 > /sys/devices/platform/soc/372c0000.mipi_tx_dphy/datazero
        cat /sys/devices/platform/soc/372c0000.mipi_tx_dphy/datazero
        echo 0 > /sys/devices/platform/soc/372c0000.mipi_tx_dphy/datazero

        echo 1 > /sys/devices/platform/soc/372c0000.mipi_tx_dphy/fixed_lane_rate
        cat /sys/devices/platform/soc/372c0000.mipi_tx_dphy/fixed_lane_rate
        echo 0 > /sys/devices/platform/soc/372c0000.mipi_tx_dphy/fixed_lane_rate


        exit 0
elif [[ "$1" == "evm_idu01_2process_1stable_1initdeinit" ]]; then
        for loop in {1..10}; do
                /app/testcase/S12_Display/testsuite/script/display_test.sh -d 1 -a vnode_evm -c plane1_nv12_csi_yuv422_max9295_max9296_rx_1080p_30fps -l 100 -M &
                proc1_pic=`jobs -p`
                sleep 0.3
                /app/testcase/S12_Display/testsuite/script/display_test.sh -d 2 -a vnode_evm -c plane1_nv12_csi_yuv422_max9295_max9296_rx_1080p_30fps -l 1 -M
                if [[ "$?" -ne "0" ]];then
                        exit 1
                fi
                /app/testcase/S12_Display/testsuite/script/display_test.sh -d 2 -a vnode_evm -c plane1_nv12_csi_yuv422_max9295_max9296_rx_1080p_30fps -l 1 -M
               if [[ "$?" -ne "0" ]];then
                        exit 1
                fi
                /app/testcase/S12_Display/testsuite/script/display_test.sh -d 2 -a vnode_evm -c plane1_nv12_csi_yuv422_max9295_max9296_rx_1080p_30fps -l 1 -M
               if [[ "$?" -ne "0" ]];then
                        exit 1
                fi
                wait $proc1_pic
                if [[ "$?" -ne "0" ]];then
                        exit 1
                fi
                echo "[LOOP$loop] return = $?"
        done
elif [[ "$1" == "sample_test" ]]; then

        hw_info=`cat /sys/class/boardinfo/board_name`
        echo $hw_info

        if [[ $hw_info == *"Matrix"* ]]; then
                /app/sample/S83_Sample/S83E04_Module/display_sample/script/display_sample.sh matrix_display_loopback_sample_tx0
                if [[ "$?" -ne "0" ]];then
                       echo “matrix tx0 loopback failed”
                       exit 1
                fi
                /app/sample/S83_Sample/S83E04_Module/display_sample/script/display_sample.sh matrix_display_loopback_sample_tx1
                if [[ "$?" -ne "0" ]];then
                       echo “matrix tx1 loopback failed”
                       exit 1
                fi
                /app/sample/S83_Sample/S83E04_Module/display_sample/script/display_sample.sh matrix_display_loopback_sample_tx01
                if [[ "$?" -ne "0" ]];then
                       echo “matrix tx01 loopback failed”
                       exit 1
                fi
        elif [[ $hw_info == *"Galaxy"* ]]; then
               /app/sample/S83_Sample/S83E04_Module/display_sample/script/display_sample.sh display_loopback_sample_tx0
                if [[ "$?" -ne "0" ]];then
                       echo “matrix tx0 loopback failed”
                       exit 1
                fi
                /app/sample/S83_Sample/S83E04_Module/display_sample/script/display_sample.sh display_loopback_sample_tx1
                if [[ "$?" -ne "0" ]];then
                       echo “matrix tx1 loopback failed”
                       exit 1
                fi
                /app/sample/S83_Sample/S83E04_Module/display_sample/script/display_sample.sh display_loopback_sample_tx01
                if [[ "$?" -ne "0" ]];then
                       echo “matrix tx01 loopback failed”
                       exit 1
                fi
        fi
else
        echo "invalid test case name:$1"
fi
