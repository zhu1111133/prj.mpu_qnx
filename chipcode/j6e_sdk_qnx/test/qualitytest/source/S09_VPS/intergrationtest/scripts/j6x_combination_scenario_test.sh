#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
shift 1	#pop出第一个参数

if test "$first_arg" == "scenario_11_sub23_8v_cpe14_tp_cim14_isp1_ynr1_pym1_gdc0_stitch_480p"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh scenario_11_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_480p &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh scenario_11_sub3_4v_cpe4_tp_cim4_ddr_gdc0_stitch_480p

elif test "$first_arg" == "scenario_14_7v_cpe01_tp_cim01_isp01_ynr1_pym01_gdc0_stitch_corss01_mixsize"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh scenario_14_sub1_cpe01_tp_cim01_isp01_ynr1_pym01_mixsize &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh scenario_9_sub2_4v_cpe1_tp_cim1_isp1_ynr1_pym1_gdc0_stitch_480p

else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"
fi
