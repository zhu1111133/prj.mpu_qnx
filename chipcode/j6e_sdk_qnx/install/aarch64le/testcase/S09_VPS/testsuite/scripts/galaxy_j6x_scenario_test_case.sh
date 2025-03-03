#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
second_arg=$2 #获取第二个参数
cam_json="null"
vpm_json="null"
shift 1	#pop出第一个参数
DIS_BIN_DIR=/app/sample/S83_Sample/S83E04_Module/display_sample/bin/

#4v sensor x3c case
if test "$first_arg" == "4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/4V_cpe1_sen_x3c_cim1_isp1_pym1_mode1/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 15  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#3v sensor 2*AR0820+AR0233 case
elif test "$first_arg" == "3V_cpe01_sen_cim0_isp01_pym01_corss01_mixsize"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/3V_cpe01_sen_cim0_isp01_pym01_corss01_mixsize/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/3V_cpe01_sen_cim0_isp01_pym01_corss01_mixsize/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}  -r ${p_run_time} -d ${p_dump}  -M 7  -S 1 -e 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi


#7v sensor case
elif test "$first_arg" == "7V_cpe01_sen_cim01_isp01_pym01"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/7V_cpe01_sen_cim01_isp01_pym01/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/7V_cpe01_sen_cim01_isp01_pym01/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 2 -M 127 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#7v sensor case with real pipe
elif test "$first_arg" == "7V_cpe01_sen_cim01_isp01_pym01_real"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/7V_cpe01_sen_cim01_isp01_pym01_real/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/7V_cpe01_sen_cim01_isp01_pym01_real/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1087 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
	
#7v sensor case with real pipe codec
elif test "$first_arg" == "7V_cpe01_sen_cim01_isp01_pym01_real_512x512_codec"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/7V_cpe01_sen_cim01_isp01_pym01_real_512x512/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/7V_cpe01_sen_cim01_isp01_pym01_real_512x512/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump}  -S 0 -e 0 -M 1087 -j 1087 -E 1 \
	--gtest_filter=VpmCodecTest.evm_mul_vpm_vpu_h265_emmc
	fi	

#7v sensor case with real pipe bpu
elif test "$first_arg" == "7V_cpe01_sen_cim01_isp01_pym01_real_512x512_bpu"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/7V_cpe01_sen_cim01_isp01_pym01_real_512x512/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/7V_cpe01_sen_cim01_isp01_pym01_real_512x512/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-O "/app/testcase/S09_VPS/testsuite/res/fcos.hbm" \
	-r ${p_run_time} -d ${p_dump}  -S 0 -e 0 -M 1087 -o 1087 -k 0  \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
	
#7v sensor case with real pipe init_start_stop_deinit
elif test "$first_arg" == "7V_cpe01_sen_cim01_isp01_pym01_real_init_start_stop_deinit"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/7V_cpe01_sen_cim01_isp01_pym01_real/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/7V_cpe01_sen_cim01_isp01_pym01_real/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-l=5" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time}  -l ${p_loop} -d ${p_dump} -S 1 -e 0 -M 1087 \
	--gtest_filter=VpmScenarioTest.multi_init_start_stop_deinit_service
	fi	


#9v scenario 7v sensor case with 2v loopback
elif test "$first_arg" == "9V_cpe01_sen_cim01_isp01_pym01_loopback"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/9V_cpe01_sen_cim01_isp01_pym01_loopback/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/9V_cpe01_sen_cim01_isp01_pym01_loopback/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 50239 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#9v scenario 7v sensor case with 2v loopback start stop
elif test "$first_arg" == "9V_cpe01_sen_cim01_isp01_pym01_loopback_start_stop"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/9V_cpe01_sen_cim01_isp01_pym01_loopback/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/9V_cpe01_sen_cim01_isp01_pym01_loopback/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "-vio_rstart=5" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 50239 -X ${p_vio_start_stop} -x ${p_vio_start_stop} -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi


#9v scenario 7v sensor case with 2v loopback kill loop
elif test "$first_arg" == "9V_cpe01_sen_cim01_isp01_pym01_loopback_kill_loop"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/9V_cpe01_sen_cim01_isp01_pym01_loopback/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/9V_cpe01_sen_cim01_isp01_pym01_loopback/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
	echo "Run $first_arg"
		func_kill_start ${p_kill_cnt} 20000 1 9V_cpe01_sen_cim01_isp01_pym01_loopback_kill_loop
	fi	
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 50239 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#4V_4xRAW_RX0_TP scenario
elif test "$first_arg" == "4V_4xRAW_RX0_TP"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/4V_4xRAW_RX0_TP/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/4V_4xRAW_RX0_TP/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#4V_4xRAW_RX1_TP scenario
elif test "$first_arg" == "4V_4xRAW_RX1_TP"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/4V_4xRAW_RX1_TP/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/4V_4xRAW_RX1_TP/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 240 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#8V_4xRAW_RX01_TP scenario
elif test "$first_arg" == "8V_4xRAW_RX01_TP"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/8V_4xRAW_RX01_TP/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/8V_4xRAW_RX01_TP/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 255 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "display_loopback_sample_tx01"; then
	echo "Run $first_arg"
	func_parse_params "-l=5" "-r=10" "-d=0" "$@"

    ${DIS_BIN_DIR}display_sample -d 3 -D 0 -l ${p_loop} -L 1 -m 49152 \
    -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/idu01_plane1_nv12_csi01_yuv422_max9295_max9296_rx4_1080p_30fps/ \
    -p /app/sample/S83_Sample/S83E04_Module/display_sample/res/nv16_1920x1080.yuv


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


