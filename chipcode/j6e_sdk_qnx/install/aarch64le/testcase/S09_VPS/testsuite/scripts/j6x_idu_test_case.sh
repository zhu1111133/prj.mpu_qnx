#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
shift 1	#pop出第一个参数
export LOGLEVEL=3

if test "$first_arg" == "hbn_4v_cpe4_ddr_gdc_stitch_idu_mipitx_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 hbn_4v_cpe4_ddr_gdc_stitch_idu_mipitx_1080p
	else
		${COMMON_DIR}/vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/vnode_hbn_4v_cpe4_ddr_gdc_sth_idu_mipitx_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump} -S 0 -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" --gtest_filter=VpmIduTest.vpf_gdc_sth_idu_mipitx_test
	fi

elif test "$first_arg" == "hbn_ddr_pym_idu_mipitx_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 hbn_ddr_pym_idu_mipitx_1080p
	else
		${COMMON_DIR}/vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/vnode_hbn_ddr_pym_idu_mipitx_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump} -S 0  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" --gtest_filter=VpmIduTest.vpf_pym_idu_mipitx_test
	fi

elif test "$first_arg" == "hbn_ddr_gdc_idu_mipitx_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 hbn_ddr_gdc_idu_mipitx_1080p
	else
		${COMMON_DIR}/vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/vnode_hbn_4v_cpe4_ddr_gdc_idu_mipitx_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump}  -S 0 -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" --gtest_filter=VpmIduTest.vpf_gdc_sth_idu_mipitx_test
	fi

elif test "$first_arg" == "vapi_ddr_pym_idu_mipitx_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=1000" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 vapi_ddr_pym_idu_mipitx_1080p
	else
		${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/vnode_hbn_ddr_pym_idu_mipitx_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump} -S 0 --gtest_filter=VpmPymTest.feedback_pym_idu_bind
	fi

elif test "$first_arg" == "vapi_ddr_pym_idu_mipitx1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 vapi_ddr_pym_idu_mipitx_1080p
	else
		${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/vnode_hbn_ddr_pym_idu_mipitx1_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump} -S 0 --gtest_filter=VpmPymTest.feedback_pym_idu_bind
	fi

elif test "$first_arg" == "vapi_ddr_pym_send_idu_mipitx_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 vapi_ddr_pym_send_idu_mipitx_1080p
	else
		${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/vnode_hbn_pym_send_idu_mipitx_1080p/vpm_config.json"  \
		-y "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/vnode_hbn_pym_send_idu_mipitx_1080p/idu_config.json"	\
		-l ${p_loop} -d ${p_dump} -S 0 --gtest_filter=VpmPymTest.feedback_pym_feedback_idu
	fi
elif test "$first_arg" == "vapi_ddr_pym_send_idu_wb_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 vapi_ddr_pym_send_idu_wb_480p
	else
		${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/vnode_hbn_pym_send_idu_wb_480p/vpm_config.json"  \
		-y "/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/vnode_hbn_pym_send_idu_wb_480p/idu_config.json"	\
		-z "/app/testcase/S09_VPS/testsuite/res/480p.yuv" \
		-l ${p_loop} -d ${p_dump} -S 0 --gtest_filter=VpmPymTest.feedback_pym_feedback_idu
	fi

elif test "$first_arg" == "BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_idu_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=1000" "-d=0" "$@"
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_idu_1080p/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/BU_FPGA_Scenario_4V_cpe4_sen_cim4_ddr_pym4_idu_1080p/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 15  -S 1 -e 0  -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "7V_bind_idu"; then
	CAM_CONFIG_SELECT=config_30fps
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/7V_bind_idu/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/idu_hbn_cfg/7V_bind_idu/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 2 -M 1087 -o 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

fi