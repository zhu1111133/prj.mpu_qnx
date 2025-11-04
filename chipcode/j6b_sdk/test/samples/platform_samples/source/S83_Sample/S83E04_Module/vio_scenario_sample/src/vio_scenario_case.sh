#!/bin/bash

TEST_DIR=/app/sample/S83_Sample/S83E04_Module/vio_scenario_sample

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
shift 1	#pop出第一个参数
cam_json="null"
vpm_json="null"

if test "$first_arg" == j6b_base_1V_cpe0_sen_cim0_isp0_pym0_mode2_sample""; then
	echo "Run $first_arg"
	${TEST_DIR}/bin/vio_scenario_sample -v ${TEST_DIR}/cfg/Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2_sample/vpm_config.json \
		-c ${TEST_DIR}/cfg/case_j6evm/1V_OVX8D_RX0/hb_j6dev.json \
		-m 1 -l 1000 -s 1 -t 20000 -e 0 -r 0
elif test "$first_arg" == "j6b_base_2V_cpe0_sen_x8d_1vc_cim0_isp0_pym0_mode1_sample"; then
	echo "Run $first_arg"
	${TEST_DIR}/bin/vio_scenario_sample -v ${TEST_DIR}/cfg/Scenario_2V_cpe0_sen_x8d_1vc_cim0_isp0_pym0_mode1_sample/vpm_config.json \
		-c ${TEST_DIR}/cfg/case_j6evm/2V_OVX8D_1VC_RX0/hb_j6dev.json \
		-m 3 -l 1000 -s 1 -t 20000 -e 0 -r 0
elif test "$first_arg" == "j6b_base_3V_cpe04_sen_cim04_isp0_pym04_sample"; then
	echo "Run $first_arg"
	${TEST_DIR}/bin/vio_scenario_sample -v ${TEST_DIR}/cfg/Scenario_3V_cpe04_sen_cim04_isp0_pym04_sample/vpm_config.json \
		-c ${TEST_DIR}/cfg/case_j6evm/3V_X8D_ISX031_RX01/hb_j6dev.json \
		-m 7 -l 1000 -s 1 -t 20000 -e 0 -r 0
elif test "$first_arg" == "j6b_plus_1V_cpe0_sen_cim0_isp0_pym0_mode2_sample"; then
	echo "Run $first_arg"
	${TEST_DIR}/bin/vio_scenario_sample -v ${TEST_DIR}/cfg/Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2_sample/vpm_config.json \
		-c ${TEST_DIR}/cfg/case_j6evm/1V_OVX8D_RX0/hb_j6dev_plus.json \
		-m 1 -l 1000 -s 1 -t 20000 -e 0 -r 0
elif test "$first_arg" == "j6b_plus_2V_cpe0_sen_x8d_imx623_cim0_isp0_pym0_mode1_sample"; then
	echo "Run $first_arg"
	${TEST_DIR}/bin/vio_scenario_sample -v ${TEST_DIR}/cfg/Scenario_2V_cpe0_sen_x8d_imx623_cim0_isp0_pym0_mode1_sample/vpm_config.json \
		-c ${TEST_DIR}/cfg/case_j6evm/2V_OVX8D_IMX623_RX0/hb_j6dev.json \
		-m 3 -l 1000 -s 1 -t 20000 -e 0 -r 0
elif test "$first_arg" == "j6b_plus_6V_cpe04_sen_cim04_isp0_pym04_sample"; then
	echo "Run $first_arg"
	${TEST_DIR}/bin/vio_scenario_sample -v ${TEST_DIR}/cfg/Scenario_6V_cpe04_sen_cim04_isp0_pym04_sample/vpm_config.json \
		-c ${TEST_DIR}/cfg/case_j6evm/6V_1xOVX8D_1xIMX623_RX0_4xISX031_RX4_SYNC/hb_j6dev.json \
		-m 63 -l 1000 -s 1 -t 20000 -e 0 -r 0
else
	echo "no $first_arg case"
fi
