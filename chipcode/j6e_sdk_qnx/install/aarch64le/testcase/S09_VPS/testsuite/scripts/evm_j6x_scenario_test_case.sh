#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
second_arg=$2 #获取第二个参数
cam_json="null"
vpm_json="null"
shift 1	#pop出第一个参数

if test "$first_arg" == "tr_1v_yuv_cim1_pym1_1080p_dummy_idu"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/evm/tr_1v_yuv_cim1_pym1_1080p_dummy_idu/vpm_config.json" -r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 2 \
	-c "/app/testcase/S09_VPS/testsuite/cfg/evm/tr_1v_yuv_cim1_pym1_1080p_dummy_idu/hb_j6dev.json" \
	--gtest_filter=VpmScenarioTest.multi_streams_pym

#BU 4v sensor x3c case
elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_evm"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_evm/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_evm/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 15  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "4V_cpe1_sen_x3c_cim1_ddr_isp1_pym1_mode1_evm_service"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/4V_cpe1_sen_x3c_cim1_ddr_isp1_pym1_mode1_evm/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/4V_cpe1_sen_x3c_cim1_ddr_isp1_pym1_mode1_evm/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 15  -S 0 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service
	fi

#BU 1v sensor x3c case
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_evm"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_evm/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_evm/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 1  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#BU 4v sensor isx031c case
elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 15  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
	
#BU 4v sensor isx031c service case
elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p_service"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 15  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service
	fi	

#BU 1v sensor isx031c case
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe4_sen_cim4_ddr_pym4_1080p"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 1  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi


#BU 1v sensor x3c 100 case
elif test "$first_arg" == "BU_Scenario_1V_cpe0_sen_cim0_isp0_pym0_1080p_passthrough"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_Scenario_1V_cpe0_sen_cim0_isp0_pym0_1080p_passthrough/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_Scenario_1V_cpe0_sen_cim0_isp0_pym0_1080p_passthrough/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   -r ${p_run_time} -d ${p_dump}  -M 1 -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#BU 1v sensor x8b120 case
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_passthrough"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   -r ${p_run_time} -d ${p_dump}  -M 1  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_passthrough_pause"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   -r ${p_run_time} -d ${p_dump}  -M 1  -u 1 -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi


#BU 1v sensor x8b120 + bpu case
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_passthrough_bpu"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=20" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 1 -o 1  -S 1 -e 0 \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 2v sensor x8b30+x3c case
elif test "$first_arg" == "BU_FPGA_Scenario_2V_cpe01_sen_cim0_isp01_pym01_corss01_mixsize"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_2V_cpe01_x3c_x8b30_cim0_isp01_pym01_corss01_mixsize/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_2V_cpe01_x3c_x8b30_cim0_isp01_pym01_corss01_mixsize/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=20" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   -r ${p_run_time} -d ${p_dump}  -M 3  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 3v x8b120+x3c+x8b30 sensor case
elif test "$first_arg" == "BU_FPGA_Scenario_3V_cpe01_sen_cim0_isp01_pym01_corss01_mixsize"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_3V_cpe01_sen_cim0_isp01_pym01_corss01_mixsize/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_3V_cpe01_sen_cim0_isp01_pym01_corss01_mixsize/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   -r ${p_run_time} -d ${p_dump}  -M 7  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01"; then
	CAM_CONFIG_SELECT=config_30fps
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 2 -M 1087 -o 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_bpu"; then
	CAM_CONFIG_SELECT=config_30fps
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_show_512x512_evm/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1087 -o 1087 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "5V_cpe01_sen_cim01_isp01_pym01_evm_service"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/5V_cpe01_sen_cim01_isp01_pym01_evm/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/5V_cpe01_sen_cim01_isp01_pym01_evm/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -M 31 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service
	fi


#BU 11v sensor case
elif test "$first_arg" == "Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_11V_cpe014_sen_cim014_isp01_pym014_performance/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
	echo "Run $first_arg"
		func_kill_start ${p_kill_cnt} 20000 1 Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "8V_cpe01_sen_cim01_isp01_pym01"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/8V_cpe01_sen_cim01_isp01_pym01/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/8V_cpe01_sen_cim01_isp01_pym01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 2 -M 255 -o 0 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
	

elif test "$first_arg" == "7V_cpe01_sen_cim014_isp01_pym014_performance_time"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/7V_cpe01_sen_cim014_isp01_pym014_performance/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/7V_cpe01_sen_cim014_isp01_pym014_performance/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=1" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 127 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi


elif test "$first_arg" == "Evm_11V_cpe014_sen_cim014_isp01_pym014_performance"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_11V_cpe014_sen_cim014_isp01_pym014_performance/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_11V_cpe014_sen_cim014_isp01_pym014_performance/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 0 -e 1 -M 2047 -j 2047 -E 1   \
	--gtest_filter=VpmCodecTest.evm_mul_vpm_vpu_h265_emmc
	fi

elif test "$first_arg" == "Evm_7v_cpe014_sen_cim014_isp01_pym014_performance"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_11V_cpe014_sen_cim014_isp01_pym014_performance/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_11V_cpe014_sen_cim014_isp01_pym014_performance/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 0 -e 1 -M 127 -j 127 -E 1 \
	--gtest_filter=VpmCodecTest.evm_mul_vpm_vpu_h265_emmc
	fi

elif test "$first_arg" == "Evm_5v_cpe014_sen_cim014_isp01_pym014_performance"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_11V_cpe014_sen_cim014_isp01_pym014_performance/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_11V_cpe014_sen_cim014_isp01_pym014_performance/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 0 -e 0 -M 1921 -j 1921 -E 1   \
	--gtest_filter=VpmCodecTest.evm_mul_vpm_vpu_h265_emmc
	fi

elif test "$first_arg" == "Evm_7V_cpe01_sen_cim01_isp01"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_7V_cpe01_sen_cim01_isp01/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_7V_cpe01_sen_cim01_isp01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -M 127 -E 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp
	fi

elif test "$first_arg" == "Evm_Scenario_7V_cpe01_sen_cim01_isp01_pym01_idu"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_Scenario_7V_cpe01_sen_cim01_isp01_pym01_idu/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_Scenario_7V_cpe01_sen_cim01_isp01_pym01_idu/vpm_configtest.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 960 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi


elif test "$first_arg" == "1V_cpe0_sen_cim0_isp0_pym0_mode2_both_out_cond_minus_100ms"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/evm/1V_cpe0_sen_cim0_isp0_pym0_mode2_both_out/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/evm/1V_cpe0_sen_cim0_isp0_pym0_mode2_both_out/hb_j6dev.json" \
	-T -100 -p 0 -M 1 -E 19 -l ${p_loop} -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_condition
	
elif test "$first_arg" == "1V_cpe0_sen_cim0_isp0_pym0_mode2_both_out_cond_100ms"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/evm/1V_cpe0_sen_cim0_isp0_pym0_mode2_both_out/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/evm/1V_cpe0_sen_cim0_isp0_pym0_mode2_both_out/hb_j6dev.json" \
	-T 100 -p 0 -M 1 -E 19 -l ${p_loop} -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_condition

elif test "$first_arg" == "1V_cpe0_sen_cim0_isp0_pym0_mode2_both_out_cond_0ms"; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/evm/1V_cpe0_sen_cim0_isp0_pym0_mode2_both_out/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/evm/1V_cpe0_sen_cim0_isp0_pym0_mode2_both_out/hb_j6dev.json" \
	-T 0 -p 0 -M 1 -E 19 -l ${p_loop} -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_condition


elif test "$first_arg" == "Evm_11V_cpe014_sen_cim014_isp01_pym014_both_out"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_11V_cpe014_sen_cim014_isp01_pym014_performance/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_11V_cpe014_sen_cim014_isp01_pym014_both_out/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -M 2047 -E 19 -k 0 -T -100 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_condition
	fi


elif test "$first_arg" == "1v_from_qa_init_start_stop_deinit_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-r=4" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/from_qa/vpm_config_1v_cim1_otf_isp1_otf_pym1_mode2_3840_2160.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/from_qa/hb_j6dev_1v_96724_ovx8b_f121_lce.json" -r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 1 \
	--gtest_filter=VpmScenarioTest.multi_init_start_stop_deinit_service

elif test "$first_arg" == "4v_x3c_init_start_stop_deinit_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-r=4" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_evm/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/4V_4xOVX3C_RX1_SYNC/hb_j6dev.json" -r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 15 \
	--gtest_filter=VpmScenarioTest.multi_init_start_stop_deinit_service

elif test "$first_arg" == "4v_031c_init_start_stop_deinit_service"; then
	func_parse_params "-l=5" "-r=6" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_matrix/4V_4xISX031_SYNC_RX4/hb_j6dev.json" \
	-r ${p_run_time} -d ${p_dump}  -l ${p_loop} -M 15 \
	--gtest_filter=VpmScenarioTest.multi_init_start_stop_deinit_service

elif test "$first_arg" == "4v_hik_031c_init_start_stop_deinit_service"; then
	func_parse_params "-l=5" "-r=6" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/from_qa/hb_j6dev_4v_rx4_96724_4x_isx031_hik.json" \
	-r ${p_run_time} -d ${p_dump}  -l ${p_loop} -M 15 \
	--gtest_filter=VpmScenarioTest.multi_init_start_stop_deinit_service


elif test "$first_arg" == "4v_hik_031c_start_stop_service"; then
	func_parse_params "-l=5" "-r=6" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p/vpm_config.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/from_qa/hb_j6dev_4v_rx4_96724_4x_isx031_hik.json" \
	-r ${p_run_time} -d ${p_dump}  -l ${p_loop} -M 15  -x ${p_loop}  -X ${p_loop} \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "4v_031c_start_stop_service"; then
	func_parse_params "-l=5" "-r=6" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_matrix/4V_4xISX031_SYNC_RX4/hb_j6dev.json" \
	-r ${p_run_time} -d ${p_dump}  -l ${p_loop} -M 15  -x ${p_loop}  -X ${p_loop} \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "4v_x3c_start_stop_service"; then
	func_parse_params "-l=30" "-r=1" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_evm/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/4V_4xOVX3C_RX1_SYNC/hb_j6dev.json" \
	-r ${p_run_time} -d ${p_dump}  -l ${p_loop} -M 15  -x ${p_loop}  -X ${p_loop} \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service

elif test "$first_arg" == "1v_from_qa_start_stop_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=5" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/from_qa/vpm_config_1v_cim1_otf_isp1_otf_pym1_mode2_3840_2160.json" \
	-c "/app/testcase/S09_VPS/testsuite/cfg/from_qa/hb_j6dev_1v_96724_ovx8b_f121_lce.json" -r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 1  -x ${p_loop}  -X ${p_loop} \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "1v_x8b_start_stop_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=5" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json" -r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 1  -x ${p_loop}  -X ${p_loop} \
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service


elif test "$first_arg" == "8v_x3c_init_start_stop_deinit_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-r=4" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/evm/BU_Scenario_8V_cpe14_sen_cim14_isp1_pym14_mode1_evm/vpm_config.json" \
	-c "/app/testcase/S10_Camera/testsuite/cfg/case_evm/8V_4xOVX3C_RX1_4xISX031_RX4_SYNC/hb_j6dev.json" -r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 255 \
	--gtest_filter=VpmScenarioTest.multi_init_start_stop_deinit_service

elif test "$first_arg" == "11v_init_start_stop_deinit"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_11V_cpe014_sen_cim014_isp01_pym014_performance/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/evm/Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-l=2" "-r=4" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump}  -l ${p_loop} -S 0 -e 0 -M 2047 -k 0 -W 1 \
	--gtest_filter=VpmScenarioTest.multi_init_start_stop_deinit_service
	fi

else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"
fi

if [[ $? -ne 0 ]];then echo "ERROR!!!" ;exit 1;fi
edited=
if test "$second_arg" == "n"; then
	echo "vpm cfg path is ${vpm_json}"
	echo "cam cfg path is ${cam_json}"
elif test "$second_arg" == "a"; then
	vi ${cam_json}
	edited="${edited} ${cam_json}"
elif test "$second_arg" == "p"; then
	vi ${vpm_json}
	edited="${edited} ${vpm_json}"
fi

if [ ! -z "${edited}" ];then
	echo "** edited: ${edited}"
fi


