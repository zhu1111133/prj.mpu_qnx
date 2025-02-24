#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
second_arg=$2 #获取第二个参数
cam_json="null"
vpm_json="null"
shift 1	#pop出第一个参数

#BU 1v sensor d-phy rx4 x8b case
if test "$first_arg" == "BU_FPGA_Scenario_1V_cpe14_sen_cim4_ddr_isp1_pym1_corss14"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX4/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe14_sen_cim4_ddr_isp1_pym1_corss14/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  -r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1 -c ${cam_json} \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#BU 1v sensor d-phy rx4 x8b + bpu case
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe14_sen_cim4_ddr_isp1_pym1_corss14_bpu"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX4/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe14_sen_cim4_ddr_isp1_pym1_corss14_512x512/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  -r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1 -o 1 -c ${cam_json} \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe14_sen_cim4_ddr_isp1_pym1_corss14_codec"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX4/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe14_sen_cim4_ddr_isp1_pym1_corss14/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  -r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1 -j 1 \
	-c ${cam_json}  \
	--gtest_filter=VpmCodecTest.evm_mul_vpm_vpu_h265_emmc
	fi

#BU 3v sensor d-phy rx4 2x8b +x3c bpu case
elif test "$first_arg" == "BU_FPGA_Scenario_3V_cpe14_sen_cim4_ddr_isp1_pym1_corss14_512x512"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/3V_2xOVX8B_1xOVX3C_SYNC_RX4/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_3V_cpe14_sen_cim4_ddr_isp1_pym1_corss14_512x512/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  -r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 7 -o 7 \
	-c ${cam_json}  \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi


#BU 1v sensor x3c case
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe1_sen_x3c_cim1_isp1_pym1_mode1"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX3C_RX1/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe1_sen_x3c_cim1_isp1_pym1_mode1/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 1  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 1v sensor x3c + bpu case
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_bpu"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX3C_RX1/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe1_sen_x3c_cim1_isp1_pym1_mode1/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 1  -S 1 -e 0 -o 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 2v sensor x3c case

elif test "$first_arg" == "BU_FPGA_Scenario_2V_cpe1_sen_x3c_cim1_isp1_pym1_mode1"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/2V_2xOVX3C_RX1/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_2V_cpe1_sen_x3c_cim1_isp1_pym1_mode1/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 3  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "BU_FPGA_Scenario_2V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_codec"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/2V_2xOVX3C_RX1/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_2V_cpe1_sen_x3c_cim1_isp1_pym1_mode1/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=20" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 3 -j 3 -S 0 -e 0 \
	--gtest_filter=VpmCodecTest.evm_mul_vpm_vpu_h265_emmc
	fi
#BU 4v sensor x3c case
elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_show"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/4V_4xOVX3C_SYNC_RX1/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 15  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#BU 4v sensor x3c case evm
elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_evm"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_evm/4V_4xOVX3C_RX1_SYNC/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 15  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#BU 1v sensor x3c case evm
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_evm"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_evm/4V_4xOVX3C_RX1_SYNC/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 1  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#BU 4v sensor x3c +codec case
elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_codec"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/4V_4xOVX3C_SYNC_RX1/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_codec_640x480/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=20" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r ${p_run_time} -d ${p_dump} -S 0 -e 0 -M 15 -j 15 \
	--gtest_filter=VpmCodecTest.evm_mul_vpm_vpu_h265_emmc
	fi
#BU 4v sensor isx031c case
elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 15  -S 1 -e 0  -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#BU 4v sensor isx031c case
elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p_J6"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p_J6/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p_J6/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 15  -S 1 -e 0  -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#BU 4v sensor isx031c case
elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p_J6_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p_J6_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p_J6_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r 1000 -d ${p_dump}  -M 15  -S 1 -e 0  -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 1v sensor isx031c case
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe4_sen_cim4_ddr_pym4_1080p"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 1  -S 1 -e 0 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi


#BU 1v sensor x3c 100 case
elif test "$first_arg" == "BU_Scenario_1V_cpe0_sen_cim0_isp0_pym0_1080p_passthrough"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_evm/1V_OVX3C_RX0/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_Scenario_1V_cpe0_sen_cim0_isp0_pym0_1080p_passthrough/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   -r ${p_run_time} -d ${p_dump}  -M 1 -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi


#BU 1v sensor x8b120 case
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_passthrough"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   -r ${p_run_time} -d ${p_dump}  -M 1  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_passthrough_pause"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   -r ${p_run_time} -d ${p_dump}  -M 1  -u 1 -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi


#BU 1v sensor x8b120 + bpu case
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_passthrough_bpu"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2_512x512/vpm_config.json"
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
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/2V_OVX8B_OVX3C_RX0/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_2V_cpe01_x3c_x8b30_cim0_isp01_pym01_corss01_mixsize/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=20" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   -r ${p_run_time} -d ${p_dump}  -M 3  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 3v x8b120+x3c+x8b30 sensor case
elif test "$first_arg" == "BU_FPGA_Scenario_3V_cpe01_sen_cim0_isp01_pym01_corss01_mixsize"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/3V_2xOVX8B_1xOVX3C_SYNC_RX0/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_3V_cpe01_sen_cim0_isp01_pym01_corss01_mixsize/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   -r ${p_run_time} -d ${p_dump}  -M 7  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 7v sensor case
elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_show"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_show/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_show/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1087 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
	
#BU 7v sensor case
elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_show_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_show_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_show_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1087 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#BU 3V_2xOVX8B_1xOVX3C_SYNC_RX0 sensor case
elif test "$first_arg" == "BU_FPGA_Scenario_3V_2xOVX8B_1xOVX3C_SYNC_RX0_cpe01_sen_cim01_isp01_pym01_show_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_3V_2xOVX8B_1xOVX3C_SYNC_RX0_cpe01_sen_cim01_isp01_pym01_show_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_3V_2xOVX8B_1xOVX3C_SYNC_RX0_cpe01_sen_cim01_isp01_pym01_show_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1072 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 3V_2xIMX728_1xIMX623_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim sensor case
elif test "$first_arg" == "3V_2xIMX728_1xIMX623_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/3V_2xIMX728_1xIMX623_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/3V_2xIMX728_1xIMX623_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1072 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 4V_4xOVX3C_SYNC_RX1 sensor case
elif test "$first_arg" == "BU_FPGA_Scenario_4V_4xOVX3C_SYNC_RX1_cpe01_sen_cim01_isp01_pym01_show_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_4xOVX3C_SYNC_RX1_cpe01_sen_cim01_isp01_pym01_show_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_4xOVX3C_SYNC_RX1_cpe01_sen_cim01_isp01_pym01_show_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Jetour 3v sensor case： 3V_2xOVX8B_1xOVX3C_RX0_SYNC
elif test "$first_arg" == "3V_2xOVX8B_1xOVX3C_RX0_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/3V_2xOVX8B_1xOVX3C_RX0_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/3V_2xOVX8B_1xOVX3C_RX0_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1072 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Jetour 5v sensor case： 5V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1
elif test "$first_arg" == "BU_FPGA_Scenario_5V_cpe01_sen_cim01_isp01_pym01_show_Jetour"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/5V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_SYNC_with_pipe_Jetour/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/5V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_SYNC_with_pipe_Jetour/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1078 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Jetour 5v sensor case： 5V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1
elif test "$first_arg" == "5V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/5V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/5V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1078 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 5v sensor case： 5V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1
elif test "$first_arg" == "BU_FPGA_Scenario_5V_cpe01_sen_cim01_isp01_pym01_show"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/5V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_SYNC_with_pipe/hb_j6dev.json"
	vpm_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/5V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_SYNC_with_pipe/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1078 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_show_bosch"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe_bosch/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe_bosch/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1087 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe_bosch_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe_bosch_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe_bosch_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1087 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi	
elif test "$first_arg" == "7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1087 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_codec_show"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_show/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1087 -j 1087 \
	--gtest_filter=VpmCodecTest.evm_mul_vpm_vpu_h265_emmc
	fi
elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_bpu_show"; then
	export CAM_CONFIG_SELECT=config_30fps
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_show_512x512_right_index/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1087 -o 1087 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_ynr1_pym01"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_ynr1_pym01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -e 0 -M 1087 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_test"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 2 -M 1087 -o 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "7V_cpe01_sen_cim014_isp01_pym014_performance_time"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/7V_cpe01_sen_cim014_isp01_pym014_performance/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/7V_cpe01_sen_cim014_isp01_pym014_performance/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 127 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi



elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_galaxy"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_galaxy/7V_2xAR0820_1xAR0233_RX0_4xOVX3C_RX1_SYNC_with_pipe/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 2 -M 1087 -o 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01"; then
	CAM_CONFIG_SELECT=config_30fps
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_evm/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 2 -M 1087 -o 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_ynr01_pym01"; then
	CAM_CONFIG_SELECT=config_30fps
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_evm/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_ynr01_pym01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 2 -M 1087 -o 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_bpu"; then
	CAM_CONFIG_SELECT=config_30fps
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_evm/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_show_512x512_evm/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 0 -e 0 -M 1087 -o 1087 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi




elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_test_stp_if_err"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 2 -M 1087 -o 0 -W 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_test_sleep100ms"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 2 -M 1087 -o 0 -J 100000 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#7v rx1 + rx4
elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe014_sen_cim14_isp01_pym01_bpu_show_512x512"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/7V_2xOVX8B_1xOVX3C_RX1_4xOVX3C_RX4/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe014_sen_cim14_isp01_pym01_bpu_show_512x512/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json} \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 127 -o 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi


#7v rx1 + rx4 + bpu
elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe014_sen_cim14_isp01_pym01_bpu_show_512x512_bpu"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/7V_2xOVX8B_1xOVX3C_RX1_4xOVX3C_RX4/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe014_sen_cim14_isp01_pym01_bpu_show_512x512/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 127 -o 127 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe014_sen_cim14_isp01_pym01_bpu_show_512x512"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/7V_2xOVX8B_1xOVX3C_RX1_4xOVX3C_RX4/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe014_sen_cim14_isp01_pym01_bpu_show_512x512/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1 -o 1 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe014_sen_cim14_isp01_pym01_bpu_show_512x512_codec"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/7V_2xOVX8B_1xOVX3C_RX1_4xOVX3C_RX4/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe014_sen_cim14_isp01_pym01_bpu_show_512x512/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 127 -j 127 \
	--gtest_filter=VpmCodecTest.evm_mul_vpm_vpu_h265_emmc
	fi

#7v rx1 + rx4 real
elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe014_sen_cim14_isp01_pym01_bpu_show_512x512_pipe_real"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/7V_2xOVX8B_1xOVX3C_RX1_4xOVX3C_RX4/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe014_sen_cim14_isp01_pym01_bpu_show_512x512_pipe_real/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 127 -o 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi



#BU 11v sensor case
elif test "$first_arg" == "BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 11v sensor case
elif test "$first_arg" == "BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show_J6"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show_J6/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show_J6/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 11v sensor case
elif test "$first_arg" == "BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show_J6_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show_J6_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show_J6_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 8v sensor case:8V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_3xISX031_RX4
elif test "$first_arg" == "BU_FPGA_Scenario_8V_cpe014_sen_cim014_isp01_pym014_show"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/8V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe/hb_j6dev.json"
	vpm_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/8V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe/vpm_config.json"
	#vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1910 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#Jetour 3v sensor case:3V_3xISX031_RX4
elif test "$first_arg" == "BU_FPGA_Scenario_3V_cpe4_sen_cim4_pym4_show_Jetour"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/3V_3xISX031_SYNC_RX4_SYNC_with_pipe_Jetour/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/3V_3xISX031_SYNC_RX4_SYNC_with_pipe_Jetour/vpm_config.json"
	#vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 832 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#Jetour 3v sensor case:3V_3xISX031_RX4
elif test "$first_arg" == "BU_FPGA_Scenario_3V_cpe4_sen_cim4_pym4_show_Jetour_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/3V_3xISX031_SYNC_RX4_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/3V_3xISX031_SYNC_RX4_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	#vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 832 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Jetour 1v sensor case:1V_1xISX031_SYNC_RX4_SYNC_with_pipe_Jetour_midtrim
elif test "$first_arg" == "1V_1xISX031_SYNC_RX4_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/1V_1xISX031_SYNC_RX4_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/1V_1xISX031_SYNC_RX4_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 256 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Jetour 1v sensor case:1V_1xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim
elif test "$first_arg" == "1V_1xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/1V_1xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/1V_1xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 2 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Jetour 1v sensor case:1V_1xOVX8B_RX0_SYNC_with_pipe_Jetour_midtrim
elif test "$first_arg" == "1V_1xOVX8B_RX0_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/1V_1xOVX8B_RX0_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/1V_1xOVX8B_RX0_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 32 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Jetour 1v sensor case:1V_1xIMX728_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim
elif test "$first_arg" == "1V_1xIMX728_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/1V_1xIMX728_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/1V_1xIMX728_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 32 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Jetour 8v sensor case:8V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_3xISX031_RX4
elif test "$first_arg" == "BU_FPGA_Scenario_8V_cpe014_sen_cim014_isp01_pym014_show_Jetour"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/8V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe_Jetour/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/8V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe_Jetour/vpm_config.json"
	#vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1910 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Jetour 8v sensor case:8V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_3xISX031_RX4
elif test "$first_arg" == "8V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/8V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/8V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	#vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1910 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Jetour 10v sensor case:10V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_3xISX031_RX4_SYNC
elif test "$first_arg" == "10V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/10V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/10V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	#vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1919 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Bosch 4v sensor case: 4V_4xISX031_RX4_SYNC_with_pipe
elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe4_sen_cim4_pym4_show_bosch"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/4V_4xISX031_RX4_SYNC_with_pipe_bosch/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/4V_4xISX031_RX4_SYNC_with_pipe_bosch/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 960 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Bosch 4v sensor case: 4V_4xISX031_RX4_SYNC_with_pipe
elif test "$first_arg" == "4V_4xISX031_RX4_SYNC_with_pipe_bosch_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/4V_4xISX031_RX4_SYNC_with_pipe_bosch_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/4V_4xISX031_RX4_SYNC_with_pipe_bosch_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 960 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "4V_4xISX031_RX4_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/4V_4xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/4V_4xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 960 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show_bosch"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch/vpm_config.json"
	#vpm_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch_midtrim/vpm_config.json"
	#vpm_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	#vpm_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 11v sensor case
elif test "$first_arg" == "Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_evm/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
	echo "Run $first_arg"
		func_kill_start ${p_kill_cnt} 20000 1 Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#BU 11v sensor case
elif test "$first_arg" == "Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_recovery"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
	echo "Run $first_arg"
		func_kill_start ${p_kill_cnt} 20000 1 Evm_BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym &

	sleep 4
	i2ctransfer -y -f 0 w3@0x41 0x0 0x02 0x03
	sleep 0.05
	i2ctransfer -y -f 0 w3@0x41 0x0 0x02 0x43
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x03
	sleep 0.05
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x43
	i2ctransfer -y -f 3 w3@0x41 0x0 0x02 0x03
	sleep 0.05
	i2ctransfer -y -f 3 w3@0x41 0x0 0x02 0x43
	sleep 1
	i2ctransfer -y -f 0 w3@0x41 0x0 0x02 0x03
	sleep 0.05
	i2ctransfer -y -f 0 w3@0x41 0x0 0x02 0x43
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x03
	sleep 0.05
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x43
	i2ctransfer -y -f 3 w3@0x41 0x0 0x02 0x03
	sleep 0.05
	i2ctransfer -y -f 3 w3@0x41 0x0 0x02 0x43
	sleep 10
	fi

#BU 4v sensor case
elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_evm_recovery"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_evm/4V_4xOVX3C_RX1_SYNC/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_ddr_isp1_pym1_mode1/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 15  -S 1 -e 0  -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym &

	sleep 3
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x03
	sleep 0.05
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x43
	i2ctransfer -y -f 2 w3@0x42 0x0 0x02 0x03
	sleep 0.05
	i2ctransfer -y -f 2 w3@0x42 0x0 0x02 0x43
	sleep 1
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x03
	sleep 0.05
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x43
	i2ctransfer -y -f 2 w3@0x42 0x0 0x02 0x03
	sleep 0.05
	i2ctransfer -y -f 2 w3@0x42 0x0 0x02 0x43
	sleep 10
	fi

#BU 1v sensor x3c case evm
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe1_sen_x3c_cim1_isp1_pym1_mode2_evm_recovery"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_evm/1V_OVX3C_RX1/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe1_sen_x3c_cim1_isp1_pym1_mode2/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 1  -S 1 -e 0  -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym &

	sleep 3
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x03
	sleep 0.05
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x43
	sleep 1
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x03
	sleep 0.05
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x43
	sleep 10
	fi

#BU 1v sensor x3c case evm
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe1_sen_x3c_cim1_isp1_ddr_pym1_mode2_evm_recovery"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_evm/1V_OVX3C_RX1/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe1_sen_x3c_cim1_isp1_ddr_pym1_mode2/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 1  -S 1 -e 0  -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym &

	sleep 3
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x03
	sleep 0.05
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x43
	sleep 1
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x03
	sleep 0.05
	i2ctransfer -y -f 2 w3@0x41 0x0 0x02 0x43
	sleep 10
	fi
#BU HK 11v sensor case
elif test "$first_arg" == "Matrix_BU_Scenario_11V_HK_cpe014_sen_cim014_isp01_pym014"; then
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_HK_SYNC_with_pipe/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/Matrix_BU_Scenario_11V_HK_cpe014_sen_cim014_isp01_pym014/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
	echo "Run $first_arg"
		func_kill_start ${p_kill_cnt} 20000 1 Matrix_BU_Scenario_11V_HK_cpe014_sen_cim014_isp01_pym014
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#########################################################################################################################################################
#testpattern for BU scenario
elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe14_tp_cim4_ddr_isp1_pym1_corss14"; then
	cam_json=
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe14_tp_cim4_ddr_isp1_pym1_corss14/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  -r ${p_run_time} -d ${p_dump}  -M 32 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe14_tp_cim4_ddr_ynr1_2d_pym1_corss14"; then
	cam_json=
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe14_tp_cim4_ddr_ynr1_2d_pym1_corss14/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  -r ${p_run_time} -d ${p_dump}  -M 32 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe14_tp_cim4_ddr_ynr1_disable_pym1_corss14"; then
	cam_json=
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe14_tp_cim4_ddr_ynr1_disable_pym1_corss14/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  -r ${p_run_time} -d ${p_dump}  -M 32 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "BU_FPGA_Scenario_1V_cpe14_tp_cim4_ddr_isp1_pym1_corss14_bpu"; then
	cam_json=
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe14_tp_cim4_ddr_isp1_pym1_corss14_512x512/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  -r ${p_run_time} -d ${p_dump}  -M 32 -e 0 -o 32 \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "BU_FPGA_Scenario_3V_cpe01_tp_cim0_isp01_pym01_corss01_mixsize"; then
	cam_json=
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_3V_cpe01_tp_cim0_isp01_pym01_corss01_mixsize/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  -r ${p_run_time} -d ${p_dump}  -M 1072 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "BU_FPGA_Scenario_JZ_3V_cpe04_tp_cim04_isp0_pym04_corss04_mixsize"; then
	cam_json=
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_JZ_3V_cpe04_tp_cim04_isp0_pym04_corss04_mixsize/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json} -r ${p_run_time} -d ${p_dump}  -M 1072 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe1_tp_cim1_isp1_pym1_mode1_bpu"; then
	cam_json=
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe1_tp_cim1_isp1_pym1_mode1_512x512/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-r ${p_run_time} -d ${p_dump}  -M 15 -o 15 -e 0  \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe1_tp_cim1_isp1_pym1_mode1"; then
	cam_json=
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe1_tp_cim1_isp1_pym1_mode1/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe1_tp_cim1_isp1_pym1_mode1_codec"; then
	cam_json=
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe1_tp_cim1_isp1_pym1_mode1/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=100" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-r ${p_run_time} -d ${p_dump} -S 0 -e 0 -M 3 -j 3 \
	--gtest_filter=VpmCodecTest.evm_mul_vpm_vpu_h265_emmc
	fi

elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_tp_cim01_isp01_pym01"; then
	cam_json=
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_tp_cim01_isp01_pym01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-r ${p_run_time} -d ${p_dump}  -M 1087 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_tp_cim01_isp01_pym01_show"; then
	cam_json=
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_tp_cim01_isp01_pym01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1087 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_tp_cim01_isp01_pym01_codec_show"; then
	cam_json=
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_tp_cim01_isp01_pym01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1087 -j 1087 \
	--gtest_filter=VpmCodecTest.evm_mul_vpm_vpu_h265_emmc
	fi

elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_tp_cim01_isp01_pym01_bpu_show"; then
	cam_json=
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_7V_cpe01_tp_cim01_isp01_pym01_512x512/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1087 -o 1087 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe4_tp_cim4_ddr_pym4_1080p"; then
	cam_json=
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_4V_cpe4_tp_cim4_ddr_pym4_1080p/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  -r ${p_run_time} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_killstart"; then
	func_parse_params "-r=30" "-d=0" "$@"
	func_kill_start ${p_kill_cnt} 20000 1 Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01 $(func_get_params)

elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_evm_killstart"; then
	func_parse_params "-r=30" "-d=0" "$@"
	func_kill_start ${p_kill_cnt} 20000 1 BU_FPGA_Scenario_4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1_evm $(func_get_params)

elif test "$first_arg" == "BU_Scenario_1V_cpe0_sen_cim0_isp0_pym0_1080p_passthrough_killstart"; then
	func_parse_params "-r=30" "-d=0" "$@"
	func_kill_start ${p_kill_cnt} 20000 1 BU_Scenario_1V_cpe0_sen_cim0_isp0_pym0_1080p_passthrough $(func_get_params)

elif test "$first_arg" == "Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_pause_resume"; then
	CAM_CONFIG_SELECT=config_30fps
	cam_json="/app/testcase/S10_Camera/testsuite/cfg/case_evm/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/Evm_BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   -u 1\
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 2 -M 1087 -o 0 -k 0\
	--gtest_filter=VpmScenarioTest.multi_streams_pym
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


