#!/bin/bash


/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_cond_0ms_480p             -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_cond_100ms_480p           -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_cond_minus_100ms_480p     -l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_ddr_pym0_gdc0_bind_1080p                   				-l=10 -r=1
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh scenario_9_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_gdc0_stitch_480p     -r=10
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/vps_check_api_tests.sh api_vpm
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/vps_check_api_tests.sh api_param
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi


/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_deinit_test
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_cam_deinit_test
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vpm_init_test_five
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vpm_init_test_four
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vpm_init_test_three
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vpm_init_test_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vpm_init_test
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_set_ctrl
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_cam_get_data_test
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_deinit_test_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vpm_init_test_six
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vpm_init_test_seven
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vpm_init_test_eghit
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_deinit_test_three
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_deinit_test_four
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_deinit_test_five
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_deinit_test_six
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_start_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_start_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_start_three
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_start_four
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_stop_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_stop_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_stop_three
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_stop_four
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_stop_five
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_get_data_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_cam_free_data_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_cam_free_data_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_free_isp_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_free_pym_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_set_gdc_cfg_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_set_gdc_cfg_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_run_raw_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vin_entity_create_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vin_entity_create_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_isp_entity_create_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_isp_entity_create_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_ynr_entity_create_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_ynr_entity_create_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_pym_entity_create_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_gdc_entity_create_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_create_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_create_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_three
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_four
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_five
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_six
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_seven
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_eight
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_nine
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_ten
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_eleven
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_twelve
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_thiryteen
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_fourteen
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_fifteen
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_sixteen
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vio_entity_init_seventeen
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_print_pipeline_bind_chain_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_json_parse_bind_cfg_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_json_parse_bind_cfg_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_json_parse_bind_cfg_three
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_gdc_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_interface_branch_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_interface_branch_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_isp_branch_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_pym_branch_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_utils_branch_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_vin_ynr_branch_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/app/testcase/S09_VPS/testsuite/scripts/j6x_gdc_test_case.sh  1v_cpe4_ddr_gdc0_advance_user_com_buf_two_plane
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vpf_interface_branch_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vpf_interface_branch_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vpf_interface_branch_three
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vpf_interface_branch_four
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVpfUnitTest.hbn_vpf_branch_one
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVpfUnitTest.hbn_vpf_branch_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVpfUnitTest.hbn_vpf_branch_three
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVpfUnitTest.hbn_vpf_branch_four
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVpfUnitTest.hbn_vpf_branch_five
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVpfUnitTest.hbn_vpf_branch_six
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVpfUnitTest.hbn_vpf_branch_seven
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVpfUnitTest.hbn_vpf_branch_eight
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
/userdata/vpm_vio_mock --gtest_filter=VpmVioUnitTest.hb_vio_utils_branch_two
if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
echo "all test case passed !!!"
