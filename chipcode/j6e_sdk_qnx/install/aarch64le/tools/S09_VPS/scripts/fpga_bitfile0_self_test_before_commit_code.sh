#!/bin/bash

echo "bitfile0 test case start !!!"
devmem 0x37010014 32 0xfc7
sleep 1
devmem 0x37010014 32 0x00
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_tp_cim0_ddr_isp0_pym0_mode1_480p  -r=50
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
sleep 1
devmem 0x37010014 32 0xfc7
sleep 1
devmem 0x37010014 32 0x00
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_tp_cim0_isp0_pym0_mode0_480p  -r=50
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
sleep 1
devmem 0x3701000c 32 0xfffff
sleep 1
devmem 0x3701000c 32 0x0
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh scenario_11_sub3_4v_cpe4_tp_cim4_ddr_gdc0_stitch_480p  -r=150
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
echo "bitfile0 all test case passed !!!"
