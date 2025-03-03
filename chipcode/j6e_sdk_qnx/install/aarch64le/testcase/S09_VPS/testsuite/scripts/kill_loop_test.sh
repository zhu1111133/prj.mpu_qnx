#!/bin/sh


logcat -c
sleep 1
#logcat -v time | grep "E/" | grep -Ei "error|fail|timeout" &
#logcat -v time | awk '/frame diff/' > lost_frame.log &
for i in $(seq 0 5000)
do
	
        /app/testcase/S09_VPS/testsuite/scripts/BU_j6x_scenario_test_case.sh BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show -r=3000 &


        sleep 30
        killall vpm_gtest
        sleep 3

done

kill -9 `ps | grep logcat | grep -v grep | awk '{print $1}'`
