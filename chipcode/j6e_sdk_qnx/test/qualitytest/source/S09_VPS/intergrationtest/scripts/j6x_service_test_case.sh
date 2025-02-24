#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
shift 1	#pop出第一个参数
echo "enable vio service"
echo 1  > /sys/module/hobot_vio_common/parameters/vio_mp_en

if test "$first_arg" == "mp_4v_cpe0_tp_cim0_ddr_isp0_pym0_mode0_gdc0_1080p_720p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4v_cpe0_tp_cim0_ddr_isp0_pym0_mode0_gdc0_1080p_service -l=100 &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4v_cpe0_tp_cim0_ddr_isp0_pym0_mode0_gdc0_720p_service -l=100
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4v_cpe0_tp_cim0_ddr_isp0_pym0_mode0_gdc0_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4v_cpe0_tp_cim0_ddr_isp0_pym0_mode1_gdc0_480p_service -l=100 &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4v_cpe0_tp_cim0_ddr_isp0_pym0_mode1_gdc0_pipe5_480p_service -l=100
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4v_cpe1_sen_cim1_isp1_pym1_mode1_gdc_1080p_720p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh  4v_cpe1_sen_x3c_cim1_isp1_pym1_mode1_gdc0_1080p_service -l=100 &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh  4v_cpe1_sen_x3c_cim1_isp1_pym1_mode1_gdc0_720p_service -l=100
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1V_cpe0_tp_cim0_ddr_isp0_2a_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_isp0_2a_pym0_mode0_4k_service -l=100 &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_isp0_2a_pym0_mode0_4k_service -l=100
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi
	
elif test "$first_arg" == "mp_1V_cpe0_tp_cim0_isp0_2a_pym0_mode0_480_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_isp0_2a_pym0_mode0_480_service -l=100 &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_isp0_2a_pym0_mode0_480_service -l=100	
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1v_pipe01_cpe0_ddr_pym0_1080p"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1v_cpe0_pipe0_ddr_pym0_1080p -l=100 &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1v_cpe0_pipe1_ddr_pym0_1080p -l=100
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1v_pipe01_ddr_gdc0_1080p_advance"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh mp_1v_pipe01_ddr_gdc0_1080p_advance -l=100
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_2v_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4v_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4V_cpe1_sen_cim1_ddr_isp1_ynr_pym1_mode0_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe1_sen_cim1_ddr_isp1_ynr_pym1_mode0_480p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe1_sen_cim1_ddr_isp1_ynr_pym1_mode0_480p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi


elif test "$first_arg" == "mp_1v_cpe0_sunny0820_cim2_raw_isp0_pym0_bind_4k_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1v_cpe0_sunny0820_cim2_raw_isp0_pym0_bind_4k_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1v_cpe0_sunny0820_cim2_raw_isp0_pym0_bind_4k_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4v_cpe0_x3c_cim0_ddr_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_x3c_cim0_ddr_isp0_pym0_mode0_4k_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_x3c_cim0_ddr_isp0_pym0_mode0_4k_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1v_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_diff_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_diff_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_diff_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_3v_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 3V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 3V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1V_cpe0_sunny0820_cim0_ddr_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_sunny0820_cim0_ddr_isp0_pym0_mode0_4k_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_sunny0820_cim0_ddr_isp0_pym0_mode0_4k_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1V_cpe0_tp_cim0_isp0_pym0_mode0_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_isp0_pym0_mode0_480p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_isp0_pym0_mode0_480p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1V_cpe1_tp_cim1_isp1_pym1_mode0_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe1_tp_cim1_isp1_pym1_mode0_480p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe1_tp_cim1_isp1_pym1_mode0_480p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 2V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_2V_cpe01_tp_cim0_ddr_isp01_pym01_cross01_mode0_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 2V_cpe01_tp_cim0_ddr_isp01_pym01_cross01_mode0_480p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 2V_cpe01_tp_cim0_ddr_isp01_pym01_cross01_mode0_480p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_2V_cpe01_tp_cim0_ddr_isp01_pym01_cross01_mode1_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 2V_cpe01_tp_cim0_ddr_isp01_pym01_cross01_mode1_480p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 2V_cpe01_tp_cim0_ddr_isp01_pym01_cross01_mode1_480p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4V_cpe0_tp_cim0_isp0_pym0_mode0_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_tp_cim0_isp0_pym0_mode0_480p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_tp_cim0_isp0_pym0_mode0_480p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1V_cpe0_tp_cim0_isp0_pym0_mode0_480p_loop_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_isp0_pym0_mode0_480p_loop_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_isp0_pym0_mode0_480p_loop_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_480p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4V_cpe1_tp_cim1_isp1_pym1_mode0_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe1_tp_cim1_isp1_pym1_mode0_480p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe1_tp_cim1_isp1_pym1_mode0_480p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe1_tp_cim1_ddr_isp1_pym1_mode0_480p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_8V_cpe01_tp_cim01_isp01_pym01_mode0_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 8V_cpe01_tp_cim01_isp01_pym01_mode0_480p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 8V_cpe01_tp_cim01_isp01_pym01_mode0_480p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_8V_cpe01_tp_cim01_isp01_pym01_mode1_480p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 8V_cpe01_tp_cim01_isp01_pym01_mode1_480p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 8V_cpe01_tp_cim01_isp01_pym01_mode1_480p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4V_cpe0_sen_cim3_ddr_isp0_pym0_mode1_1080p_pipe4567_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_sen_cim3_ddr_isp0_pym0_mode1_1080p_pipe4567_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_sen_cim3_ddr_isp0_pym0_mode1_1080p_pipe4567_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_5V_cpe01_sen_cim23_ddr_isp0_pym0_mode1_1080p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 5V_cpe01_sen_cim23_ddr_isp0_pym0_mode1_1080p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 5V_cpe01_sen_cim23_ddr_isp0_pym0_mode1_1080p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k_loop_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k_loop_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k_loop_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1v_from_qa_init_start_stop_deinit_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/evm_j6x_scenario_test_case.sh 1v_from_qa_init_start_stop_deinit_service &
	/app/testcase/S09_VPS/testsuite/scripts/evm_j6x_scenario_test_case.sh 1v_from_qa_init_start_stop_deinit_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4v_x3c_init_start_stop_deinit_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/evm_j6x_scenario_test_case.sh 4v_x3c_init_start_stop_deinit_service &
	/app/testcase/S09_VPS/testsuite/scripts/evm_j6x_scenario_test_case.sh 4v_x3c_init_start_stop_deinit_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4v_031c_init_start_stop_deinit_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/evm_j6x_scenario_test_case.sh 4v_031c_init_start_stop_deinit_service &
	/app/testcase/S09_VPS/testsuite/scripts/evm_j6x_scenario_test_case.sh 4v_031c_init_start_stop_deinit_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_8v_x3c_init_start_stop_deinit_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/evm_j6x_scenario_test_case.sh 8v_x3c_init_start_stop_deinit_service &
	/app/testcase/S09_VPS/testsuite/scripts/evm_j6x_scenario_test_case.sh 8v_x3c_init_start_stop_deinit_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi


elif test "$first_arg" == "mp_4v_cpe0_sen_cim0_isp0_pym0_mode0_gdc_1080p_720p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4v_cpe0_sen_x3c_cim0_isp0_pym0_mode1_gdc0_1080p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4v_cpe0_sen_x3c_cim0_isp0_pym0_mode1_gdc0_720p_service

elif test "$first_arg" == "mp_4V_cpe0_sen_x3c_cim0_otf_isp0_pym0_mode1_1080p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_sen_x3c_cim0_otf_isp0_pym0_mode1_1080p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_sen_x3c_cim0_otf_isp0_pym0_mode1_1080p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1V_cpe0_sen_sunny0820_cim0_otf_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_sen_sunny0820_cim0_otf_isp0_pym0_mode0_4k_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_sen_sunny0820_cim0_otf_isp0_pym0_mode0_4k_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1V_cpe0_sen_x8b_cim0_otf_isp0_pym0_mode2_4k_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_sen_x8b_cim0_otf_isp0_pym0_mode2_4k_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_sen_x8b_cim0_otf_isp0_pym0_mode2_4k_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1V_cpe0_sen_cim0_ddr_isp0_pym0_mode0_4k_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_sen_cim0_ddr_isp0_pym0_mode0_4k_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_sen_cim0_ddr_isp0_pym0_mode0_4k_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi
	
elif test "$first_arg" == "mp_1V_cpe0_sen_x8b_cim0_ddr_isp0_pym0_mode1_4k_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_sen_x8b_cim0_ddr_isp0_pym0_mode1_4k_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_sen_x8b_cim0_ddr_isp0_pym0_mode1_4k_service	
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_1080p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_1080p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_1080p_service	
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_1V_cpe1_sen_x3c_cim1_ddr_isp1_pym1_mode1_1080p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe1_sen_x3c_cim1_ddr_isp1_pym1_mode1_1080p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe1_sen_x3c_cim1_ddr_isp1_pym1_mode1_1080p_service	
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_3V_cpe0_sen_cim0_isp01_pym01_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 3V_cpe0_sen_cim0_isp01_pym01_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 3V_cpe0_sen_cim0_isp01_pym01_service	
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4V_cpe1_sen_x3c_cim1_otf_isp1_pym1_mode1_1080p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe1_sen_x3c_cim1_otf_isp1_pym1_mode1_1080p_service -r=30 &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe1_sen_x3c_cim1_otf_isp1_pym1_mode1_1080p_service -r=30	
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi


elif test "$first_arg" == "mp_8V_cpe14_sen_cim14_isp1_pym14_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 8V_cpe14_sen_cim14_isp1_pym14_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 8V_cpe14_sen_cim14_isp1_pym14_service	
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi
	
elif test "$first_arg" == "mp_7V_cpe01_sen_cim01_isp01_pym01_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 7V_cpe01_sen_cim01_isp01_pym01_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 7V_cpe01_sen_cim01_isp01_pym01_service		
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi
	

elif test "$first_arg" == "mp_2V_cpe0_sen_cim3_ddr_isp0_pym0_mode1_1080p_pipe45_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 2V_cpe0_sen_cim3_ddr_isp0_pym0_mode1_1080p_pipe45_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 2V_cpe0_sen_cim3_ddr_isp0_pym0_mode1_1080p_pipe45_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4V_cpe0_sen_cim2_ddr_isp0_pym0_mode1_1080p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_sen_cim2_ddr_isp0_pym0_mode1_1080p_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_sen_cim2_ddr_isp0_pym0_mode1_1080p_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_5V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_5V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service_share0"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 5V_cpe01_sen_cim03_mix_isp01_pym01_mode1_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_5V_cpe01_tp_cim01_isp01_pym01_mode1_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 5V_cpe01_tp_cim01_isp01_pym01_mode1_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 5V_cpe01_tp_cim01_isp01_pym01_mode1_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_BU_Scenario_5V_cpe01_sen_cim01_isp01_pym01_evm_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/evm_j6x_scenario_test_case.sh 5V_cpe01_sen_cim01_isp01_pym01_evm_service &
	/app/testcase/S09_VPS/testsuite/scripts/evm_j6x_scenario_test_case.sh 5V_cpe01_sen_cim01_isp01_pym01_evm_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_BU_Scenario_5V_cpe01_sen_cim01_isp01_pym01_evm_mix_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_1V_cpe01_sen_cim01_isp01_pym01_evm_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_1V_cpe01_sen_cim01_isp01_pym01_evm_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_1V_cpe01_sen_cim01_isp01_pym01_evm_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_1V_cpe01_sen_cim01_isp01_pym01_evm_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_1V_cpe01_sen_cim01_isp01_pym01_evm_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_4V_cpe01_sen_cim01_isp01_pym01_evm_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_BU_Scenario_5V_cpe01_sen_cim01_isp01_pym01_evm_share1_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_1V_cpe01_sen_cim01_isp01_pym01_evm_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_5V_cpe01_sen_cim01_isp01_pym01_evm_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_BU_Scenario_11V_cpe014_sen_cim014_isp01_pym014_evm_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_11V_cpe014_sen_cim014_isp01_pym014_evm_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_11V_cpe014_sen_cim014_isp01_pym014_evm_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_BU_Scenario_11V_cpe014_sen_cim014_isp01_pym014_evm_share1_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_1V_cpe014_sen_cim014_isp01_pym014_evm_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_11V_cpe014_sen_cim014_isp01_pym014_evm_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_BU_Scenario_11V_cpe014_sen_cim014_isp01_pym014_evm_share2_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_2V_cpe014_sen_cim014_isp01_pym014_evm_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_11V_cpe014_sen_cim014_isp01_pym014_evm_service
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_BU_Scenario_11V_cpe014_sen_cim014_isp01_pym014_evm_share8_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_8V_cpe014_sen_cim014_isp01_pym014_evm_service &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_11V_cpe014_sen_cim014_isp01_pym014_evm_service	
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_BU_Scenario_5V_cpe01_sen_cim01_isp01_pym01_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_5V_cpe01_sen_cim01_isp01_pym01_service -r=100000 &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh BU_Scenario_5V_cpe01_sen_cim01_isp01_pym01_service -r=100000
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/evm_j6x_scenario_test_case.sh BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p_service -r=10 &
	/app/testcase/S09_VPS/testsuite/scripts/evm_j6x_scenario_test_case.sh BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p_service -r=10
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

elif test "$first_arg" == "mp_4V_cpe1_sen_x3c_cim1_ddr_isp1_pym1_mode1_evm_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/evm_j6x_scenario_test_case.sh 4V_cpe1_sen_x3c_cim1_ddr_isp1_pym1_mode1_evm_service -r=30 &
	/app/testcase/S09_VPS/testsuite/scripts/evm_j6x_scenario_test_case.sh 4V_cpe1_sen_x3c_cim1_ddr_isp1_pym1_mode1_evm_service -r=30
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi


elif test "$first_arg" == "mp_init_deinit_service"; then
	echo "Run $first_arg"
	/app/testcase/S09_VPS/bin/vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_ddr_isp0_pym0_mode0_4k/vpm_config.json"  --gtest_filter=service_test_hb_vio_deinit.deinit_2_times
	if [[ $? -ne 0 ]];then echo "vio servcie test ERROR!!!";
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	exit 1
	fi

else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"
fi

echo "sleep 2s for vio client end"
sleep 2
echo "disable vio service"
echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
