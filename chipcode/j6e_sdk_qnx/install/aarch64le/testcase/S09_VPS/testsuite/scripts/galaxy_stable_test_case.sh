#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
second_arg=$2 #获取第二个参数
cam_json="null"
vpm_json="null"
shift 1	#pop出第一个参数

if test "$first_arg" == "7V_bpu_init_deinit_2v_loopback"; then
	func_parse_params "-l=5000" "-r=10" "-d=0" "$@"
	for i in $(seq 0 ${p_loop})
	do
			/app/testcase/S09_VPS/testsuite/scripts/galaxy_j6x_scenario_test_case.sh  display_loopback_sample_tx01 -l=300 &
			/app/testcase/S09_VPS/testsuite/scripts/galaxy_j6x_scenario_test_case.sh  7V_cpe01_sen_cim01_isp01_pym01_real_512x512_bpu
			sleep 5
	done


elif test "$first_arg" == "7V_codec_init_deinit_2v_loopback"; then
	func_parse_params "-l=5000" "-r=10" "-d=0" "$@"
	for i in $(seq 0 ${p_loop})
	do
			/app/testcase/S09_VPS/testsuite/scripts/galaxy_j6x_scenario_test_case.sh  display_loopback_sample_tx01 -l=300 &
			/app/testcase/S09_VPS/testsuite/scripts/galaxy_j6x_scenario_test_case.sh  7V_cpe01_sen_cim01_isp01_pym01_real_512x512_codec
			sleep 5
	done


else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"
fi


if [ ! -z "${edited}" ];then
	echo "** edited: ${edited}"
fi


