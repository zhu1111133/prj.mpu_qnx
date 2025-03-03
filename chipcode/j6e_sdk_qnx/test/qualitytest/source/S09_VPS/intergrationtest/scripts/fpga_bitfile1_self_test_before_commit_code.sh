#!/bin/bash

echo "bitfile1 test case start !!!"
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh  scenario_12_sub3_4v_cpe4_tp_cim4_ddr_isp1_ynr1_pym1_gdc0_stitch_480p  -r=200 -l=20
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
echo "bitfile1 all test case passed !!!"
