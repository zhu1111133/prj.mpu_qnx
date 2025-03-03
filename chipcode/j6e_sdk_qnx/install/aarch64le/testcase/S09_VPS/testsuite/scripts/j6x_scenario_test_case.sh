#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
shift 1	#pop出第一个参数

#vapi case
if test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "2V_cpe0_tp_cim0_otf_isp0_pym0_mode1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=50" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_tp_cim0_otf_isp0_pym0_mode1_1080p/vpm_config.json" -M 3 -r 5 -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim0_otf_isp0_pym0_mode1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=50" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_otf_isp0_pym0_mode1_1080p/vpm_config.json" -M 15 -r 5 -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim0_otf_isp0_ddr_pym0_mode1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=50" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_otf_isp0_ddr_pym0_mode1_1080p/vpm_config.json" \
	-M 15 -r 5 -P 1 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k/vpm_config.json" -M 1 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "1V_cpe0_tp_cim1_otf_isp1_pym1_mode0_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim1_otf_isp1_pym1_mode0_4k/vpm_config.json" -M 1 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym


elif test "$first_arg" == "1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k/vpm_config.json" \
	-M 1 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k_loop_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=20" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k/vpm_config.json" \
	-M 1 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_init_start_stop_deinit_service

elif test "$first_arg" == "1V_cpe0_sen_sunny0820_cim0_otf_isp0_pym0_mode0_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_sunny0820_cim0_otf_isp0_pym0_mode0_4k/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_sunny0820_cim0_otf_isp0_pym0_mode0_4k/hb_j6dev.json" \
	-M 1 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "1V_cpe0_sen_sunny0820_cim0_otf_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_sunny0820_cim0_otf_isp0_pym0_mode0_4k/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_sunny0820_cim0_otf_isp0_pym0_mode0_4k/hb_j6dev.json" \
	-M 1 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "1V_cpe0_sen_x8b_cim0_otf_isp0_pym0_mode2_4k_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json" \
	-M 1 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "1V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_1080p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/4V_4xOVX3C_RX1_SYNC/hb_j6dev.json" \
	-M 1 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "1V_cpe1_sen_x3c_cim1_ddr_isp1_pym1_mode1_1080p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_Scenario_4V_cpe1_sen_x3c_cim1_ddr_isp1_pym1_mode1/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/4V_4xOVX3C_RX1_SYNC/hb_j6dev.json" \
	-M 1 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "3V_cpe0_sen_cim0_isp01_pym01_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_3V_cpe01_sen_cim0_isp01_pym01_corss01_mixsize/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_matrix/3V_2xOVX8B_1xOVX3C_SYNC_RX0/hb_j6dev.json" \
	-M 7 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "4V_cpe0_sen_x3c_cim0_otf_isp0_pym0_mode1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_sen_x3c_cim0_otf_isp0_pym0_mode1_1080p/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_sen_x3c_cim0_otf_isp0_pym0_mode1_1080p/hb_j6dev.json" \
	-M 15 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_sen_x3c_cim0_otf_isp0_pym0_mode1_1080p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_sen_x3c_cim0_otf_isp0_pym0_mode1_1080p/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_sen_x3c_cim0_otf_isp0_pym0_mode1_1080p/hb_j6dev.json" \
	-M 15 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "4V_cpe1_sen_x3c_cim1_otf_isp1_pym1_mode1_1080p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_evm/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/4V_4xOVX3C_RX1_SYNC/hb_j6dev.json" \
	-M 15 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "8V_cpe14_sen_cim14_isp1_pym14_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8V_cpe14_sen_cim14_isp1_pym14/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/8V_4xOVX3C_RX1_4xISX031_RX4_SYNC/hb_j6dev.json" \
	-M 255 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "7V_cpe01_sen_cim01_isp01_pym01_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe/hb_j6dev.json" \
	-M 1087 -r ${p_run_time} -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "1V_cpe0_tp_cim0_otf_pym0_mode2_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_pym0_mode2_4k/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_pre_int_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_pre_int_4k/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_pipe1_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_pipe1_4k/vpm_config.json" -p 1 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

#condition

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_cond_0ms_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json" -T 0 -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym_cond

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_cond_100ms_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json" -T 100 -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym_cond

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_cond_minus_100ms_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json" -T -100 -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym_cond

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_cond_0ms_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p/vpm_config.json" -T 0 -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym_cond

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_cond_100ms_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p/vpm_config.json" -T 100 -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym_cond

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_cond_minus_100ms_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p/vpm_config.json" -T -100 -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym_cond




#ynr
elif test "$first_arg" == "1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_1080p_vapi"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j5_dvb_tmp_test/1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_1080p_vapi/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_1080p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe01_tp_cim0_ddr_isp1_pym1_mode1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe01_tp_cim0_ddr_isp1_pym1_mode1_1080p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode1_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_isp0_pym0_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_isp0_pym0_mode0_1080p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_isp0_pym0_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_isp0_pym0_mode0_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_isp0_pym0_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_isp0_pym0_mode1_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym


elif test "$first_arg" == "1V_cpe1_tp_cim1_isp1_pym1_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_isp1_pym1_mode0_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe1_tp_cim1_isp1_pym1_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_isp1_pym1_mode1_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe1_tp_cim1_isp1_pym1_mode2_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_isp1_pym1_mode2_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe1_tp_cim1_ddr_isp1_pym1_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_ddr_isp1_pym1_mode1_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe1_tp_cim1_ddr_isp1_pym1_mode2_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_ddr_isp1_pym1_mode2_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_isp0_pym0_mode2_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_isp0_pym0_mode2_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_otf_pym0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_pym0_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_pym0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_pym0_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe01_tp_cim0_ddr_pym1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe01_tp_cim0_ddr_pym1_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_pym0_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_pym0_4k/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe1_tp_cim1_ddr_pym1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_ddr_pym1_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe1_tp_cim1_otf_pym1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_otf_pym1_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1v_cpe1_sen_x3c_cim1_otf_pym1_fpga"; then
	# 96724 x3c
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_sen_x3c_cim1_otf_pym1_fpga/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym \
		-c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_sen_x3c_cim1_otf_pym1_fpga/hb_j6dev.json"

elif test "$first_arg" == "1V_cpe01_tp_cim0_ddr_pym1_corss01_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe01_tp_cim0_ddr_pym1_corss01_4k/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe04_tp_cim4_ddr_pym0_cross40_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe04_tp_cim4_ddr_pym0_cross40_4k/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe04_tp_cim4_ddr_pym0_cross40_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe04_tp_cim4_ddr_pym0_cross40_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_raw_isp0_bind_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_raw_isp0_bind_4k/vpm_config.json"  -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_tp_cim0_raw_isp0_bind_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_raw_isp0_bind_480p/vpm_config.json"  -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_tp_cim0_otf_isp0_bind_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_bind_480p/vpm_config.json"  -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_otf_isp0_bind_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_otf_isp0_bind_480p/vpm_config.json"  -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "2V_cpe0_tp_cim0_otf_isp0_bind_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_tp_cim0_otf_isp0_bind_480p/vpm_config.json"  -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_tp_cim0_raw_isp0_bind_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_raw_isp0_bind_1080p/vpm_config.json"  -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_tp_cim0_raw_isp0_ddr_pym0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/api/cimdma_isp0_ddr_pym0.json"  -r ${p_run_time} -l ${p_loop} -d ${p_dump} -P 1 -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_fb_cim0_ddr_isp0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_fb_cim0_ddr_isp0_720p/vpm_config.json"  -r 20 -l ${p_loop} -d ${p_dump} -P 0 -M 1 \
	-q 1 -Q "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_fb_cim0_ddr_isp0_720p/a.raw" \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_fb_cim0_otf_isp0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_fb_cim0_otf_isp0_720p/vpm_config.json"  -r 20 -l ${p_loop} -d ${p_dump} -P 0 -M 1 \
	-q 1 -Q "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_fb_cim0_otf_isp0_720p/a.raw" \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_dummy_sensor_fb_cim0_otf_isp0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_fb_cim0_otf_isp0_720p/vpm_config.json"  -r 20 -l ${p_loop} -d ${p_dump} -P 0 -M 1 \
	-q 1 -Q "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_fb_cim0_otf_isp0_720p/a.raw" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_fb_cim0_otf_isp0_720p/hb_j6dev.json" \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_720p/vpm_config.json"  -r 20 -l ${p_loop} -d ${p_dump} -P 0 -M 1 \
	-q 1 -Q "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_fb_cim0_otf_isp0_720p/a.raw" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_720p/hb_j6dev.json" \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_1928_1088"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=2" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_1928_1088/vpm_config.json"  -r 120 -l ${p_loop} -d ${p_dump} -P 0 -M 1 \
	-q 1 -Q "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_1928_1088/a.raw" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_1928_1088/hb_j6dev.json" \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_1920_1088"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=2" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_1920_1088/vpm_config.json"  -r 120 -l ${p_loop} -d ${p_dump} -P 0 -M 1 \
	-q 1 -Q "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_1920_1088/a.raw" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_1920_1088/hb_j6dev.json" \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_2592_1944"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=2" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_2592_1944/vpm_config.json"  -r 420 -l ${p_loop} -d ${p_dump} -P 0 -M 1 \
	-q 1 -Q "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_2592_1944/a.raw" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_dummy_sensor_fb_cim0_ddr_isp0_2592_1944/hb_j6dev.json" \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_cim0_rawds_otf_isp0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_cim0_rawds_otf_isp0_720p/vpm_config.json"  -r 20 -l ${p_loop} -d ${p_dump} -P 0 -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_cim0_roi_otf_isp0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_cim0_roi_otf_isp0_720p/vpm_config.json"  -r 20 -l ${p_loop} -d ${p_dump} -P 0 -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_cpe0_sunny0820_cim0_ddr_isp0_bind_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sunny0820_cim0_ddr_isp0_bind_4k/vpm_config.json"  \
	-c "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sunny0820_cim0_ddr_isp0_bind_4k/hb_j6dev.json" -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "1V_ddr_pym0_gdc0_bind_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_ddr_pym0_gdc0_bind_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.feedback_pym_gdc_bind


elif test "$first_arg" == "1V_ddr_pym0_gdc0_bind_1080p_1v_ddr_gdc0_1080p_advance"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_gdc_test_case.sh 1v_pipe1_ddr_gdc0_1080p_adv -l=30 &
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_ddr_pym0_gdc0_bind_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.feedback_pym_gdc_bind

elif test "$first_arg" == "1V_cpe0_tp_cim0_isp0_2a_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym_2a

elif test "$first_arg" == "1V_cpe0_tp_cim0_isp0_2a_pym0_mode0_480_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_isp0_pym0_mode0_480p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym_2a

elif test "$first_arg" == "1v_cpe0_pipe0_ddr_pym0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_pipe0_ddr_pym0_1080p/vpm_config.json" -p 0  -e 0 -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmPymTest.feedback_pym_service

elif test "$first_arg" == "1v_cpe0_pipe1_ddr_pym0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_pipe1_ddr_pym0_1080p/vpm_config.json" -p 1  -e 0 -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmPymTest.feedback_pym_service

elif test "$first_arg" == "1v_pipe0_ddr_gdc0_1080p_adv_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_pipe0_ddr_gdc0_1080p_adv_service/vpm_config.json" -p 0 -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_process_adv

elif test "$first_arg" == "1v_pipe1_ddr_gdc0_1080p_adv_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_pipe1_ddr_gdc0_1080p_adv_service/vpm_config.json" -p 1 -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_process_adv

elif test "$first_arg" == "mp_1v_pipe01_ddr_gdc0_1080p_advance"; then
	echo "Run $first_arg"
	func_parse_params "-l=300" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_pipe0_ddr_gdc0_1080p_adv_service/vpm_config.json" -p 0 -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_process_adv &
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_pipe1_ddr_gdc0_1080p_adv_service/vpm_config.json" -p 1 -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_process_adv


elif test "$first_arg" == "1v_pipe0_ddr_gdc0_1080p_advance"; then
	echo "Run $first_arg"
	func_parse_params "-l=1000" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_pipe0_ddr_gdc0_1080p_adv_service/vpm_config.json" -p 0 -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_process_adv


elif test "$first_arg" == "1v_pipe1_ddr_gdc0_1080p_advance"; then
	echo "Run $first_arg"
	func_parse_params "-l=1000" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_pipe1_ddr_gdc0_1080p_adv_service/vpm_config.json" -p 1 -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_process_adv

elif test "$first_arg" == "1v_cpe0_sunny0820_cim2_raw_isp0_pym0_bind_4k"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_4k/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_4k/hb_j6dev.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

#multi stream

elif test "$first_arg" == "2V_cpe0_tp_cim0_raw_isp0_bind_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_tp_cim0_raw_isp0_bind_1080p/vpm_config.json"  -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "4V_cpe01_tp_cim0_raw_isp1_cross01_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe01_tp_cim0_raw_isp1_cross01_1080p/vpm_config.json"  -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "2V_cpe0_tp_cim0_raw_isp0_bind_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_tp_cim0_raw_isp0_bind_480p/vpm_config.json"  -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp


elif test "$first_arg" == "2V_cpe1_tp_cim1_ddr_isp1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe1_tp_cim1_ddr_isp1_480p/vpm_config.json"  -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "4V_cpe1_tp_cim1_ddr_isp1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_ddr_isp1_480p/vpm_config.json"  -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "4V_cpe1_tp_cim1_isp1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=0" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_isp1_480p/vpm_config.json"  -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "4V_cpe0_sen_cim0_ddr_isp0_pym0_mode0_4k_init_deinit"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p_ovx3c/vpm_config.json" -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p_ovx3c/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_deinit_init_loop



elif test "$first_arg" == "2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_1080p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "2V_cpe0_tp_cim0_isp0_pym0_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_tp_cim0_isp0_pym0_mode0_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "2V_cpe01_tp_cim0_ddr_isp01_pym01_cross01_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe01_tp_cim0_ddr_isp01_pym01_cross01_mode0_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "2V_cpe01_tp_cim0_ddr_isp01_pym01_cross01_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe01_tp_cim0_ddr_isp01_pym01_cross01_mode1_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim0_isp0_pym0_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_isp0_pym0_mode0_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe1_tp_cim1_isp1_pym1_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_isp1_pym1_mode0_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe1_tp_cim1_isp1_pym1_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_isp1_pym1_mode1_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe1_tp_cim1_isp1_pym1_mode1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_isp1_pym1_mode1_720p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim0_isp0_pym0_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_isp0_pym0_mode1_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim0_ddr_pym0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_ddr_pym0_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe1_tp_cim1_ddr_pym1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_ddr_pym1_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim0_isp0_pym0_mode0_720p_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_isp0_pym0_mode0_720p_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "2V_cpe0_tp_cim0_ddr_isp0_pym0_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_tp_cim0_ddr_isp0_pym0_mode1_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode1_480p_pause"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode1_480p_pause/vpm_config.json" -r ${p_run_time} -d ${p_dump} -u 1 -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "1V_cpe0_sen_cim0_ddr_isp0_pym0_mode1_480p_pause"; then
	echo "Run $first_arg"
	export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	func_parse_params "-r=180" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_cim0_ddr_isp0_pym0_mode1_480p_pause/vpm_config.json" -r ${p_run_time} -d ${p_dump} -u 1 -M 1 \
	-c "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_cim0_ddr_isp0_pym0_mode1_480p_pause/hb_j6dev.json" \
	--gtest_filter=VpmScenarioTest.multi_streams_pym


elif test "$first_arg" == "complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_480p_bpu"; then
	echo "Run $first_arg"
	func_parse_params "-r=20" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_gdc0_stitch_480p/vpm_config.json"  \
	-e 0 -D 0 -r ${p_run_time} -d ${p_dump} -M 1 -o 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym


elif test "$first_arg" == "1V_cpe0_sen_x3c_cim0_ddr_isp0_pym0_mode1_480p_pause"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_x3c_cim0_ddr_isp0_pym0_mode1_480p_pause/vpm_config.json" -r ${p_run_time} -d ${p_dump} -u 1 -M 1 \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/1V_OVX3C_RX1/hb_j6dev.json" \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "1V_cpe1_sen_x3c_cim1_ddr_isp1_pym1_mode1_480p_bpu"; then
	echo "Run $first_arg"
	export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_x3c_cim0_ddr_isp0_pym0_mode1_480p_pause/vpm_config.json" -r ${p_run_time} -d ${p_dump} -e 0 -o 1 -M 1 \
	-c "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_x3c_cim0_ddr_isp0_pym0_mode1_480p_pause/hb_j6dev.json" \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "1V_cpe1_tp_cim1_isp1_pym1_mode1_480p_bpu"; then
	echo "Run $first_arg"
	func_parse_params "-r=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_isp1_pym1_mode1_480p/vpm_config.json" \
	-O "/app/testcase/S09_VPS/testsuite/res/unet_mobilenetv1_cityscapes_1x3x448x640_FG.hbm"  \
	-r ${p_run_time} -d ${p_dump} -e 0 -o 1 -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym


elif test "$first_arg" == "1v_ddr_bpu_simple_test"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -O "/app/testcase/S09_VPS/testsuite/res/unet_mobilenetv1_cityscapes_1x3x448x640_FG.hbm"  \
	-r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmScenarioTest.bpu_simple_test


elif test "$first_arg" == "1v_ddr_pym0_bpu_672x672"; then
        echo "Run $first_arg"
        func_parse_params "-l=10" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_pym0_bpu_672x672/vpm_config.json" -p 0 -e 0 -o 1 -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/672x672_1_car.yuv" \
		-O "/app/testcase/S09_VPS/testsuite/res/yolov5x_672x672_nv12.hbm"  \
        --gtest_filter=VpmPymTest.feedback_pym

elif test "$first_arg" == "1v_ddr_pym0_bpu_512x512"; then
        echo "Run $first_arg"
        func_parse_params "-l=1" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_pym0_bpu_512x512/vpm_config.json" -p 0 -e 0 -o 1 -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/672x672_1_car.yuv" \
		-O "/app/testcase/S09_VPS/testsuite/res/model-0318.hbm"  \
        --gtest_filter=VpmPymTest.feedback_pym

elif test "$first_arg" == "1v_ddr_pym0_bpu_640x448"; then
        echo "Run $first_arg"
        func_parse_params "-l=10" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_pym0_bpu_640x448/vpm_config.json" -p 0 -e 0 -o 1 -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/640x448.yuv" \
		-O "/app/testcase/S09_VPS/testsuite/res/unet_mobilenetv1_cityscapes_1x3x448x640_convert_pyramid.hbm"  \
        --gtest_filter=VpmPymTest.feedback_pym

elif test "$first_arg" == "2v_ddr_pym0_bpu_640x448"; then
        echo "Run $first_arg"
        func_parse_params "-r=10" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2v_ddr_pym0_bpu_640x448/vpm_config.json" -M 3 -e 0 -o 3 -r ${p_run_time} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/640x448.yuv" \
		-O "/app/testcase/S09_VPS/testsuite/res/unet_mobilenetv1_cityscapes_1x3x448x640_convert_pyramid.hbm"  \
        --gtest_filter=VpmPymTest.multi_pym_feedback


elif test "$first_arg" == "1V_cpe0_sen_cim0_ddr_isp0_pym0_mode1_480p_hw_frame_extract"; then
	echo "Run $first_arg"
	#0820
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_cim0_ddr_isp0_pym0_mode1_480p_hw_frame_extract/vpm_config.json" -r ${p_run_time} -d ${p_dump} -M 1 \
	-c "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_cim0_ddr_isp0_pym0_mode1_480p_hw_frame_extract/hb_j6dev.json" \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "1V_cpe0_sen_cim0_ddr_isp0_pym0_mode1_480p_skip_first_n_frames"; then
	echo "Run $first_arg"
	export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	#x3c
	func_parse_params "-r=80" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_cim0_ddr_isp0_pym0_mode1_480p_skip_first_n_frames/vpm_config.json" -r ${p_run_time} -d ${p_dump} -M 1 \
	-c "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_cim0_ddr_isp0_pym0_mode1_480p_skip_first_n_frames/hb_j6dev.json" \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_isp1_ynr1_pym1_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_tp_cim1_isp1_ynr1_pym1_mode1_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 240 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "scenario_12_sub1_4v_cpe0_tp_cim0_isp0_pym0_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_12_sub1_4v_cpe0_tp_cim0_isp0_pym0_mixsize/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "scenario_12_sub1_4v_cpe0_tp_cim0_isp0_pym0_mixsize_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=20" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_12_sub1_4v_cpe0_tp_cim0_isp0_pym0_mixsize_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "scenario_11_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_11_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_2k/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "scenario_11_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_11_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 480 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "scenario_12_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_11_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_2k/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "scenario_12_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_11_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 480 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "scenario_10_sub3_4v_cpe14_tp_cim4_ddr_isp1_ynr1_pym1_cross41_2k"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_10_sub3_4v_cpe14_tp_cim4_ddr_isp1_ynr1_pym1_cross41_2k/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "scenario_10_sub3_4v_cpe14_tp_cim4_ddr_isp1_ynr1_pym1_cross41_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_10_sub3_4v_cpe14_tp_cim4_ddr_isp1_ynr1_pym1_cross41_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "scenario_9_sub1_2v_cpe01_tp_cim0_isp01_ynr1_pym01_corss01_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_9_sub1_2v_cpe01_tp_cim0_isp01_ynr1_pym01_corss01_mixsize/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "scenario_9_sub1_2v_cpe01_tp_cim0_isp01_ynr1_pym01_corss01_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=5" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_9_sub1_2v_cpe01_tp_cim0_isp01_ynr1_pym01_corss01_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 48 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym


elif test "$first_arg" == "scenario_9_6v_cpe01_tp_cim01_isp01_ynr1_pym01_corss01_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=20" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_9_6v_cpe01_tp_cim01_isp01_ynr1_pym01_corss01_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 243 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym


elif test "$first_arg" == "scenario_11_sub1_3v_cpe01_tp_cim0_isp01_ynr1_pym01_corss01_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_11_sub1_3v_cpe01_tp_cim0_isp01_ynr1_pym01_corss01_mixsize/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 7 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "scenario_14_sub1_cpe01_tp_cim01_isp01_ynr1_pym01_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_14_sub1_cpe01_tp_cim01_isp01_ynr1_pym01_mixsize/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 7 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "scenario_13_sub1_4v_cpe01_tp_cim0_isp01_ynr1_pym01_gdc0_corss01_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_13_sub1_4v_cpe01_tp_cim0_isp01_ynr1_pym01_gdc0_corss01_mixsize/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_gdc_mix


elif test "$first_arg" == "4V_cpe0_tp_cim0_ddr_isp0_pym0_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_ddr_isp0_pym0_mode1_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe1_tp_cim1_ddr_isp1_pym1_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_ddr_isp1_pym1_mode1_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_diff"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_pipe23/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 12 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_diff"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_pipe3/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 8 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_diff_2"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_pipe2/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 4 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "3V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/3V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 7 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_1080p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim0_isp0_pym0_mode0_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_isp0_pym0_mode0_mixsize/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim0_isp0_pym0_mode1_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_isp0_pym0_mode1_mixsize/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_mixsize/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim0_ddr_isp0_pym0_mode1_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_ddr_isp0_pym0_mode1_mixsize/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe1_tp_cim1_isp1_pym1_mode0_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_isp1_pym1_mode0_mixsize/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe1_tp_cim1_isp1_pym1_mode1_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_isp1_pym1_mode1_mixsize/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_mixsize/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe1_tp_cim1_ddr_isp1_pym1_mode1_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_ddr_isp1_pym1_mode1_mixsize/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "8V_cpe01_tp_cim01_isp01_pym01_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=60" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8V_cpe01_tp_cim01_isp01_pym01_mode0_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 255 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "8V_cpe01_tp_cim01_isp01_pym01_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=60" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8V_cpe01_tp_cim01_isp01_pym01_mode1_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 255 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim1_ddr_isp0_pym0_mode0_4k_pipe4567"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim1_ddr_isp0_pym0_mode0_4k_pipe4567/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 240 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "8V_cpe01_tp_cim01_ddr_isp01_pym01_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8V_cpe0_tp_cim01_ddr_isp0_pym0_mode0_4k/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 255 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "5V_cpe01_tp_cim01_ddr_isp01_pym01_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8V_cpe0_tp_cim01_ddr_isp0_pym0_mode0_4k/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 31 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "5V_cpe01_sen_cim23_ddr_isp0_pym0_mode1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/5V_cpe01_sen_cim23_ddr_isp0_pym0_mode1_1080p/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/5V_cpe01_sen_cim23_ddr_isp0_pym0_mode1_1080p/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 31 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_sen_cim2_ddr_isp0_pym0_mode1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p_ovx3c/vpm_config.json" -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p_ovx3c/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_sen_cim2_ddr_isp0_pym0_mode1_1080p_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p_ovx3c/vpm_config.json" -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p_ovx3c/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "4V_cpe0_sen_cim3_ddr_isp0_pym0_mode1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim3_raw_isp0_pym0_bind_1080p_ovx3c/vpm_config.json" -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim3_raw_isp0_pym0_bind_1080p_ovx3c/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_sen_cim3_ddr_isp0_pym0_mode1_1080p_pipe4567"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim3_raw_isp0_pym0_bind_1080p_ovx3c_pipe4567/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim3_raw_isp0_pym0_bind_1080p_ovx3c_pipe4567/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 240 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym


elif test "$first_arg" == "2V_cpe0_sen_cim3_ddr_isp0_pym0_mode1_1080p_pipe45_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_sen_cim3_ddr_isp0_pym0_mode1_1080p_pipe45/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_sen_cim3_ddr_isp0_pym0_mode1_1080p_pipe45/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 48 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "8V_cpe01_sen_cim23_ddr_isp01_pym01_mode1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8V_cpe01_sen_cim23_ddr_isp01_pym01_mode1_1080p/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/8V_cpe01_sen_cim23_ddr_isp01_pym01_mode1_1080p/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 255 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_gdc_1080p_stitch_4k"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_gdc_1080p_stitch_4k/vpm_config.json"  \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/1080p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_4k.json" \
	--gtest_filter=VpmStitchTest.evm_pym_bpu_gdc_stitch_4in1_process


elif test "$first_arg" == "4V_cpe0_x3c_cim3_ddr_isp0_pym0_mode0_gdc_1080p_stitch_4k"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_x3c_cim3_raw_isp0_pym0_gdc_1080p/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_x3c_cim3_raw_isp0_pym0_gdc_1080p/hb_j6dev.json" \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/1080p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_4k.json" \
	--gtest_filter=VpmStitchTest.evm_pym_bpu_gdc_stitch_4in1_process


elif test "$first_arg" == "scenario_9_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_gdc0_stitch_2k"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_9_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_gdc0_stitch_2k/vpm_config.json"  \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/1080p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_4k.json" \
	--gtest_filter=VpmStitchTest.evm_pym_bpu_gdc_stitch_4in1_process

elif test "$first_arg" == "scenario_9_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_gdc0_stitch_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=40" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_9_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_gdc0_stitch_480p/vpm_config.json"  \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_1280_960.json" \
	--gtest_filter=VpmStitchTest.evm_pym_bpu_gdc_stitch_4in1_process


elif test "$first_arg" == "scenario_12_sub3_test_4v_cpe0_tp_cim0_isp0_pym0_gdc0_stitch_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=15" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_isp0_pym0_mode0_gdc_stitch_480p/vpm_config.json"  \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_1280_960.json" \
	--gtest_filter=VpmStitchTest.evm_pym_bpu_gdc_stitch_4in1_process


elif test "$first_arg" == "scenario_12_sub3_4v_cpe4_tp_cim4_ddr_isp1_ynr1_pym1_gdc0_stitch_2k"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_12_sub3_4v_cpe4_tp_cim4_ddr_isp1_ynr1_pym1_gdc0_stitch_2k/vpm_config.json"  \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/1080p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_4k.json" \
	--gtest_filter=VpmStitchTest.evm_pym_bpu_gdc_stitch_4in1_process

elif test "$first_arg" == "scenario_12_sub3_4v_cpe4_tp_cim4_ddr_isp1_ynr1_pym1_gdc0_stitch_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_12_sub3_4v_cpe4_tp_cim4_ddr_isp1_ynr1_pym1_gdc0_stitch_480p/vpm_config.json"  \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_1280_960.json" \
	--gtest_filter=VpmStitchTest.evm_pym_bpu_gdc_stitch_4in1_process

elif test "$first_arg" == "4v_cpe4_tp_cim4_ddr_isp1_pym1_gdc0_stitch_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_tp_cim4_ddr_isp1_pym1_gdc0_stitch_480p/vpm_config.json"  \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_1280_960.json" \
	--gtest_filter=VpmStitchTest.evm_pym_bpu_gdc_stitch_4in1_process


elif test "$first_arg" == "4v_cpe4_tp_cim4_ddr_isp1"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_tp_cim4_ddr_isp1/vpm_config.json"  \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 --gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "scenario_j5_test_sub3_4v_cpe4_tp_cim2_ddr_gdc0_stitch_2k"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_j5_test_sub3_4v_cpe4_tp_cim2_ddr_gdc0_stitch_2k/vpm_config.json"  \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/1280p_to_1080p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_4k.json" \
	--gtest_filter=VpmStitchTest.evm_cimdma_bpu_gdc_stitch_4in1_process

elif test "$first_arg" == "scenario_j5_test_sub3_4v_cpe4_tp_cim2_ddr_gdc0_stitch_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_j5_test_sub3_4v_cpe4_tp_cim2_ddr_gdc0_stitch_480p/vpm_config.json"  \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_1280_960.json" \
	--gtest_filter=VpmStitchTest.evm_cimdma_bpu_gdc_stitch_4in1_process

elif test "$first_arg" == "scenario_j5_4v_cpe4_tp_cim2_ddr_gdc0_stitch_1920x1536"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_j5_4v_cpe4_tp_cim2_ddr_gdc0_stitch_1920x1536/vpm_config.json"  \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/1920x1536_to_1080p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_4k.json" \
	--gtest_filter=VpmStitchTest.evm_cimdma_bpu_gdc_stitch_4in1_process

elif test "$first_arg" == "4v_cpe4_031c_cim4_ddr_gdc0_stitch_1920x1536"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_031c_cim4_ddr_gdc0_stitch_1920x1536/vpm_config.json"  \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_matrix/4V_4xISX031_SYNC_RX4/hb_j6dev.json" \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/1920x1536_to_540p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_1080p.json" \
	--gtest_filter=VpmStitchTest.evm_cimdma_bpu_gdc_stitch_4in1_process

elif test "$first_arg" == "scenario_11_sub3_4v_cpe4_tp_cim4_ddr_gdc0_stitch_2k"; then
	echo "Run $first_arg"
	func_parse_params "-r=20" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_11_sub3_4v_cpe4_tp_cim4_ddr_gdc0_stitch_2k/vpm_config.json"  \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/1280p_to_1080p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_4k.json" \
	--gtest_filter=VpmStitchTest.evm_cimdma_bpu_gdc_stitch_4in1_process

elif test "$first_arg" == "scenario_11_sub3_4v_cpe4_tp_cim4_ddr_gdc0_stitch_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=20" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/scenario_11_sub3_4v_cpe4_tp_cim4_ddr_gdc0_stitch_480p/vpm_config.json"  \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_1280_960.json" \
	--gtest_filter=VpmStitchTest.evm_cimdma_bpu_gdc_stitch_4in1_process


#complex case


elif test "$first_arg" == "4V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p_isp_pym_both_out"; then
	echo "Run $first_arg"
	func_parse_params "-r=5" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump} -M 15 -E 11  \
	--gtest_filter=VpmScenarioTest.multi_streams_pym


elif test "$first_arg" == "4V_cpe1_sen_cim1_ddr_isp1_ynr_pym1_mode0_480p_service"; then
# 选定模组配置:
	export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
# 4x480P: 1 fps
	echo "Run $first_arg"
	func_parse_params "-r=50" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_sen_cim1_ddr_isp1_ynr_pym1_mode0_480p/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/fpga_sensor/4v_raw_cim0_ddr_480p_ovx3c/hb_j6dev.json"  \
	-r ${p_run_time} -d ${p_dump} -M 15  \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "4V_cpe1_sen_cim1_ddr_isp1_ynr_pym1_mode0_480p"; then
# 选定模组配置:
	export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
# 4x480P: 1 fps
	echo "Run $first_arg"
	func_parse_params "-r=20" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_sen_cim1_ddr_isp1_ynr_pym1_mode0_480p/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/fpga_sensor/4v_raw_cim0_ddr_480p_ovx3c/hb_j6dev.json"  \
	-r ${p_run_time} -d ${p_dump} -M 15  \
	--gtest_filter=VpmScenarioTest.multi_streams_pym


elif test "$first_arg" == "test_complex_4v_cpe1_tp_cim1_ddr_isp1_pym1_mode0_gdc_pym2_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/test_complex_4v_cpe1_tp_cim1_ddr_isp1_pym1_mode0_gdc_pym2_480p/vpm_config.json"  -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json"  \
	-G 0 -g 1 -e 0 -r ${p_run_time} -d ${p_dump}  -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_gdc_pym2


elif test "$first_arg" == "complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_480p_bpu"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_480p/vpm_config.json" -o 0 -e 0 -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

#hbn ?
elif test "$first_arg" == "complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_gdc0_stitch_idu_bind_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_gdc0_stitch_idu_bind_480p/vpm_config.json"  \
	-e 0 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_1280_960.json" \
	--gtest_filter=VpmStitchTest.evm_pym_bpu_gdc_stitch_4in1_process


elif test "$first_arg" == "complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_gdc_pym2_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_gdc_pym2_480p/vpm_config.json" -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json"  \
	-G 0 -g 0 -e 0 -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_gdc_pym2



elif test "$first_arg" == "complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_gdc_pym2_480p_gdu_idu"; then
	echo "Run $first_arg"
	func_parse_params "-r=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_gdc_pym2_480p_gdu_idu/vpm_config.json" -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json"  \
	-G 0 -g 1 -e 0 -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_gdc_pym2


elif test "$first_arg" == "complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_480p_isp1_yuv_gdc_idu"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_480p_isp1_yuv_gdc_idu/vpm_config.json"\
	-U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json"  \
	-G 0 -g 1 -e 0 -E 11 -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_copmlex_pym_and_isp_gdc_pym2


elif test "$first_arg" == "complex_4v_cpe1_sen_cim1_ddr_isp1_ynr1_pym1_mode0_480p_isp1_yuv_gdc_idu"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_4v_cpe1_sen_cim1_ddr_isp1_ynr1_pym1_mode0_480p_isp1_yuv_gdc_idu/vpm_config.json"\
	-c "/app/testcase/S09_VPS/testsuite/cfg/complex_4v_cpe1_sen_cim1_ddr_isp1_ynr1_pym1_mode0_480p_isp1_yuv_gdc_idu/hb_j6dev.json" \
	-U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json"  \
	-G 0 -g 1 -e 0 -E 11 -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_copmlex_pym_and_isp_gdc_pym2
#######################################################################################################################################################
#complex scenario 1

elif test "$first_arg" == "4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_gdc_540p_stitch_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_gdc_540p_stitch_1080p/vpm_config.json"  \
	-e 0 -E 11 -o 15 -r ${p_run_time} -d ${p_dump}  -M 15 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/540p_0_affine.json" \
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_540p.json" \
	--gtest_filter=VpmStitchTest.evm_pym_bpu_gdc_stitch_4in1_process

#testpattern ready#
elif test "$first_arg" == "complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_gdc0_stitch_480p"; then
	echo "Run $first_arg"
	func_parse_params "-r=60" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_gdc0_stitch_480p/vpm_config.json"  \
	-e 0 -E 11 -D 1 -r ${p_run_time} -d ${p_dump} -M 15 -o 0 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json" \
	-y "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/480p/idu_config.json"	\
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_1280_960.json" \
	--gtest_filter=VpmStitchTest.evm_pym_bpu_gdc_stitch_4in1_process

#sensor ready#
elif test "$first_arg" == "complex_4v_cpe1_sen_cim1_ddr_isp1_ynr1_pym1_mode0_gdc0_stitch_480p"; then
	echo "Run $first_arg"
# 4x480P: 1 fps
	func_parse_params "-r=200" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_4v_cpe1_sen_cim1_ddr_isp1_ynr1_pym1_mode0_gdc0_stitch_480p/vpm_config.json"  \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/4V_4xOVX3C_RX1_SYNC/hb_j6dev.json"  \
	-e 0 -E 11 -r ${p_run_time} -d ${p_dump}  -M 15 -o 0 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/240p_0_affine.json" \
	-y "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/480p/idu_config.json"	\
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_640_480.json" \
	--gtest_filter=VpmStitchTest.evm_pym_bpu_gdc_stitch_4in1_process


elif test "$first_arg" == "complex_1v_cpe1_sen_cim1_ddr_isp1_ynr1_pym1_mode0_both_out"; then
	echo "Run $first_arg"
# 480P: 1 fps
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_1v_cpe1_sen_cim1_ddr_isp1_ynr1_pym1_mode0_both_out/vpm_config.json"  \
	-c "/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V/1v_cfg/hb_j6dev.json"  \
	-e 0 -E 11 -r ${p_run_time} -d ${p_dump}  -M 1 -o 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "complex_1v_cpe1_sen_cim1_ddr_isp1_pym1_mode1_both_out"; then
	echo "Run $first_arg"
# 480P: 1 fps
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_1v_cpe1_sen_cim1_ddr_isp1_pym1_mode1_both_out/vpm_config.json"  \
	-c "/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V/1v_cfg/hb_j6dev.json"  \
	-e 0 -E 11 -r ${p_run_time} -d ${p_dump}  -M 1 -o 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym


elif test "$first_arg" == "complex_4v_cpe1_sen_cim1_ddr_isp1_ynr1_pym1_mode0_gdc0_stitch_480p_idu"; then
	echo "Run $first_arg"
# 选定模组配置:
	export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
# 4x480P: 1 fps
	func_parse_params "-r=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_4v_cpe1_sen_cim1_ddr_isp1_ynr1_pym1_mode0_gdc0_stitch_480p/vpm_config.json"  \
	-c "/app/testcase/S09_VPS/testsuite/cfg/fpga_sensor/4v_raw_cim0_ddr_480p_ovx3c/hb_j6dev.json"  \
	-e 0 -E 11 -D 1 -r ${p_run_time} -d ${p_dump}  -M 15 -o 0 -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/240p_0_affine.json" \
	-y "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/480p/idu_config.json"	\
	-s "/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_640_480.json" \
	--gtest_filter=VpmStitchTest.evm_pym_bpu_gdc_stitch_4in1_process


#complex scenario 2
elif test "$first_arg" == "test_complex_4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p_isp0_yuv_gdc_idu"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/test_complex_4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p_isp0_yuv_gdc_idu/vpm_config.json"\
	-U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json"  \
	-G 0 -g 1 -e 0 -E 11 -r ${p_run_time} -d ${p_dump}  -M 15 -o 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_copmlex_pym_and_isp_gdc_pym2

#testpattern ready#
elif test "$first_arg" == "gpu_complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_480p_isp1_yuv_gdc_idu"; then
	echo "Run $first_arg"
	func_parse_params "-r=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_480p_isp1_yuv_gdc_idu/vpm_config.json" \
	-U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json"  \
	-y "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/480p/idu_config.json"	\
	-G 0 -g 0 -e 0 -E 11 -D 1 -r ${p_run_time} -d ${p_dump}  -M 15 -o 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_copmlex_pym_and_isp_gdc_pym2

elif test "$first_arg" == "complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_480p_isp1_yuv_gdc_idu"; then
	echo "Run $first_arg"
	func_parse_params "-r=1" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_4v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_480p_isp1_yuv_gdc_idu/vpm_config.json" \
	-U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json"  \
	-y "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/480p/idu_config.json"	\
	-G 0 -g 0 -e 0 -E 11 -D 1 -r ${p_run_time} -d ${p_dump}  -M 15 -o 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_copmlex_pym_and_isp_gdc_pym2

#sensor ready#
elif test "$first_arg" == "complex_4v_cpe1_sen_cim1_ddr_isp1_ynr1_pym1_mode0_480p_isp1_yuv_gdc_idu_gpu"; then
	echo "Run $first_arg"
# 选定模组配置:
	export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
# 4x480P: 1 fps
	func_parse_params "-r=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_4v_cpe1_sen_cim1_ddr_isp1_ynr1_pym1_mode0_480p_isp1_yuv_gdc_idu_gpu/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/fpga_sensor/4v_raw_cim0_ddr_480p_ovx3c/hb_j6dev.json"  \
	-U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json"  \
	-y "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/480p/idu_config.json"	\
	-G 0 -g 0 -e 0 -E 11 -D 0 -r ${p_run_time} -d ${p_dump}  -M 15 -o 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_copmlex_pym_and_isp_gdc_pym2


#complex scenario 3

elif test "$first_arg" == "test_complex_1v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_gdc_idu"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/test_complex_1v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_gdc_idu/vpm_config.json" -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json"  \
	-G 0 -e 0 -D 1 -r ${p_run_time} -d ${p_dump}  -M 1 -o 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

#testpattern ready#
elif test "$first_arg" == "complex_1v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_gdc_idu"; then
	export INST_FILE="/app/testcase/S09_VPS/testsuite/res/test_model/tiny_mix_vargnet_int_simplified_inst.bin"
	export PARAM_FILE="/app/testcase/S09_VPS/testsuite/res/test_model/tiny_mix_vargnet_int_simplified_param.bin"
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_1v_cpe1_tp_cim1_ddr_isp1_ynr1_pym1_mode0_gdc_idu/vpm_config.json" -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json"  \
	-y "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/480p/idu_config.json"	\
	-G 0 -e 0 -D 0 -r ${p_run_time} -d ${p_dump}  -M 1 -o 1\
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "complex_1v_cpe0_tp_cim0_ddr_isp0_pym_mode0_gdc_idu"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/complex_1v_cpe0_tp_cim0_ddr_isp0_pym_mode0_gdc_idu/vpm_config.json" -U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json"  \
	-y "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/480p/idu_config.json"	\
	-e 0 -D 1 -r ${p_run_time} -d ${p_dump}  -M 1 -o 1\
	--gtest_filter=VpmScenarioTest.multi_streams_pym


#########################################################################################################################################################################################
#service share

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_diff_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_pipe3/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 8 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "3V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/3V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 7 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "1v_cpe0_sunny0820_cim2_raw_isp0_pym0_bind_4k_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_4k/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_4k/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service
	
elif test "$first_arg" == "1v_from_qa_init_start_stop_deinit_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-r=4" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/from_qa/vpm_config_1v_cim1_otf_isp1_otf_pym1_mode2_3840_2160.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/from_qa/hb_j6dev_1v_96724_ovx8b_f121_lce.json" -r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 1 \
	--gtest_filter=VpmScenarioTest.multi_init_start_stop_deinit_service

elif test "$first_arg" == "4V_cpe0_x3c_cim0_ddr_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p_ovx3c/vpm_config.json"  \
	-c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p_ovx3c/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "2V_cpe0_tp_cim0_raw_isp0_bind_4k"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_tp_cim0_raw_isp0_bind_4k/vpm_config.json"  -r ${p_run_time} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp

elif test "$first_arg" == "4v_cpe0_tp_cim0_ddr_isp0_pym0_mode1_gdc0_480p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_tp_cim0_ddr_isp0_pym0_mode1_gdc0_480p_service/vpm_config.json" \
	-U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json"  \
	-p 0 -G 0 -l ${p_loop} -d ${p_dump}  -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.mp_multi_streams_pym_gdc

elif test "$first_arg" == "4v_cpe0_tp_cim0_ddr_isp0_pym0_mode1_gdc0_pipe5_480p_service"; then

	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_tp_cim0_ddr_isp0_pym0_mode1_gdc0_pipe5_480p_service/vpm_config.json" \
	-U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json"  \
	-p 0 -G 0 -l ${p_loop} -d ${p_dump}  -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.mp_multi_streams_pym_gdc_diff


elif test "$first_arg" == "4v_cpe0_tp_cim0_ddr_isp0_pym0_mode0_gdc0_1080p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_tp_cim0_isp0_pym0_mode0_gdc0_pipe4_1080p_service/vpm_config.json" \
	-p 0 -G 0 -l ${p_loop} -d ${p_dump}  -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.mp_multi_streams_pym_gdc

elif test "$first_arg" == "4v_cpe0_sen_x3c_cim0_isp0_pym0_mode1_gdc0_1080p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_sen_x3c_cim0_isp0_pym0_mode1_gdc0_1080p_service/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_sen_x3c_cim0_isp0_pym0_mode1_gdc0_1080p_service/hb_j6dev.json" \
	-p 0 -G 0 -l ${p_loop} -d ${p_dump}  -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.mp_multi_streams_pym_gdc

elif test "$first_arg" == "4v_cpe1_sen_x3c_cim1_isp1_pym1_mode1_gdc0_1080p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_gdc/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/4V_4xOVX3C_RX1_SYNC/hb_j6dev.json" \
	-p 0 -G 0 -l ${p_loop} -d ${p_dump}  -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.mp_multi_streams_pym_gdc


elif test "$first_arg" == "matrix_4v_cpe1_sen_x3c_cim1_isp1_pym1_mode1_gdc0_1080p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=1000" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_gdc/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_matrix/4V_4xOVX3C_SYNC_RX1/hb_j6dev.json" \
	-p 0 -G 0 -l ${p_loop} -d ${p_dump}  -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.mp_multi_streams_pym_gdc


elif test "$first_arg" == "matrix_4v_cpe1_sen_x3c_cim1_isp1_pym1_mode1_gdc0_720p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=1000" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_gdc_720p/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_matrix/4V_4xOVX3C_SYNC_RX1/hb_j6dev.json" \
	-p 0 -G 0 -l ${p_loop} -d ${p_dump}  -e 1 -M 15 \
	--gtest_filter=VpmScenarioTest.mp_multi_streams_pym_gdc_diff
	
elif test "$first_arg" == "4v_cpe0_sen_x3c_cim0_isp0_pym0_mode1_gdc0_720p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_sen_x3c_cim0_isp0_pym0_mode1_gdc0_720p_service/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_sen_x3c_cim0_isp0_pym0_mode1_gdc0_720p_service/hb_j6dev.json" \
	-p 0 -G 0 -l ${p_loop} -d ${p_dump}  -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.mp_multi_streams_pym_gdc_diff


elif test "$first_arg" == "4v_cpe1_sen_x3c_cim1_isp1_pym1_mode1_gdc0_720p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_gdc_720p/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/4V_4xOVX3C_RX1_SYNC/hb_j6dev.json" \
	-p 0 -G 0 -l ${p_loop} -d ${p_dump}  -e 1 -M 15 \
	--gtest_filter=VpmScenarioTest.mp_multi_streams_pym_gdc_diff


elif test "$first_arg" == "4v_cpe0_tp_cim0_ddr_isp0_pym0_mode0_gdc0_720p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_tp_cim0_isp0_pym0_mode0_gdc0_pipe5_720p_service/vpm_config.json" \
	-p 0 -G 0 -l ${p_loop} -d ${p_dump}  -e 1 -M 15 \
	--gtest_filter=VpmScenarioTest.mp_multi_streams_pym_gdc_diff

elif test "$first_arg" == "4v_cpe0_tp_cim0_ddr_isp0_pym0_mode0_gdc0_rotate_0_90_180_270_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_tp_cim0_isp0_pym0_mode0_gdc0_rotate_0_90_180_270_service/vpm_config.json" -l ${p_loop} -d ${p_dump}  -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.mp_multi_streams_pym_gdc_rotate

elif test "$first_arg" == "4v_cpe0_tp_cim0_ddr_isp0_pym0_mode0_gdc0_differ_size_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_tp_cim0_isp0_pym0_mode0_gdc0_differ_size_service/vpm_config.json" -l ${p_loop} -d ${p_dump}  -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.mp_multi_streams_pym_gdc_differ_size

elif test "$first_arg" == "4v_cpe0_tp_cim0_ddr_isp0_pym0_mode0_gdc0_custom"; then
	echo "Run $first_arg"
	func_parse_params "-l=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_tp_cim0_isp0_pym0_mode0_gdc0_custom/vpm_config.json"  -l ${p_loop} -d ${p_dump}  -e 1 -M 15 \
	--gtest_filter=VpmScenarioTest.mp_multi_streams_pym_gdc_custom


elif test "$first_arg" == "4v_cpe0_tp_cim0_isp0_pym0_mode0_gdc0_custom_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_tp_cim0_isp0_pym0_mode0_gdc0_custom_720p/vpm_config.json"  -l ${p_loop} -d ${p_dump}  -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.mp_multi_streams_pym_gdc_custom

#codec case

elif test "$first_arg" == "1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_1080p_gdc_codec"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_1080p_gdc_codec/vpm_config.json" -e 0 -M 1 -j 1 -G 0 -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmCodecTest.evm_mul_vpm_vpu_h265_emmc

elif test "$first_arg" == "1V_cpe0_sen_x3c_cim1_ddr_isp1_pym1_mode1_480p_codec"; then
	echo "Run $first_arg"
	export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	func_parse_params "-r=50" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_x3c_cim0_ddr_isp0_pym0_mode1_480p_pause/vpm_config.json" \
	-r ${p_run_time} -d ${p_dump} -e 0 -M 1 -j 1 -G 0 -r ${p_run_time} -d ${p_dump} \
	-U "/app/testcase/S09_VPS/testsuite/cfg/layout_gdc/480p_0_affine.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_sen_x3c_cim0_ddr_isp0_pym0_mode1_480p_pause/hb_j6dev.json" \
	--gtest_filter=VpmCodecTest.evm_mul_vpm_vpu_h265_emmc

#sensor case
elif test "$first_arg" == "1V_cpe0_sen_cim0_ddr_isp0_pym0_mode0_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_4k/vpm_config.json" -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_4k/hb_j6dev.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym

elif test "$first_arg" == "1V_cpe0_sen_cim0_ddr_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-l=300" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_4k/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_4k/hb_j6dev.json" \
	-M 1 -p 0 -r ${p_run_time} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "1V_cpe0_sen_x8b_cim0_ddr_isp0_pym0_mode1_4k_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-l=300" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_Scenario_1V_cpe0_sen_cim0_ddr_isp0_pym0_mode1/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json" \
	-M 1 -p 0 -r ${p_run_time} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "2V_cpe01_sen_cim0_ddr_isp01_pym01_cross01_mode0_4k_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-l=300" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe01_sen_cim0_ddr_isp01_pym01_cross01_mode0_4k_service/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe01_sen_cim0_ddr_isp01_pym01_cross01_mode0_4k_service/hb_j6dev.json" \
	-M 3 -p 0 -r ${p_run_time} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmScenarioTest.multi_streams_pym_service

#ddr isp pym case
elif test "$first_arg" == "1V_cpe0_ddr_isp0_pym0_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmIspModuleTest.vpm_isp_pym_file_raw_feedback

elif test "$first_arg" == "4V_cpe0_ddr_isp0_pym0_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-r=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_ddr_isp0_pym0_mode0_1080p/vpm_config.json" -r ${p_run_time} -d ${p_dump} -M 240 \
	--gtest_filter=VapiIspModuleTest.multi_isp_pym_raw_feedback

elif test "$first_arg" == "1v_ddr_isp0_pym0_mode1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-r=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_isp0_pym0_mode1_1080p/vpm_config.json" -r ${p_run_time} -d ${p_dump} -M 16 \
	--gtest_filter=VapiIspModuleTest.multi_isp_pym_raw_feedback
	#-e 0 -E 11 -r ${p_run_time} -d ${p_dump}  -M 1 -o 0 \
	#--gtest_filter=VpmScenarioTest.multi_streams_pym


#api j6 case
elif test "$first_arg" == "j6_api_test_hb_vpm"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_api_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_isp1_pym1_mode1_480p/vpm_config.json" -M 1 -l 1 --gtest_filter=test_*
	echo "Run $first_arg done"

elif test "$first_arg" == "j6_api_test_hb_vpm_part"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_api_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_isp1_pym1_mode1_480p/vpm_config.json" -M 1 -l 1 \
	--gtest_filter=test_hb_cam_misc.hb_cam_dynamic_switch_fps
	echo "Run $first_arg done"

elif test "$first_arg" == "j6_api_test_service_hb_vpm"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "-d=0" "$@"
	echo 1 > /sys/module/hobot_vio_common/parameters/vio_mp_en
	${COMMON_DIR}vpm_api_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_isp1_pym1_mode1_480p/vpm_config.json" \
	-l ${p_loop} -d ${p_dump} -M 1 \
	--gtest_filter=service_test_*
	echo 0 > /sys/module/hobot_vio_common/parameters/vio_mp_en
	echo "Run $first_arg done"

elif test "$first_arg" == "j6_api_test_service_hb_vpm_part"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "-d=0" "$@"
	echo 1 > /sys/module/hobot_vio_common/parameters/vio_mp_en
	${COMMON_DIR}vpm_api_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_isp1_pym1_mode1_480p/vpm_config.json" \
	-l ${p_loop} -d ${p_dump} -M 1 \
	--gtest_filter=service_test_hb_vio_run_pym.run_pym0_HB_VIO_PYM_FEEDBACK_SRC_DATA_4k
	echo 0 > /sys/module/hobot_vio_common/parameters/vio_mp_en
	echo "Run $first_arg done"


#api case self

elif test "$first_arg" == "api_test_hb_vps_self"; then
	echo "Run $first_arg"
	echo 0 > /sys/module/hobot_vio_common/parameters/vio_mp_en
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json" --gtest_filter=VpmApiTest.*
	echo "Run $first_arg done"

elif test "$first_arg" == "api_test_hb_vio_service_self"; then
	echo "Run $first_arg"
	echo 1 > /sys/module/hobot_vio_common/parameters/vio_mp_en
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json" --gtest_filter=VioServiceApiTest.*
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json" --gtest_filter=VpmScenarioTest.api_test_hb_vio_run_gdc_adv
	echo 0 > /sys/module/hobot_vio_common/parameters/vio_mp_en
	echo "Run $first_arg done"

#case for service

elif test "$first_arg" == "1V_cpe0_tp_cim0_isp0_pym0_mode0_480p_loop_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-r=3" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_isp0_pym0_mode0_480p/vpm_config.json" \
	-p 0 -l ${p_loop} -r ${p_run_time} -d ${p_dump} -M 1 \
	--gtest_filter=VpmScenarioTest.multi_init_start_stop_deinit_service

elif test "$first_arg" == "1V_cpe0_tp_cim0_isp0_pym0_mode0_480p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_isp0_pym0_mode0_480p/vpm_config.json" \
	-p 0 -l ${p_loop} -r ${p_run_time} -d ${p_dump} -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "1V_cpe1_tp_cim1_isp1_pym1_mode0_480p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_isp1_pym1_mode0_480p/vpm_config.json" \
	-p 0 -l ${p_loop} -r ${p_run_time} -d ${p_dump} -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "1V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p/vpm_config.json" \
	-p 0 -l ${p_loop} -r ${p_run_time} -d ${p_dump} -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p/vpm_config.json" \
	-l ${p_loop} -r ${p_run_time} -d ${p_dump} -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "2V_cpe01_tp_cim0_ddr_isp01_pym01_cross01_mode0_480p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe01_tp_cim0_ddr_isp01_pym01_cross01_mode0_480p/vpm_config.json" \
	-l ${p_loop} -r ${p_run_time} -d ${p_dump} -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "2V_cpe01_tp_cim0_ddr_isp01_pym01_cross01_mode1_480p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2V_cpe01_tp_cim0_ddr_isp01_pym01_cross01_mode1_480p/vpm_config.json" \
	-l ${p_loop} -r ${p_run_time} -d ${p_dump} -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "4V_cpe0_tp_cim0_isp0_pym0_mode0_480p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_isp0_pym0_mode0_480p/vpm_config.json" \
	-l ${p_loop} -r ${p_run_time} -d ${p_dump} -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p/vpm_config.json" \
	-l ${p_loop} -r ${p_run_time} -d ${p_dump} -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "4V_cpe1_tp_cim1_isp1_pym1_mode0_480p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_isp1_pym1_mode0_480p/vpm_config.json" \
	-l ${p_loop} -r ${p_run_time} -d ${p_dump} -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "4V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p/vpm_config.json" \
	-l ${p_loop} -r ${p_run_time} -d ${p_dump} -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "8V_cpe01_tp_cim01_isp01_pym01_mode0_480p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8V_cpe01_tp_cim01_isp01_pym01_mode0_480p/vpm_config.json" \
	-l ${p_loop} -r ${p_run_time} -d ${p_dump} -M 255 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "8V_cpe01_tp_cim01_isp01_pym01_mode1_480p_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8V_cpe01_tp_cim01_isp01_pym01_mode1_480p/vpm_config.json" \
	-l ${p_loop} -r ${p_run_time} -d ${p_dump} -M 255 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "1V_cpe0_sunny0820_cim0_ddr_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_4k/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_4k/hb_j6dev.json" -C 0 -l ${p_loop} -r ${p_run_time} -d ${p_dump} -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "4V_cpe0_sen_cim3_ddr_isp0_pym0_mode1_1080p_pipe4567_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim3_raw_isp0_pym0_bind_1080p_ovx3c_pipe4567/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim3_raw_isp0_pym0_bind_1080p_ovx3c_pipe4567/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 240 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "5V_cpe01_sen_cim23_ddr_isp0_pym0_mode1_1080p_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=100000" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/5V_cpe01_sen_cim23_ddr_isp0_pym0_mode1_1080p/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/5V_cpe01_sen_cim23_ddr_isp0_pym0_mode1_1080p/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 31 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "5V_cpe01_tp_cim01_isp01_pym01_mode1_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/5V_cpe01_tp_cim01_isp01_pym01_mode1_service/vpm_config.json" \
	-r ${p_run_time} -d ${p_dump}  -M 31 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "5V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/5V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/5V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 31 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "1V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/5V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/5V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "4V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/5V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/5V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 30 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "BU_Scenario_5V_cpe01_sen_cim01_isp01_pym01_evm_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_Scenario_5V_cpe01_sen_cim01_isp01_pym01_evm/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/5V_1xOVX8B_RX0_4V_4xOVX3C_RX1/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 31 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "BU_Scenario_1V_cpe01_sen_cim01_isp01_pym01_evm_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_Scenario_5V_cpe01_sen_cim01_isp01_pym01_evm/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/5V_1xOVX8B_RX0_4V_4xOVX3C_RX1/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "BU_Scenario_4V_cpe01_sen_cim01_isp01_pym01_evm_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_Scenario_5V_cpe01_sen_cim01_isp01_pym01_evm/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/5V_1xOVX8B_RX0_4V_4xOVX3C_RX1/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 30 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "BU_Scenario_11V_cpe014_sen_cim014_isp01_pym014_evm_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 2047 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "BU_Scenario_1V_cpe014_sen_cim014_isp01_pym014_evm_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "BU_Scenario_2V_cpe014_sen_cim014_isp01_pym014_evm_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "BU_Scenario_8V_cpe014_sen_cim014_isp01_pym014_evm_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 255 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "BU_Scenario_5V_cpe01_sen_cim01_isp01_pym01_service"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_Scenario_5V_cpe01_sen_cim01_isp01_pym01_evm/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_matrix/5V_1xOVX8B_RX0_4V_4xOVX3C_RX1/hb_j6dev.json" -r ${p_run_time} -d ${p_dump}  -M 31 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

#vpf case
elif test "$first_arg" == "hbn_tp_cim_yuv_pym_bind_4k"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_tp_cim_yuv_pym_bind_4k/vpm_config.json" -p 0  -T -1 -l ${p_loop} -d ${p_dump} --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_2v_tp_cim_yuv_pym_bind_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_tp_cim_yuv_pym_bind_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_ddr_pym0_gdc_bind_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_gdc_bind_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_ddr_isp0_pym0_bind_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_ddr_isp0_pym0_bind_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump}  \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_tp_cim_raw_isp0_bind_4k"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_tp_cim_raw_isp0_bind_4k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_2v_tp_cim_raw_isp0_bind_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_tp_cim_raw_isp0_bind_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_tp_cim_raw_isp0_pym0_bind_4k"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_tp_cim_raw_isp0_pym0_bind_4k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_2v_tp_cim_raw_isp0_pym0_bind_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_tp_cim_raw_isp0_pym0_bind_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv"  --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_2v_tp_cim_raw_isp0_pym0_bind_1080p_timeout"; then
        echo "Run $first_arg"
        func_parse_params "-l=5" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_tp_cim_raw_isp0_pym0_bind_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} -L 1 -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv"  --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_ddr_pym0_gdc_bind_1080p_multi_kstart"; then #多▒.程 kill start测试
        echo "Run $first_arg"
        func_parse_params "-G=0" "-l=30" "-d=0" "-kstart=1" "-kcnt=30" "$@"
        func_kill_start ${p_kill_cnt} 5 8 hbn_ddr_pym0_gdc_bind_1080p hbn_ddr_pym0_gdc_bind_1080p hbn_ddr_pym0_gdc_bind_1080p hbn_ddr_pym0_gdc_bind_1080p hbn_ddr_pym0_gdc_bind_1080p hbn_ddr_pym0_gdc_bind_1080p hbn_ddr_pym0_gdc_bind_1080p hbn_ddr_pym0_gdc_bind_1080p

elif test "$first_arg" == "hbn_sen_cim_raw_isp0_pym0_bind_4k"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_4k/vpm_config.json" -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_4k/hb_j6dev.json" -p 0  -l ${p_loop} -d ${p_dump} \
	--gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_sen_cim_raw_isp1_ynr1_pym1_bind_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp1_ynr1_pym1_bind_1080p/vpm_config.json" -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp1_ynr1_pym1_bind_1080p/hb_j6dev.json" -p 0  -l ${p_loop} -d ${p_dump} \
	--gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_sen_cim_raw_isp0_pym0_bind_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_1080p/vpm_config.json" -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_isp0_pym0_bind_1080p/hb_j6dev.json" -p 0  -l ${p_loop} -d ${p_dump} \
	--gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_sen_cim1_raw_isp1_ynr1_pym1_bind_4k"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_1v_sen_cim1_raw_isp1_ynr1_pym1_bind_4k/vpm_config.json" -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_1v_sen_cim1_raw_isp1_ynr1_pym1_bind_4k/hb_j6dev.json" -p 0  -l ${p_loop} -d ${p_dump} \
	--gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_2v_sen_cim_raw_isp0_pym0_bind_4k_ovx8d"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_raw_isp0_pym0_bind_4k_ovx8d/vpm_config.json" -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_raw_isp0_pym0_bind_4k_ovx8d/hb_j6dev.json" -p 0  -l ${p_loop} -d ${p_dump} \
	--gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p/vpm_config.json" -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p/hb_j6dev.json" -p 0  -l ${p_loop} -d ${p_dump} \
	--gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p_ovx3c"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p_ovx3c/vpm_config.json" -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p_ovx3c/hb_j6dev.json" -p 0  -l ${p_loop} -d ${p_dump} \
	--gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p_ar0233_sync"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p_ar0233_sync/vpm_config.json" -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_bind_1080p_ar0233_sync/hb_j6dev.json" -p 0  -l ${p_loop} -d ${p_dump} \
	--gtest_filter=VpfTest.vpf_multi_streams


elif test "$first_arg" == "3V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_suspend"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/3V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 7 \
	--gtest_filter=VpmVioSuspendTest.vpm_vio_suspend_test

elif test "$first_arg" == "4v_cpe1_tp_cim1_isp1_ynr1_pym1_mode1_suspend"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_tp_cim1_isp1_ynr1_pym1_mode1_suspend/vpm_config.json" -r ${p_run_time} -d ${p_dump}  -M 240 \
	--gtest_filter=VpmVioSuspendTest.vpm_vio_suspend_test

else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"
fi

