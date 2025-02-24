#!/bin/bash

ps |grep vio
killall vio_service

echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en

/app/testcase/S09_VPS/testsuite/scripts/BU_j6x_scenario_test_case.sh BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_test            -l=300 -r=10
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k                             -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 2V_cpe0_tp_cim0_otf_isp0_pym0_mode1_1080p                          -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_tp_cim0_otf_isp0_pym0_mode1_1080p                          -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_vin_test_case.sh 1v_cpe0_tp_cim0_ddr_4k_vapi                                        -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k                        -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k                        -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k                        -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_raw_isp0_bind_4k                              -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_ddr_pym0_gdc0_bind_1080p                                   -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_gdc_test_case.sh 1v_ddr_gdc0_1080p_advance						 					-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh 4v_cpe4_ddr_stitch_apa												-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh 4v_cpe4_ddr_stitch_muti_thread_test								-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh 2v_cpe4_ddr_stitch_4k														-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh 3v_cpe4_ddr_stitch_720p													-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh  4v_cpe4_ddr_stitch_480p													-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh  4v_cpe4_ddr_stitch_720p													-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh  4v_cpe4_ddr_stitch_1080p													-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh  4v_cpe4_ddr_stitch_4k														-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh  4v_cpe4_ddr_stitch_4k_md5													-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh  4v_cpe4_ddr_gdc_stitch_4k													-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh  4v_cpe4_ddr_gdc_stitch_1080p												-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh  4v_cpe4_ddr_gdc_stitch_720p												-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh  mp_16v_cpe4_ddr_stitch_4k													-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh  mp_16v_cpe4_ddr_stitch_apa												-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh  mp_16v_cpe4_ddr_stitch_mixsize											-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh  4v_cpe4_ddr_stitch_apa_interbuf											-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_sth_test_case.sh  2v_cpe4_ddr_stitch_1080p_interbuf											-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_pym_test_case.sh  1v_cpe0_ddr_pym0_1080p											-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_pym_test_case.sh  1v_cpe0_ddr_pym0_4k											    -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_pym_test_case.sh  1v_cpe1_ddr_pym1_1080p											-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_pym_test_case.sh  1v_cpe1_ddr_pym1_4k											    -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_pym_test_case.sh  1v_cpe4_ddr_pym4_1080p											-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_pym_test_case.sh  1v_cpe4_ddr_pym4_4k											    -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_pym_test_case.sh  4v_cpe0_ddr_pym0_1080p											-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_pym_test_case.sh  4v_cpe1_ddr_pym1_1080p											-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_pym_test_case.sh  4v_cpe4_ddr_pym4_1080p											-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
echo "========================Begin isp case================================"

echo "========================End isp case================================"
echo 1  > /sys/module/hobot_vio_common/parameters/vio_mp_en
/app/testcase/S09_VPS/testsuite/scripts/j6x_service_test_case.sh mp_4v_cpe0_tp_cim0_ddr_isp0_pym0_mode0_gdc0_1080p_720p_service
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
sleep 4
/app/testcase/S09_VPS/testsuite/scripts/j6x_service_test_case.sh mp_1V_cpe0_tp_cim0_ddr_isp0_2a_pym0_mode0_4k_service
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
sleep 4
/app/testcase/S09_VPS/testsuite/scripts/j6x_service_test_case.sh mp_1v_pipe01_cpe0_ddr_pym0_1080p
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
sleep 4
/app/testcase/S09_VPS/testsuite/scripts/j6x_service_test_case.sh mp_1v_pipe01_ddr_gdc0_1080p_advance
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
sleep 4
/app/testcase/S09_VPS/testsuite/scripts/j6x_service_test_case.sh mp_init_deinit_service
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi

echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en

echo "all test case passed !!!"
