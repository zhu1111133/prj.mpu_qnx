#!/bin/bash
source /system/tools/S09_VPS/scripts/bosch_j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
second_arg=$2 #获取第二个参数
cam_json="null"
vpm_json="null"
shift 1	#pop出第一个参数

if test "$first_arg" == "BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p_J6_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p_J6_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_1080p_J6_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r 1000 -d ${p_dump}  -M 15  -S 1 -e 0  -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 7v sensor case
elif test "$first_arg" == "BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_show_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_show_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/BU_FPGA_Scenario_7V_cpe01_sen_cim01_isp01_pym01_show_midtrim/vpm_config.json"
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
	cam_json="/system/tools/S09_VPS/cfg/BU_FPGA_Scenario_3V_2xOVX8B_1xOVX3C_SYNC_RX0_cpe01_sen_cim01_isp01_pym01_show_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/BU_FPGA_Scenario_3V_2xOVX8B_1xOVX3C_SYNC_RX0_cpe01_sen_cim01_isp01_pym01_show_midtrim/vpm_config.json"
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
	cam_json="/system/tools/S09_VPS/cfg/3V_2xIMX728_1xIMX623_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/3V_2xIMX728_1xIMX623_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1072 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 1V_1xIMX728_RX0_SYNC_with_pipe_Zeekr_LCE_midtrim sensor case
elif test "$first_arg" == "1V_1xIMX728_RX0_SYNC_with_pipe_Zeekr_LCE_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/1V_1xIMX728_RX0_SYNC_with_pipe_Zeekr_LCE_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/1V_1xIMX728_RX0_SYNC_with_pipe_Zeekr_LCE_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 32 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 1V_1xIMX728_LINK1_RX0_SYNC_with_pipe_Zeekr_LCE_midtrim sensor case
elif test "$first_arg" == "1V_1xIMX728_LINK1_RX0_SYNC_with_pipe_Zeekr_LCE_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/1V_1xIMX728_LINK1_RX0_SYNC_with_pipe_Zeekr_LCE_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/1V_1xIMX728_LINK1_RX0_SYNC_with_pipe_Zeekr_LCE_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1024 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 1V_1xOVX8B_LINK2_SYNC_with_pipe_Zeekr_LCE_midtrim sensor case
elif test "$first_arg" == "1V_1xOVX8B_LINK2_SYNC_with_pipe_Zeekr_LCE_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/1V_1xOVX8B_LINK2_SYNC_with_pipe_Zeekr_LCE_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/1V_1xOVX8B_LINK2_SYNC_with_pipe_Zeekr_LCE_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 16 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 1V_1xOVX3J_LINK2_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim sensor case
elif test "$first_arg" == "1V_1xOVX3J_LINK2_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/1V_1xOVX3J_LINK2_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/1V_1xOVX3J_LINK2_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 16 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 1V_1xOVX3C_LINK2_RX0_SYNC_with_pipe_Dongfeng_midtrim sensor case
elif test "$first_arg" == "1V_1xOVX3C_LINK2_RX0_SYNC_with_pipe_Dongfeng_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/1V_1xOVX3C_LINK2_RX0_SYNC_with_pipe_Dongfeng_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/1V_1xOVX3C_LINK2_RX0_SYNC_with_pipe_Dongfeng_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 16 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 1V_1xOVX8B_LINK0_SYNC_with_pipe_Zeekr_LCE_midtrim sensor case
elif test "$first_arg" == "1V_1xOVX8B_LINK0_SYNC_with_pipe_Zeekr_LCE_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/1V_1xOVX8B_LINK0_SYNC_with_pipe_Zeekr_LCE_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/1V_1xOVX8B_LINK0_SYNC_with_pipe_Zeekr_LCE_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 16 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "1V_1xOVX8D_RX0_SYNC_with_pipe_Dongfeng_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/1V_1xOVX8D_RX0_SYNC_with_pipe_Dongfeng_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/1V_1xOVX8D_RX0_SYNC_with_pipe_Dongfeng_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 32 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 2V_2xIMX728_RX0_SYNC_with_pipe_Zeekr_LCE_midtrim sensor case
elif test "$first_arg" == "2V_2xIMX728_RX0_SYNC_with_pipe_Zeekr_LCE_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/2V_2xIMX728_RX0_SYNC_with_pipe_Zeekr_LCE_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/2V_2xIMX728_RX0_SYNC_with_pipe_Zeekr_LCE_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1056 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 2V_2xOVX8D_RX0_SYNC_with_pipe_Dongfeng_midtrim sensor case
elif test "$first_arg" == "2V_2xOVX8D_RX0_SYNC_with_pipe_Dongfeng_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/2V_2xOVX8D_RX0_SYNC_with_pipe_Dongfeng_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/2V_2xOVX8D_RX0_SYNC_with_pipe_Dongfeng_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1056 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 3V_2xIMX728_1xOVX8B_SYNC_with_pipe_Zeekr_LCE_midtrim sensor case
elif test "$first_arg" == "3V_2xIMX728_1xOVX8B_SYNC_with_pipe_Zeekr_LCE_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/3V_2xIMX728_1xOVX8B_SYNC_with_pipe_Zeekr_LCE_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/3V_2xIMX728_1xOVX8B_SYNC_with_pipe_Zeekr_LCE_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1072 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 3V_2xIMX728_1xOVX3J_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim sensor case
elif test "$first_arg" == "3V_2xIMX728_1xOVX3J_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/3V_2xIMX728_1xOVX3J_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/3V_2xIMX728_1xOVX3J_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1072 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "3V_2xOVX8D_1xOVX3C_RX0_SYNC_with_pipe_Dongfeng_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/3V_2xOVX8D_1xOVX3C_RX0_SYNC_with_pipe_Dongfeng_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/3V_2xOVX8D_1xOVX3C_RX0_SYNC_with_pipe_Dongfeng_midtrim/vpm_config.json"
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
	cam_json="/system/tools/S09_VPS/cfg/BU_FPGA_Scenario_4V_4xOVX3C_SYNC_RX1_cpe01_sen_cim01_isp01_pym01_show_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/BU_FPGA_Scenario_4V_4xOVX3C_SYNC_RX1_cpe01_sen_cim01_isp01_pym01_show_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "4V_4xOVX3C_RX1_SYNC_with_pipe_Dongfeng_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/4V_4xOVX3C_RX1_SYNC_with_pipe_Dongfeng_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/4V_4xOVX3C_RX1_SYNC_with_pipe_Dongfeng_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "4V_4xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/4V_4xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/4V_4xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "4V_4xOVX3J_RX1_SYNC_with_pipe_Zeekr_Desay_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/4V_4xOVX3J_RX1_SYNC_with_pipe_Zeekr_Desay_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/4V_4xOVX3J_RX1_SYNC_with_pipe_Zeekr_Desay_midtrim/vpm_config.json"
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
	cam_json="/system/tools/S09_VPS/cfg/3V_2xOVX8B_1xOVX3C_RX0_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/3V_2xOVX8B_1xOVX3C_RX0_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1072 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Jetour 5v sensor case： 5V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1
elif test "$first_arg" == "5V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/5V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/5V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1078 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe_bosch_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe_bosch_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe_bosch_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1087 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi	
elif test "$first_arg" == "7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1087 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#BU 11v sensor case
elif test "$first_arg" == "BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show_J6_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show_J6_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show_J6_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Jetour 3v sensor case:3V_3xISX031_RX4
elif test "$first_arg" == "BU_FPGA_Scenario_3V_cpe4_sen_cim4_pym4_show_Jetour_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/3V_3xISX031_SYNC_RX4_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/3V_3xISX031_SYNC_RX4_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	#vpm_json="/system/tools/S09_VPS/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show/vpm_config.json"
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
	cam_json="/system/tools/S09_VPS/cfg/1V_1xISX031_SYNC_RX4_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/1V_1xISX031_SYNC_RX4_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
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
	cam_json="/system/tools/S09_VPS/cfg/1V_1xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/1V_1xOVX3C_RX1_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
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
	cam_json="/system/tools/S09_VPS/cfg/1V_1xOVX8B_RX0_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/1V_1xOVX8B_RX0_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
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
	cam_json="/system/tools/S09_VPS/cfg/1V_1xIMX728_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/1V_1xIMX728_RX0_SYNC_with_pipe_Zeekr_Desay_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 32 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Jetour 8v sensor case:8V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_3xISX031_RX4
elif test "$first_arg" == "8V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/8V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/8V_2xOVX8B_1xOVX3C_RX0_2xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	#vpm_json="/system/tools/S09_VPS/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show/vpm_config.json"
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
	cam_json="/system/tools/S09_VPS/cfg/10V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/10V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_3xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	#vpm_json="/system/tools/S09_VPS/cfg/BU_FPGA_Scenario_11V_cpe014_sen_cim014_isp01_pym014_show/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1919 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#Bosch 4v sensor case: 4V_4xISX031_RX4_SYNC_with_pipe
elif test "$first_arg" == "4V_4xISX031_RX4_SYNC_with_pipe_bosch_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/4V_4xISX031_RX4_SYNC_with_pipe_bosch_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/4V_4xISX031_RX4_SYNC_with_pipe_bosch_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 960 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "4V_4xOVX3J_RX4_SYNC_with_pipe_Dongfeng_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/4V_4xOVX3J_RX4_SYNC_with_pipe_Dongfeng_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/4V_4xOVX3J_RX4_SYNC_with_pipe_Dongfeng_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 960 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "4V_4xOVX3J_RX4_SYNC_with_pipe_Zeekr_Desay_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/4V_4xOVX3J_RX4_SYNC_with_pipe_Zeekr_Desay_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/4V_4xOVX3J_RX4_SYNC_with_pipe_Zeekr_Desay_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 960 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "4V_4xISX031_RX4_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/4V_4xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/4V_4xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 960 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "4V_4xISX031_RX4_SYNC_with_pipe_Zeekr_LCE_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/4V_4xISX031_RX4_SYNC_with_pipe_Zeekr_LCE_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/4V_4xISX031_RX4_SYNC_with_pipe_Zeekr_LCE_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 960 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "7V_2xIMX728_1xOVX8B_RX0_4xISX031_RX4_SYNC_with_pipe_Zeekr_LCE_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/7V_2xIMX728_1xOVX8B_RX0_4xISX031_RX4_SYNC_with_pipe_Zeekr_LCE_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/7V_2xIMX728_1xOVX8B_RX0_4xISX031_RX4_SYNC_with_pipe_Zeekr_LCE_midtrim/vpm_config.json"
	#vpm_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 2032 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "7V_2xIMX728_1xOVX3J_RX0_4xOVX3J_RX4_SYNC_with_pipe_Zeekr_DESAY_midtrim_with_emb"; then
	cam_json="/system/tools/S09_VPS/cfg/7V_2xIMX728_1xOVX3J_RX0_4xOVX3J_RX4_SYNC_with_pipe_Zeekr_DESAY_midtrim_with_emb/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/7V_2xIMX728_1xOVX3J_RX0_4xOVX3J_RX4_SYNC_with_pipe_Zeekr_DESAY_midtrim_with_emb/vpm_config.json"
	#vpm_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 1927 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch_midtrim/vpm_config.json"
	#vpm_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "11V_2xOVX8D_1xOVX3C_RX0_4xOVX3C_RX1_4xOVX3J_RX4_SYNC_with_pipe_Dongfeng_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/11V_2xOVX8D_1xOVX3C_RX0_4xOVX3C_RX1_4xOVX3J_RX4_SYNC_with_pipe_Dongfeng_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/11V_2xOVX8D_1xOVX3C_RX0_4xOVX3C_RX1_4xOVX3J_RX4_SYNC_with_pipe_Dongfeng_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "11V_2xIMX728_1xOVX3J_RX0_4xOVX3J_RX1_4xOVX3J_RX4_SYNC_with_pipe_Zeekr_Desay_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/11V_2xIMX728_1xOVX3J_RX0_4xOVX3J_RX1_4xOVX3J_RX4_SYNC_with_pipe_Zeekr_Desay_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/11V_2xIMX728_1xOVX3J_RX0_4xOVX3J_RX1_4xOVX3J_RX4_SYNC_with_pipe_Zeekr_Desay_midtrim/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
elif test "$first_arg" == "11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_Jetour_midtrim"; then
	cam_json="/system/tools/S09_VPS/cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/hb_j6dev.json"
	vpm_json="/system/tools/S09_VPS/cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_Jetour_midtrim/vpm_config.json"
	#vpm_json="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_with_pipe_bosch/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r 1000 -d ${p_dump} -S 1 -e 0 -M 2047 -k 0 \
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


