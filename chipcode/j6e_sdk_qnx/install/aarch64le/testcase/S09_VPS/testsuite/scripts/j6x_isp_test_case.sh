#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun
p_vpm_file=
p_cam_file=
p_mount_dir="/tmp/isp_json"
p_pid=$$
p_mount_flag=0
p_kill_time=5000 #ms
api_list=("vapi" "hbn")
ret=0
p_raw_file_4k="/app/testcase/S09_VPS/testsuite/res/4k.raw"
p_raw_file_4k_raw16="/app/testcase/S09_VPS/testsuite/res/4k_raw16.raw"
p_raw_file_1080p="/app/testcase/S09_VPS/testsuite/res/1080p.raw"
p_raw_file_1080p_raw16="/app/testcase/S09_VPS/testsuite/res/1080p_raw16.raw"
p_raw_file_min="/app/testcase/S09_VPS/testsuite/res/minsize.raw"

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
shift 1	#pop出第一个参数

yuv420_md5=86b823eb76f33dc37dd20e49880520c2
yuv422_md5=3e014e52af842481efd74566dbabff6d
yuv444_md5=d841cf0fe4f5b4b2ac98e7d8333c053b
rgb888_md5=9f59499591a369bb8805c1b84f0b8706

raw8_md5=e176147c28436eb920c2e4646c2c3ea4
raw10_md5=2e8345df4e46b60b7978928308e7054c
raw12_md5=2f671c561707764f603bb91b6c40cc02
raw16_md5=d8a2940fb0c19e472785772e7b29ddd2
raw24_md5=60c21e643cd82bd75a7aaa9003d49429

function file_mount() {
	if [ ${p_pid} -ne ${p_major_pid} ]; then
		return 1
	fi

	if [ -z "$1" ] || [ ! -e $1 ] || [ "${1:0:1}" != "/" ]; then
		echo File not exit!!!!!
		return 1
	fi

	if [ ${p_mount_flag} -eq 1 ]; then
		return 1
	fi

	dir=`dirname $1`
	#0 indicates has been mounted
	mountpoint -q ${dir}
	if [ $? -eq 0 ]; then
		echo ==========${dir} is a mountpoint
		return 0
	fi

	mount_dir=${p_mount_dir}${dir}
	mkdir -p ${mount_dir}
	cp -f ${dir}/* ${mount_dir}
	busybox mount ${mount_dir} ${dir}
	p_mount_flag=1
	echo ==========mount $mount_dir to $dir
	return 0
}

function file_umount() {
	if [ ${p_pid} -ne ${p_major_pid} ]; then
		return 1
	fi

	if [ ${p_mount_flag} -eq 0 ]; then
		return 1
	fi

	if [ -z "$1" ] || [ ! -e $1 ] || [ "${1:0:1}" != "/" ]; then
		return 1
	fi
	dir=`dirname $1`
	umount $dir
	rm -rf $p_mount_dir
	p_mount_flag=0
	echo ==========umount $dir rm $p_mount_dir
	return 0
}

function cleanup {
	file_umount ${p_vpm_file} &
	trap - INT
	# func_clear_process 5
	wait $!
}

trap cleanup INT EXIT

function json_setval() {
	if [ ! -f "$1" ]; then
		echo "=====================Error: json file $1 does not exist."
		return 1
	fi

	if [ -z "$3" ]; then
		return 0
	fi
	file_mount $1
	sed -i "s/\"$2\":\s*[0-9]*/\"$2\": $3/g" $1
	output=$(grep "\"$2\": $3" $1)
	if [ -n "$output" ]; then
		echo "$1 replaced successfully. \"$2\": $3"
	else
		echo "ERROR $2 replaced failed!!!!!!!!!!!!!!!!!!!!!!!!!"
	fi
}

if test "$first_arg" == "ddr_isp0_1080p_j6_vapi"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_sw_ctrl 15
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VapiIspModuleTest.vpm_isp_file_raw_feedback
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "1v_cpe0_ddr_isp0_1080p_nocache"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p_nocache/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VapiIspModuleTest.vpm_isp_file_raw_feedback
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_isp0_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-r=1" "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest  -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 1 -f "/app/testcase/S09_VPS/testsuite/res/1080p.raw" \
	--gtest_filter=VapiIspModuleTest.multi_isp_raw_feedback	
	ret=$?
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_isp0_720p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_720p_pipe1/vpm_config.json"
	func_parse_params "-r=1" "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest  -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 2 -f "/app/testcase/S09_VPS/testsuite/res/720p.raw" \
	--gtest_filter=VapiIspModuleTest.multi_isp_raw_feedback
	ret=$?
	exit $ret
	
elif test "$first_arg" == "1v_cpe0_ddr_isp0_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_4k_pipe2/vpm_config.json"
	func_parse_params "-r=1" "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest  -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 4 -f "/app/testcase/S09_VPS/testsuite/res/4k.raw" \
	--gtest_filter=VapiIspModuleTest.multi_isp_raw_feedback	
	ret=$?
	exit $ret

elif test "$first_arg" == "3v_cpe0_ddr_isp0_1080p_720p_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/3v_cpe0_ddr_isp0_1080p_720p_4k/vpm_config.json"
	func_parse_params "-r=1" "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest  -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 7  \
	--gtest_filter=VapiIspModuleTest.multi_isp_raw_feedback_mix_size		
	ret=$?
	exit $ret
	
elif test "$first_arg" == "cpe0_ddr_isp0_1080p_pipe1_j6_vapi"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/cpe0_ddr_isp0_1080p_pipe1_j6_vapi/vpm_config.json" -p 1 -l ${p_loop} -d ${p_dump} --gtest_filter=VapiIspModuleTest.vpm_isp_file_raw_feedback
	ret=$?
	exit $ret

# =========================================== api api case single ===================================================

elif test "$first_arg" == "api_test_hb_isp_run_algo"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hb_isp_run_algo
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hb_isp_pause_algo"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hb_isp_pause_algo
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hb_isp_module_control"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hb_isp_module_control
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hb_isp_ae_statistics"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hb_isp_ae_statistics
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hb_isp_awb_statistics"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hb_isp_awb_statistics
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hb_isp_command"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hb_isp_command
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hb_isp_context"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hb_isp_context
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hb_isp_ae_info"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hb_isp_ae_info
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hb_isp_awb_info"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hb_isp_awb_info
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hb_isp_get_version"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hb_isp_get_version
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hb_isp_get_2a_info"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_sw_ctrl 15
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hb_isp_get_2a_info
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_test_hb_isp_get_ae5bin_statistics"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hb_isp_get_ae5bin_statistics
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hb_isp_calibration_param"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hb_isp_calibration_param
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hbn_isp_set_algo"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hbn_isp_set_algo
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hbn_isp_get_algo"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hbn_isp_get_algo
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hbn_isp_module_control"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hbn_isp_module_control
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hbn_isp_ae_statistics"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hbn_isp_ae_statistics
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hbn_isp_awb_statistics"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hbn_isp_awb_statistics
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hbn_isp_command"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hbn_isp_command
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hbn_isp_context"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hbn_isp_context
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hbn_isp_ae_info"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hbn_isp_ae_info
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hbn_isp_awb_info"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hbn_isp_awb_info
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hbn_isp_get_version"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hbn_isp_get_version
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hbn_isp_get_2a_info"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_sw_ctrl 7
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hbn_isp_get_2a_info
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hbn_isp_ae5bin_statistics"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hbn_isp_get_ae5bin_statistics
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_test_hbn_isp_calibration_param"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hbn_isp_calibration_param
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

# =========================================== api api case sets ===================================================
elif test "$first_arg" == "api_test_hb"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_sw_ctrl 15
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.vpm_api_test_hb_*
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_5bin"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=ISPApi5bin.*
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_ISPAutomaticTuningGetCalib"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_tp_mode0_slot00_4k.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=ISPAutomaticTuningGetCalib.*
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_ISPAutomaticTuningGetCommand"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_tp_mode0_slot00_4k.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -M 1 --gtest_filter=ISPAutomaticTuningGetCommand.*
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_ISPAutomaticTuningGetCommandRange"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_tp_mode0_slot00_4k.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=ISPAutomaticTuningGetCommandRange.*
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_ISPAutomaticTuningGetHard"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_tp_mode0_slot00_4k.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=ISPAutomaticTuningGetHard.*
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_ISPAutomaticTuningGetHardRange"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_tp_mode0_slot00_4k.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=ISPAutomaticTuningGetHardRange.*
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_ISPAutomaticTuningSetCalib"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_tp_mode0_slot00_4k.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=ISPAutomaticTuningSetCalib.*
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_ISPAutomaticTuningSetCommand"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_tp_mode0_slot00_4k.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=ISPAutomaticTuningSetCommand.*
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_ISPAutomaticTuningSetHard"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_tp_mode0_slot00_4k.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=ISPAutomaticTuningSetHard.*
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

# =========================================== api mp case ===================================================
elif test "$first_arg" == "mp_api_test_hb_isp_algo"; then
	echo "Run Main thread $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_isp_test_case.sh ddr_isp0_1080p_j6_vapi -l=1000 &
	sleep 2
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.mp_vpm_api_test_hb_isp_algo
	ret=$?
	func_clear_process 5
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_api_test_hb_isp_module_control"; then
	echo "Run Main thread $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_isp_test_case.sh ddr_isp0_1080p_j6_vapi -l=1000 &
	sleep 2
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.mp_vpm_api_test_hb_isp_module_control
	ret=$?
	func_clear_process 5
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_api_test_hb_isp_ae_statistics"; then
	echo "Run Main thread $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_isp_test_case.sh ddr_isp0_1080p_j6_vapi -l=1000 &
	sleep 2
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.mp_vpm_api_test_hb_isp_ae_statistics
	ret=$?
	func_clear_process 5
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_api_test_hb_isp_awb_statistics"; then
	echo "Run Main thread $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_isp_test_case.sh ddr_isp0_1080p_j6_vapi -l=1000 &
	sleep 2
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.mp_vpm_api_test_hb_isp_awb_statistics
	ret=$?
	func_clear_process 5
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_api_test_hb_isp_get_2a_info"; then
	echo "Run Main thread $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_isp_test_case.sh ddr_isp0_1080p_j6_vapi -l=1000 &
	sleep 2
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_sw_ctrl 15
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.mp_vpm_api_test_hb_isp_get_2a_info
	ret=$?
	func_clear_process 5
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_api_test_hb_isp_ae_info"; then
	echo "Run Main thread $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_isp_test_case.sh ddr_isp0_1080p_j6_vapi -l=1000 &
	sleep 2
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.mp_vpm_api_test_hb_isp_ae_info
	ret=$?
	func_clear_process 5
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_api_test_hb_isp_awb_info"; then
	echo "Run Main thread $first_arg"
	/app/testcase/S09_VPS/testsuite/scripts/j6x_isp_test_case.sh ddr_isp0_1080p_j6_vapi -l=1000 &
	sleep 2
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmISPApiTest.mp_vpm_api_test_hb_isp_awb_info
	ret=$?
	func_clear_process 5
	file_umount ${p_vpm_file}
	exit $ret

# =========================================== api api case only change json file ===================================================

elif test "$first_arg" == "api_input_size_width_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} width 0
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VapiIspModuleTest.vpm_isp_file_raw_feedback
	file_umount ${p_vpm_file}

elif test "$first_arg" == "api_input_size_width_lager_4096"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} width 4098
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VapiIspModuleTest.vpm_isp_file_raw_feedback
	file_umount ${p_vpm_file}

elif test "$first_arg" == "api_input_size_width_is_odd_value_4095"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} width 4095
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VapiIspModuleTest.vpm_isp_file_raw_feedback
	file_umount ${p_vpm_file}

elif test "$first_arg" == "api_input_size_height_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} height 0
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VapiIspModuleTest.vpm_isp_file_raw_feedback
	file_umount ${p_vpm_file}

elif test "$first_arg" == "api_input_size_height_lager_2160"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} height 2162
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VapiIspModuleTest.vpm_isp_file_raw_feedback
	file_umount ${p_vpm_file}

elif test "$first_arg" == "api_input_size_height_is_odd_value_4095"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} height 2163
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VapiIspModuleTest.vpm_isp_file_raw_feedback
	file_umount ${p_vpm_file}

elif test "$first_arg" == "api_isp_online_stream_output_axi_rgb888"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} isp_dma_output_format 1
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_online_stream_output_axi_yuv444"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} isp_dma_output_format 7
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_online_stream_output_axi_YUV420"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} isp_dma_output_format 9
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_online_stream_output_axi_IR8"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} isp_dma_output_format 10
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_online_stream_output_axi_YUV420_RAW12"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} isp_dma_output_format 11
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_online_stream_output_axi_YUV420_RAW16"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} isp_dma_output_format 13
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_online_stream_output_value_-1"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} isp_stream_output -1
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_online_stream_output_value_butt"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} isp_stream_output 2
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_axi_output_value_-1"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} isp_dma_output_format -1
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_axi_output_value_butt"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} isp_dma_output_format 16
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_output_crop_enble_axi_raw_2"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} output_crop_enable 1
	json_setval ${p_vpm_file} isp_dma_output_format 2
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_output_crop_enble_axi_raw_3"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} output_crop_enable 1
	json_setval ${p_vpm_file} isp_dma_output_format 3
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_output_crop_enble_axi_raw_4"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} output_crop_enable 1
	json_setval ${p_vpm_file} isp_dma_output_format 4
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_output_crop_enble_axi_raw_5"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} output_crop_enable 1
	json_setval ${p_vpm_file} isp_dma_output_format 5
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_output_crop_enble_axi_raw_6"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} output_crop_enable 1
	json_setval ${p_vpm_file} isp_dma_output_format 6
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_output_crop_enble_axi_raw_11"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} output_crop_enable 1
	json_setval ${p_vpm_file} isp_dma_output_format 11
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_output_crop_enble_axi_raw_12"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} output_crop_enable 1
	json_setval ${p_vpm_file} isp_dma_output_format 12
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_output_crop_enble_axi_raw_13"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} output_crop_enable 1
	json_setval ${p_vpm_file} isp_dma_output_format 13
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_output_crop_enble_axi_raw_14"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} output_crop_enable 1
	json_setval ${p_vpm_file} isp_dma_output_format 14
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_output_crop_enble_axi_raw_15"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode1_4k/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} output_crop_enable 1
	json_setval ${p_vpm_file} isp_dma_output_format 15
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_output_crop_enble_size_-1"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_bind_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} input_crop_enable 1
	json_setval ${p_vpm_file} input_crop_x -1
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmPymTest.vin_pym
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_input_crop_enble_with_cimdma"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_raw_isp0_bind_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} input_crop_enable 1
	json_setval ${p_vpm_file} input_crop_x 0
	json_setval ${p_vpm_file} input_crop_y 0
	json_setval ${p_vpm_file} input_crop_width 1920
	json_setval ${p_vpm_file} input_crop_height 1080
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -M 1 --gtest_filter=VpmScenarioTest.multi_streams_isp
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_input_crop_enble_with_not_32"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_bind_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} input_crop_enable 1
	json_setval ${p_vpm_file} input_crop_x 16
	json_setval ${p_vpm_file} input_crop_y 0
	json_setval ${p_vpm_file} input_crop_width 960
	json_setval ${p_vpm_file} input_crop_height 480
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -M 1 --gtest_filter=VpmScenarioTest.multi_streams_isp
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_input_crop_enble_with_is_odd"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_bind_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} input_crop_enable 1
	json_setval ${p_vpm_file} input_crop_x 0
	json_setval ${p_vpm_file} input_crop_y 0
	json_setval ${p_vpm_file} input_crop_width 1911
	json_setval ${p_vpm_file} input_crop_height 1080
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -M 1 --gtest_filter=VpmScenarioTest.multi_streams_isp
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_slot_id_larger+than_max"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_bind_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} slot_id 13
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -M 1 --gtest_filter=VpmScenarioTest.multi_streams_isp
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_isp_hw_id_larger"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_bind_1080p/vpm_config.json"
	func_parse_params "-l=10" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 3
	json_setval ${p_vpm_file} hw_id 2
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -M 1 --gtest_filter=VpmScenarioTest.multi_streams_isp
	file_umount ${p_vpm_file}
	exit $ret

# =========================================== 1V 4k case ===================================================
elif test "$first_arg" == "1v_cpe0_tp_mode0_slot00_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_tp_mode0_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_tp_mode1_slot00_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_tp_mode1_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot00_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode1_slot00_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode1_slot00_4k_statistics"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_vpm_file} isp_sw_ctrl 15
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.vapi_isp_statistics_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode2_slot00_4k_statistics"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=2
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_vpm_file} isp_sw_ctrl 15
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.vapi_isp_statistics_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode1_slot00_4k_act"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	rmmod hobot_sensor
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.vapi_isp_act_test
	insmod /usr/lib/modules/*/hobot-drivers/camsys/sensor/hobot_sensor.ko
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode1_slot00_4k_debug"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	tmp=$(cat /sys/class/vps/isp0_src/isp_hblank)
	cat /proc/hb_isp > /dev/null
	cat /sys/class/misc/ac_isp/param/calib_info > /dev/null
	echo $tmp > /sys/class/vps/isp0_src/isp_hblank
	echo 20000000 > /sys/class/vps/isp0_src/isp_hblank
	echo 1 > /sys/class/vps/isp0_src/isp_cim_crc
	str=$(cat /sys/class/vps/isp0_src/v3a)
	echo $str > /sys/class/vps/isp0_src/v3a
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l 100000 -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test&
	sleep 1
	cat /proc/hb_isp > /dev/null
	cat /sys/class/misc/ac_isp/param/calib_info > /dev/null
	tmp=$(cat /sys/class/vps/isp0_src/isp_hblank)
	echo $tmp > /sys/class/vps/isp0_src/isp_hblank
	echo 20000000 > /sys/class/vps/isp0_src/isp_hblank
	echo 0 > /sys/class/vps/isp0_src/isp_cim_crc
	str=$(cat /sys/class/vps/isp0_src/v3a)
	echo $str > /sys/class/vps/isp0_src/v3a
	func_clear_process 2
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_ddr_mode1_slot0004_4k_debug"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_ddr_mode1_slot0004_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	tmp=$(cat /sys/class/vps/isp0_src/isp_hblank)
	cat /proc/hb_isp > /dev/null
	echo $tmp > /sys/class/vps/isp0_src/isp_hblank
	echo 20000000 > /sys/class/vps/isp0_src/isp_hblank
	echo 1 > /sys/class/vps/isp0_src/isp_cim_crc
	str=$(cat /sys/class/vps/isp0_src/v3a)
	echo $str > /sys/class/vps/isp0_src/v3a
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l 1000000 -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test&
	ret=$?
	sleep 11
	tmp=$(cat /sys/class/vps/isp0_src/isp_hblank)
	echo $tmp > /sys/class/vps/isp0_src/isp_hblank
	echo 20000000 > /sys/class/vps/isp0_src/isp_hblank
	echo 0 > /sys/class/vps/isp0_src/isp_cim_crc
	echo 1 > /sys/class/vps/isp0_src/isp_cim_crc
	str=$(cat /sys/class/vps/isp0_src/v3a)
	echo $str > /sys/class/vps/isp0_src/v3a
	func_clear_process 2
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode2_slot00_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=2
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot01_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot01_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p1 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot02_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot02_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p2 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot03_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot03_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p3 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_cimtp_mode0_slot00_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_cimtp_mode0_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p12 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_cimtp_mode1_slot00_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_cimtp_mode0_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p12 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_cimtp_mode2_slot00_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_cimtp_mode0_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=2
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p12 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_cimtp_mode0_slot01_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_cimtp_mode0_slot01_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p13 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_cimtp_mode0_slot02_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_cimtp_mode0_slot02_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p14 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_cimtp_mode0_slot03_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_cimtp_mode0_slot03_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p15 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode0_slot04_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k} -Z ${p_isp_freeze} -p4 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k} -Z ${p_isp_freeze} -p4 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_4k_statistics"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_vpm_file} isp_sw_ctrl 15
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k} -Z ${p_isp_freeze} -p4 --gtest_filter=VpmIspModuleTest.vapi_isp_statistics_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode0_slot05_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot05_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k} -Z ${p_isp_freeze} -p5 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode0_slot06_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot06_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k} -Z ${p_isp_freeze} -p6 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode0_slot07_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot07_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k} -Z ${p_isp_freeze} -p7 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k} -Z ${p_isp_freeze} -p16 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode1_slot04_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k} -Z ${p_isp_freeze} -p16 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
	
elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot05_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot05_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k} -Z ${p_isp_freeze} -p17 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot06_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot06_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k} -Z ${p_isp_freeze} -p18 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot07_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot07_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k} -Z ${p_isp_freeze} -p19 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode1_slot00_4k_incrop_2m_ocrop_1m"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k_icrop_ocrop.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot00_4k_incrop_2m"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k_icrop.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_cimtp_mode1_slot00_4k_incrop_2m"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_cimtp_mode0_slot00_4k_icrop.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode1_slot00_4k_incrop_2m_ddr_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode1_slot00_4k_incrop_2m_ddr_pym.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode1_slot00_4k_incrop_2m_otf_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode1_slot00_4k_incrop_2m_otf_pym.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot00_4k_outcrop_2m"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k_ocrop.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode1_slot00_4k_outcrop_2m_ddr_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode1_slot00_4k_outcrop_2m_ddr_pym.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot00_4k_outcrop_2m_otf_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode1_slot04_4k_outcrop_2m_otf_pym.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode1_slot04_4k_outcrop_2m"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_4k_ocrop.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k} -Z ${p_isp_freeze} -p4 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot00_minsize"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_minsize.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode1_slot04_minsize"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_minsize.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_min} -Z ${p_isp_freeze} -p4 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot00_4k_hdr"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k_hdr.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode1_slot04_4k_hdr"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_4k_hdr.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k} -Z ${p_isp_freeze} -p4 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== 1V 1080p case ===================================================
elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot00_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot01_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot01_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p1 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot02_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot02_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p2 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot03_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot03_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p3 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode0_slot04_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p4 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode0_slot05_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot05_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p5 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode0_slot06_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot06_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p6 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode0_slot07_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot07_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p7 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode0_slot08_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot08_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p8 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode0_slot09_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot09_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p9 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode0_slot10_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot10_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p10 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode0_slot11_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot11_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p11 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_cimtp_mode0_slot00_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_cimtp_mode0_slot00_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p12 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_cimtp_mode0_slot01_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_cimtp_mode0_slot01_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p13 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_cimtp_mode0_slot02_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_cimtp_mode0_slot02_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p14 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_cimtp_mode0_slot03_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_cimtp_mode0_slot03_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p15 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p16 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot05_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot05_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p17 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot06_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot06_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p18 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot07_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot07_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p19 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot08_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot08_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p20 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot09_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot09_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p21 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot10_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot10_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p22 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot11_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot11_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} -p23 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

# =========================================== singal cpe case ===================================================
# =========================================== 2V cpe0 case ===================================================
elif test "$first_arg" == "2v_cpe0_cimtp_mode0_slot0001_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_mode0_slot0001_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_mode1_slot0001_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_mode0_slot0001_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_ddr_mode0_slot0004_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_ddr_mode1_slot0004_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_ddr_mode1_slot0004_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_ddr_mode1_slot0004_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_ddr_mode0_slot0405_4k"; then
	echo "Run $first_arg"
	p_isp_sched_mode=0
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_ddr_mode0_slot0405_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_ddr_mode1_slot0405_4k"; then
	echo "Run $first_arg"
	p_isp_sched_mode=1
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_ddr_mode0_slot0405_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== 2V cpe1 case ===================================================
elif test "$first_arg" == "2v_cpe1_cimtp_mode0_slot0001_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe1_cimtp_mode0_slot0001_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe1_cimtp_mode1_slot0001_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe1_cimtp_mode0_slot0001_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe1_cimtp_ddr_mode0_slot0004_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe1_cimtp_ddr_mode0_slot0004_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe1_cimtp_ddr_mode1_slot0004_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe1_cimtp_ddr_mode1_slot0004_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe1_ddr_mode0_slot0405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe1_ddr_mode0_slot0405_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe1_ddr_mode1_slot0405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe1_ddr_mode0_slot0405_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== 4V cpe0 case ===================================================
elif test "$first_arg" == "4v_cpe0_cimtp_mode0_slot00010203_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_cimtp_mode0_slot00010203_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_cimtp_mode1_slot00010203_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_cimtp_mode0_slot00010203_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_cimtp_ddr_mode0_slot00010405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_cimtp_ddr_mode0_slot00010405_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_cimtp_ddr_mode1_slot00010405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_cimtp_ddr_mode0_slot00010405_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_ddr_mode0_slot04050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_ddr_mode0_slot04050607_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_ddr_mode1_slot04050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_ddr_mode0_slot04050607_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_cimtp_mode0_slot00010203_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_cimtp_mode0_slot00010203_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_cimtp_mode1_slot00010203_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_cimtp_mode0_slot00010203_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_cimtp_ddr_mode0_slot00010405_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_cimtp_ddr_mode0_slot00010405_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_1080p} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_cimtp_ddr_mode1_slot00010405_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_cimtp_ddr_mode0_slot00010405_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 15 -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_ddr_mode0_slot04050607_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_ddr_mode0_slot04050607_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 15 -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_ddr_mode1_slot04050607_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_ddr_mode0_slot04050607_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 15 -B1 -f ${p_raw_file_1080p} -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== 4V cpe1 case ===================================================
elif test "$first_arg" == "4v_cpe1_cimtp_mode0_slot00010203_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe1_cimtp_mode0_slot00010203_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe1_cimtp_mode1_slot00010203_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe1_cimtp_mode0_slot00010203_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe1_cimtp_ddr_mode0_slot00010405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe1_cimtp_ddr_mode0_slot00010405_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe1_cimtp_ddr_mode1_slot00010405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe1_cimtp_ddr_mode0_slot00010405_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe1_ddr_mode0_slot04050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe1_ddr_mode0_slot04050607_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe1_ddr_mode1_slot04050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe1_ddr_mode0_slot04050607_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe1_cimtp_mode0_slot00010203_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe1_cimtp_mode0_slot00010203_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe1_cimtp_mode1_slot00010203_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe1_cimtp_mode0_slot00010203_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe1_cimtp_ddr_mode0_slot00010405_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe1_cimtp_ddr_mode0_slot00010405_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_1080p} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe1_cimtp_ddr_mode1_slot00010405_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe1_cimtp_ddr_mode0_slot00010405_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_1080p} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe1_ddr_mode0_slot04050607_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe1_ddr_mode0_slot04050607_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_1080p} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe1_ddr_mode1_slot04050607_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe1_ddr_mode0_slot04050607_1080p.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_1080p} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

# =========================================== 8V cpe0 case ===================================================
elif test "$first_arg" == "8v_cpe0_cimtp_ddr_mode0_slot0001020304050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_8v_cpe0_cimtp_ddr_slot0001020304050607_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 255 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "8v_cpe0_cimtp_ddr_mode1_slot0001020304050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_8v_cpe0_cimtp_ddr_slot0001020304050607_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 255 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "8v_cpe0_ddr_mode1_slot0405060708091011_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_8v_cpe0_ddr_slot0405060708091011_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 255 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

# =========================================== 8V cpe1 case ===================================================
elif test "$first_arg" == "8v_cpe1_cimtp_ddr_mode0_slot0001020304050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_8v_cpe1_cimtp_ddr_slot0001020304050607_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 255 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "8v_cpe1_cimtp_ddr_mode1_slot0001020304050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_8v_cpe1_cimtp_ddr_slot0001020304050607_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 255 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "8v_cpe1_ddr_mode1_slot0405060708091011_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_8v_cpe1_ddr_slot0405060708091011_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 255 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== 12V cpe0 case ===================================================
elif test "$first_arg" == "12v_cpe0_cimtp_ddr_mode1_slot000102030405060708091011_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_12v_cpe0_cimtp_ddr_slot000102030405060708091011_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 4095 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== 12V cpe1 case ===================================================
elif test "$first_arg" == "12v_cpe1_cimtp_ddr_mode1_slot000102030405060708091011_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_12v_cpe1_cimtp_ddr_slot000102030405060708091011_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 4095 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== mp 4V cpe0 case ===================================================
elif test "$first_arg" == "mp_4v_cpe0_cimtp_ddr_mode0_slot00010405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json" #use to mount
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_muti_process 4 1v_cpe0_cimtp_mode0_slot00_4k 1v_cpe0_cimtp_mode0_slot01_4k 1v_cpe0_ddr_mode0_slot04_4k 1v_cpe0_ddr_mode0_slot05_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_4v_cpe0_cimtp_ddr_mode1_slot00010405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json" #use to mount
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_muti_process 4 1v_cpe0_cimtp_mode0_slot00_4k 1v_cpe0_cimtp_mode0_slot01_4k 1v_cpe0_ddr_mode0_slot04_4k 1v_cpe0_ddr_mode0_slot05_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

# =========================================== mp 4V cpe1 case ===================================================
elif test "$first_arg" == "mp_4v_cpe1_cimtp_ddr_mode0_slot00010405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_muti_process 4 1v_cpe1_cimtp_mode0_slot00_4k 1v_cpe1_cimtp_mode0_slot01_4k 1v_cpe1_ddr_mode0_slot04_4k 1v_cpe1_ddr_mode0_slot05_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_4v_cpe1_cimtp_ddr_mode1_slot00010405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_muti_process 4 1v_cpe1_cimtp_mode0_slot00_4k 1v_cpe1_cimtp_mode0_slot01_4k 1v_cpe1_ddr_mode0_slot04_4k 1v_cpe1_ddr_mode0_slot05_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== cpe0 kstart case ===================================================
elif test "$first_arg" == "1v_cpe0_cimtp_mode1_slot00_4k_kstart"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json" #use to mount
	p_isp_sched_mode=1
	p_kill_cnt=3
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	func_kill_start ${p_kill_cnt} ${p_kill_time} 1 1v_cpe0_cimtp_mode0_slot00_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_mode1_slot00_4k_cpe1_ddr_mode1_slot04_4k_kstart"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json" #use to mount
	p_isp_sched_mode=1
	p_kill_cnt=3
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	func_kill_start ${p_kill_cnt} ${p_kill_time} 1 2v_cpe0_cimtp_mode1_slot00_4k_cpe1_ddr_mode1_slot04_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_cimtp_ddr_mode0_slot00010405_4k_kstart"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json" #use to mount
	p_isp_sched_mode=0
	p_kill_cnt=3
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	func_kill_start ${p_kill_cnt} ${p_kill_time} 1 4v_cpe0_cimtp_ddr_mode0_slot00010405_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_cimtp_ddr_mode1_slot00010405_4k_kstart"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=1
	p_kill_cnt=3
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	func_kill_start ${p_kill_cnt} ${p_kill_time} 1 4v_cpe0_cimtp_ddr_mode1_slot00010405_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_4v_cpe0_cimtp_ddr_mode0_slot00010405_4k_kstart"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json" #use to mount
	p_isp_sched_mode=0
	p_kill_cnt=3
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_kill_start ${p_kill_cnt} ${p_kill_time} 4 1v_cpe0_cimtp_mode0_slot00_4k 1v_cpe0_cimtp_mode0_slot01_4k 1v_cpe0_ddr_mode0_slot04_4k 1v_cpe0_ddr_mode0_slot05_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_4v_cpe0_cimtp_ddr_mode1_slot00010405_4k_kstart"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json" #use to mount
	p_isp_sched_mode=1
	p_kill_cnt=3
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_kill_start ${p_kill_cnt} ${p_kill_time} 4 1v_cpe0_cimtp_mode0_slot00_4k 1v_cpe0_cimtp_mode0_slot01_4k 1v_cpe0_ddr_mode0_slot04_4k 1v_cpe0_ddr_mode0_slot05_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

# =========================================== cpe1 kstart case ===================================================
elif test "$first_arg" == "4v_cpe1_cimtp_ddr_mode0_slot00010405_4k_kstart"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=0
	p_kill_cnt=3
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	func_kill_start ${p_kill_cnt} ${p_kill_time} 1 4v_cpe1_cimtp_ddr_mode0_slot00010405_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe1_cimtp_ddr_mode1_slot00010405_4k_kstart"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=1
	p_kill_cnt=3
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	func_kill_start ${p_kill_cnt} ${p_kill_time} 1 4v_cpe1_cimtp_ddr_mode1_slot00010405_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_4v_cpe1_cimtp_ddr_mode0_slot00010405_4k_kstart"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json" #use to mount
	p_isp_sched_mode=0
	p_kill_cnt=3
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_kill_start ${p_kill_cnt} ${p_kill_time} 4 1v_cpe1_cimtp_mode0_slot00_4k 1v_cpe1_cimtp_mode0_slot01_4k 1v_cpe1_ddr_mode0_slot04_4k 1v_cpe1_ddr_mode0_slot05_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_4v_cpe1_cimtp_ddr_mode1_slot00010405_4k_kstart"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json" #use to mount
	p_isp_sched_mode=1
	p_kill_cnt=3
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_kill_start ${p_kill_cnt} ${p_kill_time} 4 1v_cpe1_cimtp_mode0_slot00_4k 1v_cpe1_cimtp_mode0_slot01_4k 1v_cpe1_ddr_mode0_slot04_4k 1v_cpe1_ddr_mode0_slot05_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

# =========================================== cpe01 kstart case ===================================================
elif test "$first_arg" == "24v_cpe0_cimtp_ddr_mode1_slot000102030405060708091011_1080p_cpe1_cimtp_ddr_mode1_slot000102030405060708091011_1080p_kstart"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_24v_cpe0_cimtp_ddr_mode1_slot000102030405060708091011_1080p_cpe1_cimtp_ddr_mode1_slot000102030405060708091011_1080p.json"
	echo $p_vpm_file
	p_kill_cnt=3
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_kill_start ${p_kill_cnt} ${p_kill_time} 1 24v_cpe0_cimtp_ddr_mode1_slot000102030405060708091011_1080p_cpe1_cimtp_ddr_mode1_slot000102030405060708091011_1080p $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_24v_cpe0_cimtp_ddr_mode1_slot000102030405060708091011_1080p_cpe1_cimtp_ddr_mode1_slot000102030405060708091011_1080p_kstart"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=1
	p_kill_cnt=3
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	file_mount ${p_vpm_file}
	func_kill_start ${p_kill_cnt} ${p_kill_time} 24 1v_cpe0_cimtp_mode0_slot00_1080p 1v_cpe0_cimtp_mode0_slot01_1080p 1v_cpe0_cimtp_mode0_slot02_1080p 1v_cpe0_cimtp_mode0_slot03_1080p 1v_cpe0_ddr_mode0_slot04_1080p 1v_cpe0_ddr_mode0_slot05_1080p 1v_cpe0_ddr_mode0_slot06_1080p 1v_cpe0_ddr_mode0_slot07_1080p  1v_cpe0_ddr_mode0_slot08_1080p 1v_cpe0_ddr_mode0_slot09_1080p 1v_cpe0_ddr_mode0_slot10_1080p 1v_cpe0_ddr_mode0_slot11_1080p 1v_cpe1_cimtp_mode0_slot00_1080p 1v_cpe1_cimtp_mode0_slot01_1080p 1v_cpe1_cimtp_mode0_slot02_1080p 1v_cpe1_cimtp_mode0_slot03_1080p 1v_cpe1_ddr_mode0_slot04_1080p 1v_cpe1_ddr_mode0_slot05_1080p 1v_cpe1_ddr_mode0_slot06_1080p 1v_cpe1_ddr_mode0_slot07_1080p 1v_cpe1_ddr_mode0_slot08_1080p 1v_cpe1_ddr_mode0_slot09_1080p 1v_cpe1_ddr_mode0_slot10_1080p 1v_cpe1_ddr_mode0_slot11_1080p $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== dual cpe case ====================================================
# =========================================== 2V cpe01 case ===================================================
elif test "$first_arg" == "2v_cpe0_cimtp_mode0_slot00_4k_cpe1_cimtp_mode0_slot00_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_mode0_slot00_4k_cpe1_cimtp_mode0_slot00_4k.json"
	echo $p_vpm_file
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_mode0_slot00_4k_cpe1_cimtp_mode1_slot00_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_mode0_slot00_4k_cpe1_cimtp_mode1_slot00_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_mode0_slot00_4k_cpe1_cimtp_mode2_slot00_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_mode0_slot00_4k_cpe1_cimtp_mode2_slot00_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_mode1_slot00_4k_cpe1_cimtp_mode1_slot00_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_mode1_slot00_4k_cpe1_cimtp_mode1_slot00_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_mode1_slot00_4k_cpe1_cimtp_mode2_slot00_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_mode1_slot00_4k_cpe1_cimtp_mode2_slot00_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_mode2_slot00_4k_cpe1_cimtp_mode2_slot00_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_mode2_slot00_4k_cpe1_cimtp_mode2_slot00_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_mode0_slot00_4k_cpe1_ddr_mode0_slot04_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_mode0_slot00_4k_cpe1_ddr_mode0_slot04_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_mode0_slot00_4k_cpe1_ddr_mode1_slot04_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_mode0_slot00_4k_cpe1_ddr_mode1_slot04_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_mode1_slot00_4k_cpe1_ddr_mode1_slot04_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_mode1_slot00_4k_cpe1_ddr_mode1_slot04_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_mode2_slot00_4k_cpe1_ddr_mode0_slot04_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_mode2_slot00_4k_cpe1_ddr_mode0_slot04_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_cimtp_mode2_slot00_4k_cpe1_ddr_mode1_slot04_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_mode2_slot00_4k_cpe1_ddr_mode1_slot04_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_ddr_mode0_slot04_4k_cpe1_ddr_mode0_slot04_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_ddr_mode0_slot04_4k_cpe1_ddr_mode0_slot04_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_ddr_mode0_slot04_4k_cpe1_ddr_mode1_slot04_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_ddr_mode0_slot04_4k_cpe1_ddr_mode1_slot04_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "2v_cpe0_ddr_mode1_slot04_4k_cpe1_ddr_mode1_slot04_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_ddr_mode1_slot04_4k_cpe1_ddr_mode1_slot04_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

# =========================================== 4V cpe01 case ===================================================
elif test "$first_arg" == "4v_cpe0_cimtp_mode0_slot0001_4k_cpe1_ddr_mode0_slot0405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_cimtp_mode0_slot0001_4k_cpe1_ddr_mode0_slot0405_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_cimtp_mode1_slot0001_4k_cpe1_ddr_mode1_slot0405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_cimtp_mode1_slot0001_4k_cpe1_ddr_mode1_slot0405_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_cimtp_mode0_slot0001_4k_cpe1_cimtp_mode0_slot0001_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_cimtp_mode0_slot0001_4k_cpe1_cimtp_mode0_slot0001_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_cimtp_mode1_slot0001_4k_cpe1_cimtp_mode1_slot0001_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_cimtp_mode1_slot0001_4k_cpe1_cimtp_mode1_slot0001_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_ddr_mode0_slot0405_4k_cpe1_ddr_mode0_slot0405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_ddr_mode0_slot0405_4k_cpe1_ddr_mode0_slot0405_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_ddr_mode1_slot0405_4k_cpe1_ddr_mode1_slot0405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_ddr_mode1_slot0405_4k_cpe1_ddr_mode1_slot0405_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 15 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

# =========================================== 8V cpe01 case ===================================================
elif test "$first_arg" == "8v_cpe0_cimtp_mode0_slot00010203_4k_cpe1_ddr_mode0_slot04050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_8v_cpe0_cimtp_mode0_slot00010203_4k_cpe1_ddr_mode0_slot04050607_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 255 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "8v_cpe0_cimtp_mode1_slot00010203_4k_cpe1_ddr_mode1_slot04050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_8v_cpe0_cimtp_mode1_slot00010203_4k_cpe1_ddr_mode1_slot04050607_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 255 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "8v_cpe0_cimtp_mode0_slot00010203_4k_cpe1_cimtp_mode0_slot00010203_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_8v_cpe0_cimtp_mode0_slot00010203_4k_cpe1_cimtp_mode0_slot00010203_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 255 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "8v_cpe0_cimtp_mode1_slot00010203_4k_cpe1_cimtp_mode1_slot00010203_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_8v_cpe0_cimtp_mode1_slot00010203_4k_cpe1_cimtp_mode1_slot00010203_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -M 255 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "8v_cpe0_ddr_mode0_slot04050607_4k_cpe1_ddr_mode0_slot04050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_8v_cpe0_ddr_mode0_slot04050607_4k_cpe1_ddr_mode0_slot04050607_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 255 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "8v_cpe0_ddr_mode1_slot04050607_4k_cpe1_ddr_mode1_slot04050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_8v_cpe0_ddr_mode1_slot04050607_4k_cpe1_ddr_mode1_slot04050607_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 255 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

# =========================================== 16V cpe01 case ===================================================
elif test "$first_arg" == "16v_cpe0_cimtp_ddr_mode0_slot0001020304050607_1080p_cpe1_cimtp_ddr_mode0_slot0001020304050607_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_16v_cpe0_cimtp_ddr_mode0_slot0001020304050607_1080p_cpe1_cimtp_ddr_mode0_slot0001020304050607_1080p.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_1080p} -M 65535 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "16v_cpe0_cimtp_ddr_mode0_slot0001020304050607_1080p_cpe1_cimtp_ddr_mode1_slot0001020304050607_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_16v_cpe0_cimtp_ddr_mode0_slot0001020304050607_1080p_cpe1_cimtp_ddr_mode1_slot0001020304050607_1080p.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_1080p} -M 65535 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "16v_cpe0_cimtp_ddr_mode1_slot0001020304050607_1080p_cpe1_cimtp_ddr_mode1_slot0001020304050607_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_16v_cpe0_cimtp_ddr_mode1_slot0001020304050607_1080p_cpe1_cimtp_ddr_mode1_slot0001020304050607_1080p.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_1080p} -M 65535 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== 24V cpe01 case ===================================================
elif test "$first_arg" == "24v_cpe0_cimtp_ddr_mode1_slot000102030405060708091011_1080p_cpe1_cimtp_ddr_mode1_slot000102030405060708091011_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_24v_cpe0_cimtp_ddr_mode1_slot000102030405060708091011_1080p_cpe1_cimtp_ddr_mode1_slot000102030405060708091011_1080p.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_1080p} -M 16777215 -Z ${p_isp_freeze} --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== mp 8V cpe01 case ===================================================
elif test "$first_arg" == "mp_8v_cpe0_cimtp_mode0_slot00010203_4k_cpe1_ddr_mode0_slot04050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_muti_process 8 1v_cpe0_cimtp_mode0_slot00_4k 1v_cpe0_cimtp_mode0_slot01_4k 1v_cpe0_cimtp_mode0_slot02_4k 1v_cpe0_cimtp_mode0_slot03_4k 1v_cpe1_ddr_mode0_slot04_4k 1v_cpe1_ddr_mode0_slot05_4k 1v_cpe1_ddr_mode0_slot06_4k 1v_cpe1_ddr_mode0_slot07_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_8v_cpe0_cimtp_mode1_slot00010203_4k_cpe1_ddr_mode1_slot04050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_muti_process 8 1v_cpe0_cimtp_mode0_slot00_4k 1v_cpe0_cimtp_mode0_slot01_4k 1v_cpe0_cimtp_mode0_slot02_4k 1v_cpe0_cimtp_mode0_slot03_4k 1v_cpe1_ddr_mode0_slot04_4k 1v_cpe1_ddr_mode0_slot05_4k 1v_cpe1_ddr_mode0_slot06_4k 1v_cpe1_ddr_mode0_slot07_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_8v_cpe0_cimtp_mode0_slot00010203_4k_cpe1_cimtp_mode0_slot00010203_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_muti_process 8 1v_cpe0_cimtp_mode0_slot00_4k 1v_cpe0_cimtp_mode0_slot01_4k 1v_cpe0_cimtp_mode0_slot02_4k 1v_cpe0_cimtp_mode0_slot03_4k 1v_cpe1_cimtp_mode0_slot00_4k 1v_cpe1_cimtp_mode0_slot01_4k 1v_cpe1_cimtp_mode0_slot02_4k 1v_cpe1_cimtp_mode0_slot03_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_8v_cpe0_cimtp_mode1_slot00010203_4k_cpe1_cimtp_mode1_slot00010203_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_muti_process 8 1v_cpe0_cimtp_mode0_slot00_4k 1v_cpe0_cimtp_mode0_slot01_4k 1v_cpe0_cimtp_mode0_slot02_4k 1v_cpe0_cimtp_mode0_slot03_4k 1v_cpe1_cimtp_mode0_slot00_4k 1v_cpe1_cimtp_mode0_slot01_4k 1v_cpe1_cimtp_mode0_slot02_4k 1v_cpe1_cimtp_mode0_slot03_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_8v_cpe0_ddr_mode0_slot04050607_4k_cpe1_ddr_mode0_slot04050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_muti_process 8  1v_cpe0_ddr_mode0_slot04_4k 1v_cpe0_ddr_mode0_slot05_4k 1v_cpe0_ddr_mode0_slot06_4k 1v_cpe0_ddr_mode0_slot07_4k 1v_cpe1_ddr_mode0_slot04_4k 1v_cpe1_ddr_mode0_slot05_4k 1v_cpe1_ddr_mode0_slot06_4k 1v_cpe1_ddr_mode0_slot07_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_8v_cpe0_ddr_mode1_slot04050607_4k_cpe1_ddr_mode1_slot04050607_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_muti_process 8  1v_cpe0_ddr_mode0_slot04_4k 1v_cpe0_ddr_mode0_slot05_4k 1v_cpe0_ddr_mode0_slot06_4k 1v_cpe0_ddr_mode0_slot07_4k 1v_cpe1_ddr_mode0_slot04_4k 1v_cpe1_ddr_mode0_slot05_4k 1v_cpe1_ddr_mode0_slot06_4k 1v_cpe1_ddr_mode0_slot07_4k $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== mp 24V cpe01 case ===================================================
elif test "$first_arg" == "mp_24v_cpe0_cimtp_ddr_mode1_slot000102030405060708091011_1080p_cpe1_cimtp_ddr_mode1_slot000102030405060708091011_1080p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_muti_process 24 1v_cpe0_cimtp_mode0_slot00_1080p 1v_cpe0_cimtp_mode0_slot01_1080p 1v_cpe0_cimtp_mode0_slot02_1080p 1v_cpe0_cimtp_mode0_slot03_1080p 1v_cpe0_ddr_mode0_slot04_1080p 1v_cpe0_ddr_mode0_slot05_1080p 1v_cpe0_ddr_mode0_slot06_1080p 1v_cpe0_ddr_mode0_slot07_1080p  1v_cpe0_ddr_mode0_slot08_1080p 1v_cpe0_ddr_mode0_slot09_1080p 1v_cpe0_ddr_mode0_slot10_1080p 1v_cpe0_ddr_mode0_slot11_1080p 1v_cpe1_cimtp_mode0_slot00_1080p 1v_cpe1_cimtp_mode0_slot01_1080p 1v_cpe1_cimtp_mode0_slot02_1080p 1v_cpe1_cimtp_mode0_slot03_1080p 1v_cpe1_ddr_mode0_slot04_1080p 1v_cpe1_ddr_mode0_slot05_1080p 1v_cpe1_ddr_mode0_slot06_1080p 1v_cpe1_ddr_mode0_slot07_1080p 1v_cpe1_ddr_mode0_slot08_1080p 1v_cpe1_ddr_mode0_slot09_1080p 1v_cpe1_ddr_mode0_slot10_1080p 1v_cpe1_ddr_mode0_slot11_1080p $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
# ===================================== hb_player case ==================================================
elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot00_4k_tuning_server"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -S 1 1 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "2v_cpe0_cimtp_mode0_slot00_4k_cpe1_ddr_mode1_slot04_4k_tuning_server"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_cimtp_mode0_slot00_4k_cpe1_ddr_mode1_slot04_4k.json"
	echo $p_vpm_file
	func_parse_params "-l=30" "-d=0" "-r=5" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -r ${p_run_time} -B1 -f ${p_raw_file_4k} -M 3 -Z ${p_isp_freeze} -S 1 1 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

# =====================================CPE0 MD5 case ==============================================
elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream0_dma1_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=1
	func_parse_params "-l=5" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $rgb888_md5 4_4_rgb888
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream0_dma2_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=2
	func_parse_params "-l=6" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw8_md5 4_4_raw8
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream0_dma3_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=3
	func_parse_params "-l=7" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw10_md5 4_4_raw10
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream0_dma4_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=4
	func_parse_params "-l=5" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw12_md5 4_4_raw12
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream0_dma5_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=5
	func_parse_params "-l=6" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw16_md5 4_4_raw16
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream0_dma6_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=6
	func_parse_params "-l=7" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw24_md5 4_4_raw24
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream0_dma7_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=7
	func_parse_params "-l=5" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $yuv444_md5 4_4_444
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream0_dma8_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=8
	func_parse_params "-l=6" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $yuv422_md5 4_4_422
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream0_dma9_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=9
	func_parse_params "-l=7" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $yuv420_md5 4_4_420
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream0_dma11_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=11
	func_parse_params "-l=5" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw12_md5 4_4_raw12
	ret=$((ret | $?))
	md5_check $yuv420_md5 4_4_420
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream0_dma12_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=12
	func_parse_params "-l=6" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw12_md5 4_4_raw12
	ret=$((ret | $?))
	md5_check $yuv422_md5 4_4_422
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream0_dma13_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=13
	func_parse_params "-l=7" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw16_md5 4_4_raw16
	ret=$((ret | $?))
	md5_check $yuv420_md5 4_4_420
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream0_dma14_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=14
	func_parse_params "-l=5" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw16_md5 4_4_raw16
	ret=$((ret | $?))
	md5_check $yuv422_md5 4_4_422
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream1_dma2_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=2
	func_parse_params "-l=6" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw8_md5 4_4_raw8
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream1_dma3_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=3
	func_parse_params "-l=7" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw10_md5 4_4_raw10
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream1_dma4_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=4
	func_parse_params "-l=5" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw12_md5 4_4_raw12
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream1_dma5_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=5
	func_parse_params "-l=6" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw16_md5 4_4_raw16
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream1_dma6_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=6
	func_parse_params "-l=7" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw24_md5 4_4_raw24
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream1_dma8_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=8
	func_parse_params "-l=5" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $yuv422_md5 4_4_422
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream1_dma12_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=12
	func_parse_params "-l=6" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $yuv422_md5 4_4_422
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_1080p_stream1_dma14_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=1
	p_isp_axi_mode=14
	func_parse_params "-l=7" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $yuv422_md5 4_4_422
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret
# =====================================CPE1 MD5 case ==============================================
elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream0_dma1_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=1
	func_parse_params "-l=5" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $rgb888_md5 4_4_rgb888
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream0_dma2_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=2
	func_parse_params "-l=6" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw8_md5 4_4_raw8
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream0_dma3_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=3
	func_parse_params "-l=7" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw10_md5 4_4_raw10
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream0_dma4_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=4
	func_parse_params "-l=5" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw12_md5 4_4_raw12
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream0_dma5_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=5
	func_parse_params "-l=6" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw16_md5 4_4_raw16
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream0_dma6_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=6
	func_parse_params "-l=7" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw24_md5 4_4_raw24
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream0_dma7_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=7
	func_parse_params "-l=5" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $yuv444_md5 4_4_444
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream0_dma8_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=8
	func_parse_params "-l=6" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $yuv422_md5 4_4_422
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream0_dma9_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=9
	func_parse_params "-l=7" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $yuv420_md5 4_4_420
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream0_dma11_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=11
	func_parse_params "-l=5" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw12_md5 4_4_raw12
	ret=$((ret | $?))
	md5_check $yuv420_md5 4_4_420
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream0_dma12_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=12
	func_parse_params "-l=6" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw12_md5 4_4_raw12
	ret=$((ret | $?))
	md5_check $yuv422_md5 4_4_422
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream0_dma13_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=13
	func_parse_params "-l=7" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw16_md5 4_4_raw16
	ret=$((ret | $?))
	md5_check $yuv420_md5 4_4_420
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream0_dma14_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=14
	func_parse_params "-l=5" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 0
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw16_md5 4_4_raw16
	ret=$((ret | $?))
	md5_check $yuv422_md5 4_4_422
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream1_dma2_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=2
	func_parse_params "-l=6" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw8_md5 4_4_raw8
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream1_dma3_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=3
	func_parse_params "-l=7" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw10_md5 4_4_raw10
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream1_dma4_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=4
	func_parse_params "-l=5" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw12_md5 4_4_raw12
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream1_dma5_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=5
	func_parse_params "-l=6" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw16_md5 4_4_raw16
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream1_dma6_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=6
	func_parse_params "-l=7" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw24_md5 4_4_raw24
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream1_dma9_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=9
	func_parse_params "-l=5" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $yuv420_md5 4_4_420
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream1_dma11_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=11
	func_parse_params "-l=6" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw12_md5 4_4_raw12
	ret=$((ret | $?))
	md5_check $yuv420_md5 4_4_420
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode0_slot04_1080p_stream1_dma13_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	p_isp_sched_mode=0
	p_isp_axi_mode=13
	func_parse_params "-l=7" "-d=1" "$@"
	json_setval ${p_vpm_file} isp_stream_output 1
	json_setval ${p_vpm_file} isp_dma_output_format $p_isp_axi_mode
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p_raw16} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	sleep 1
	md5_check $raw16_md5 4_4_raw16
	ret=$((ret | $?))
	md5_check $yuv420_md5 4_4_420
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot00_4k_output_multi"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	for i in {2..14}; do
		if [[ $i -eq 10 ]]; then
			continue
		fi
		json_setval ${p_vpm_file} isp_stream_output 0
		json_setval ${p_vpm_file} isp_dma_output_format  ${i}
		${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
		ret=$((ret | $?))
	done
	for i in {2..14}; do
		if [[ $i -eq 7 || $i -eq 9 || $i -eq 10 || $i -eq 11 || $i -eq 13 ]]; then
			continue
		fi
		json_setval ${p_vpm_file} isp_stream_output 1
		json_setval ${p_vpm_file} isp_dma_output_format  ${i}
		${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
		ret=$((ret | $?))
	done
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode1_slot04_4k_output_multi"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	for i in {2..14}; do
		if [[ $i -eq 10 ]]; then
			continue
		fi
		json_setval ${p_vpm_file} isp_stream_output 0
		json_setval ${p_vpm_file} isp_dma_output_format  ${i}
		${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -p16 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
		ret=$((ret | $?))
	done
	for i in {2..14}; do
		if [[ $i -eq 7 || $i -eq 8 || $i -eq 10 || $i -eq 12 || $i -eq 14 ]]; then
		# if [[ $i -eq 7 || $i -eq 8 || $i -eq 10 || $i -eq 12 || $i -eq 14 || $i -eq 9 || $i -eq 11 || $i -eq 13 ]]; then
			continue
		fi
		json_setval ${p_vpm_file} isp_stream_output 1
		json_setval ${p_vpm_file} isp_dma_output_format  ${i}
		${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_1080p} -p16 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
		ret=$((ret | $?))
	done
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== mp 12V cpe01 case ===================================================
elif test "$first_arg" == "mp_12v_cpe0_cimtp_ddr_mode0_slot0001_4k_slot04050607_1080p_cpe1_cimtp_ddr_mode0_slot00010203_1080p_slot0405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_muti_process 12 1v_cpe0_cimtp_mode0_slot00_4k 1v_cpe0_cimtp_mode0_slot01_4k 1v_cpe0_ddr_mode0_slot04_1080p 1v_cpe0_ddr_mode0_slot05_1080p 1v_cpe0_ddr_mode0_slot06_1080p 1v_cpe0_ddr_mode0_slot07_1080p 1v_cpe1_cimtp_mode0_slot00_4k 1v_cpe1_cimtp_mode0_slot01_4k 1v_cpe1_ddr_mode0_slot04_1080p 1v_cpe1_ddr_mode0_slot05_1080p 1v_cpe1_ddr_mode0_slot06_1080p 1v_cpe1_ddr_mode0_slot07_1080p $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_12v_cpe0_cimtp_ddr_mode1_slot0001_4k_slot04050607_1080p_cpe1_cimtp_ddr_mode1_slot00010203_1080p_slot0405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=1
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_muti_process 12 1v_cpe0_cimtp_mode0_slot00_4k 1v_cpe0_cimtp_mode0_slot01_4k 1v_cpe0_ddr_mode0_slot04_1080p 1v_cpe0_ddr_mode0_slot05_1080p 1v_cpe0_ddr_mode0_slot06_1080p 1v_cpe0_ddr_mode0_slot07_1080p 1v_cpe1_cimtp_mode0_slot00_4k 1v_cpe1_cimtp_mode0_slot01_4k 1v_cpe1_ddr_mode0_slot04_1080p 1v_cpe1_ddr_mode0_slot05_1080p 1v_cpe1_ddr_mode0_slot06_1080p 1v_cpe1_ddr_mode0_slot07_1080p $(func_get_params)
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "mp_12v_cpe0_cimtp_ddr_mode0_slot0001_4k_slot04050607_1080p_cpe1_cimtp_ddr_mode1_slot00010203_1080p_slot0405_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	file_mount ${p_vpm_file}
	func_muti_process 6 1v_cpe0_cimtp_mode0_slot00_4k 1v_cpe0_cimtp_mode0_slot01_4k 1v_cpe0_ddr_mode0_slot04_1080p 1v_cpe0_ddr_mode0_slot05_1080p 1v_cpe0_ddr_mode0_slot06_1080p 1v_cpe0_ddr_mode0_slot07_1080p $(func_get_params)
	ret=$?
	p_isp_sched_mode=1
	func_muti_process 6 1v_cpe1_cimtp_mode0_slot00_4k 1v_cpe1_cimtp_mode0_slot01_4k 1v_cpe1_ddr_mode0_slot04_1080p 1v_cpe1_ddr_mode0_slot05_1080p 1v_cpe1_ddr_mode0_slot06_1080p 1v_cpe1_ddr_mode0_slot07_1080p $(func_get_params)
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== dummy case ===================================================
elif test "$first_arg" == "1v_cpe0_ddr_mode0_slot04_4k_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode0_slot04_4k_dummy.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	func_parse_params "-l=5" "-d=0" "$@"
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe1_ddr_mode1_slot04_4k_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe1_ddr_mode0_slot04_1080p_dummy.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	func_parse_params "-l=5" "-d=0" "$@"
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "2v_cpe0_ddr_mode0_slot0405_4k_dummy_sync"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_cpe0_ddr_mode1_slot0405_4k_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_2v_dummy.json"
	p_isp_sched_mode=0
	func_parse_params "-l=5" "-d=0" "$@"
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -Z ${p_isp_freeze} -M 3  --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "4v_cpe0_ddr_mode0_slot04050607_4k_dummy"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_cpe0_ddr_mode0_slot04050607_4k_dummy.json"
	echo $p_vpm_file
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_4v_dummy.json"
	p_isp_sched_mode=0
	func_parse_params "-l=5" "-d=0" "$@"
	json_setval ${p_cam_file} format 784
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -Z ${p_isp_freeze} -M 15  --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== raw level ================================================
elif test "$first_arg" == "1v_cpe0_ddr_mode1_slot04_4k_dummy_raw_level"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode1_slot04_4k_dummy_raw_level.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_dummy.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	p_isp_sched_mode=1
	func_parse_params "-l=5" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	json_setval ${p_cam_file} format 784
	echo "======raw level 2========"
	json_setval ${p_vpm_file} output_raw_level 2
	json_setval ${p_vpm_file} isp_dma_output_format 5
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	echo "======raw level 3========"
	json_setval ${p_vpm_file} output_raw_level 3
	json_setval ${p_vpm_file} isp_dma_output_format 5
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$((ret | $?))
	echo "======raw level 4========"
	json_setval ${p_vpm_file} output_raw_level 4
	json_setval ${p_vpm_file} isp_dma_output_format 6
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$((ret | $?))
	echo "======raw level 5========"
	json_setval ${p_vpm_file} output_raw_level 5
	json_setval ${p_vpm_file} isp_dma_output_format 6
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode0_slot00_4k_raw_level"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	echo "======raw level 2========"
	json_setval ${p_vpm_file} output_raw_level 2
	json_setval ${p_vpm_file} isp_dma_output_format 5
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	echo "======raw level 3========"
	json_setval ${p_vpm_file} output_raw_level 3
	json_setval ${p_vpm_file} isp_dma_output_format 5
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$((ret | $?))
	echo "======raw level 4========"
	json_setval ${p_vpm_file} output_raw_level 4
	json_setval ${p_vpm_file} isp_dma_output_format 6
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$((ret | $?))
	echo "======raw level 5========"
	json_setval ${p_vpm_file} output_raw_level 5
	json_setval ${p_vpm_file} isp_dma_output_format 6
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "1v_cpe0_cimtp_mode2_slot00_4k_raw_level"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_cimtp_mode0_slot00_4k.json"
	echo $p_vpm_file
	p_isp_sched_mode=2
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	echo "======raw level 2========"
	json_setval ${p_vpm_file} output_raw_level 2
	json_setval ${p_vpm_file} isp_dma_output_format 5
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	echo "======raw level 3========"
	json_setval ${p_vpm_file} output_raw_level 3
	json_setval ${p_vpm_file} isp_dma_output_format 5
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$((ret | $?))
	echo "======raw level 4========"
	json_setval ${p_vpm_file} output_raw_level 4
	json_setval ${p_vpm_file} isp_dma_output_format 6
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$((ret | $?))
	echo "======raw level 5========"
	json_setval ${p_vpm_file} output_raw_level 5
	json_setval ${p_vpm_file} isp_dma_output_format 6
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} -B1 -f ${p_raw_file_4k_raw16} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$((ret | $?))
	file_umount ${p_vpm_file}
	exit $ret
# =========================================== context feedback case ==============================================
elif test "$first_arg" == "ovx8b_1v_rx0_cim_otf_isp_mode2_context_feedback"; then
	echo "Run $first_arg"
	$(rm -f *.yuv *.raw *.ctx)
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx0_cim_otf_isp_mode2_4k_get_context.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_ovx8blceFov120.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	func_parse_params "-l=10" "-d=1" "$@"
	${COMMON_DIR}vpm_gtest -Z 2 -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode1_slot04_4k.json"
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} --gtest_filter=VpmIspModuleTest.vapi_isp_set_context
	ret=$((ret | $?))
	for i in {1..10}
	do
		md5_s0=$(md5sum *s0*_"$i"_*.yuv | awk '{print $1}')
		md5_s4=$(md5sum *s4*_"$i"_*.yuv | awk '{print $1}')
		if [ "$md5_s0" == "$md5_s4" ]; then
			echo "$md5_s0"
		else
			echo "scr_md5=$md5_s0,dst_md5=$md5_s4,not equal!"
			ret=$((ret | 1))
		fi
	done
	if [ $ret -eq 0 ]; then
		echo "context feedback md5 check success"
	else
		echo "context feedback md5 check failed"
	fi
	exit $ret

elif test "$first_arg" == "ovx8b_1v_rx0_cim_otf_isp_mode1_context_feedback"; then
	echo "Run $first_arg"
	$(rm -f *.yuv *.raw *.ctx)
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx0_cim_otf_isp_mode1_4k_get_context.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_ovx8blceFov120.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	func_parse_params "-l=10" "-d=1" "$@"
	${COMMON_DIR}vpm_gtest -Z 2 -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode1_slot04_4k.json"
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} --gtest_filter=VpmIspModuleTest.vapi_isp_set_context
	ret=$((ret | $?))
	for i in {1..10}
	do
		md5_s0=$(md5sum *s0*_"$i"_*.yuv | awk '{print $1}')
		md5_s4=$(md5sum *s4*_"$i"_*.yuv | awk '{print $1}')
		if [ "$md5_s0" == "$md5_s4" ]; then
			echo "$md5_s0"
		else
			echo "scr_md5=$md5_s0,dst_md5=$md5_s4,not equal!"
			ret=$((ret | 1))
		fi
	done
	if [ $ret -eq 0 ]; then
		echo "context feedback md5 check success"
	else
		echo "context feedback md5 check failed"
	fi
	exit $ret

elif test "$first_arg" == "ovx3c_1v_rx0_cim_otf_isp_mode2_context_feedback"; then
	echo "Run $first_arg"
	$(rm -f *.yuv *.raw *.ctx)
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx0_cim_otf_isp_mode2_1280p_get_context.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_ovx3clceFov60.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	func_parse_params "-l=10" "-d=1" "$@"
	${COMMON_DIR}vpm_gtest -Z 2 -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode1_slot04_1280p.json"
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} --gtest_filter=VpmIspModuleTest.vapi_isp_set_context
	ret=$((ret | $?))
	for i in {1..10}
	do
		md5_s0=$(md5sum *s0*_"$i"_*.yuv | awk '{print $1}')
		md5_s4=$(md5sum *s4*_"$i"_*.yuv | awk '{print $1}')
		if [ "$md5_s0" == "$md5_s4" ]; then
			echo "$md5_s0"
		else
			echo "scr_md5=$md5_s0,dst_md5=$md5_s4,not equal!"
			ret=$((ret | 1))
		fi
	done
	if [ $ret -eq 0 ]; then
		echo "context feedback md5 check success"
	else
		echo "context feedback md5 check failed"
	fi
	exit $ret

elif test "$first_arg" == "ovx3c_1v_rx0_cim_otf_isp_mode1_context_feedback"; then
	echo "Run $first_arg"
	$(rm -f *.yuv *.raw *.ctx)
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx0_cim_otf_isp_mode1_1280p_get_context.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_ovx3clceFov60.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	func_parse_params "-l=10" "-d=1" "$@"
	${COMMON_DIR}vpm_gtest -Z 2 -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_cpe0_ddr_mode1_slot04_1280p.json"
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} --gtest_filter=VpmIspModuleTest.vapi_isp_set_context
	ret=$((ret | $?))
	for i in {1..10}
	do
		md5_s0=$(md5sum *s0*_"$i"_*.yuv | awk '{print $1}')
		md5_s4=$(md5sum *s4*_"$i"_*.yuv | awk '{print $1}')
		if [ "$md5_s0" == "$md5_s4" ]; then
			echo "$md5_s0"
		else
			echo "scr_md5=$md5_s0,dst_md5=$md5_s4,not equal!"
			ret=$((ret | 1))
		fi
	done
	if [ $ret -eq 0 ]; then
		echo "context feedback md5 check success"
	else
		echo "context feedback md5 check failed"
	fi
	exit $ret
# =========================================== sensor case ==============================================
elif test "$first_arg" == "ovx8d_2v_rx0_cim_ddr_isp_otf_pym_sync"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_rx0_cim_ddr_isp_otf_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_2v_ovx8d.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -M3 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	exit $ret

elif test "$first_arg" == "ovx8b_2v_rx0_cim_ddr_isp_otf_pym_sync"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_2v_rx0_cim_ddr_isp_otf_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_2v_ovx8b.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -M3 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	exit $ret

elif test "$first_arg" == "ovx8blceFov120_1v_rx0_cim_otf_isp0_ddr_pym_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx0_cim_otf_isp_ddr_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_ovx8blceFov120.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	exit $ret

elif test "$first_arg" == "ovx8blce_1v_rx0_cim_otf_isp0_otf_pym_recovery"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx0_cim_otf_isp_otf_pym_mode2_4k.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_ovx8blceFov120.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	func_parse_params "-l=1000" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test &
	sleep 3
	i2ctransfer -y -f 1 w3@0x29 0x04 0x0b 0x00
	sleep 1
	i2ctransfer -y -f 1 w3@0x29 0x04 0x0b 0x02
	sleep 1
	func_clear_process 2
	exit 0

elif test "$first_arg" == "ovx8blceFov120_1v_rx0_cim_otf_isp0_otf_pym_4k_cond"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx0_cim_otf_isp_otf_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_ovx8blceFov120.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	func_parse_params "-l=30" "-d=0" "$@"

	echo "isp_output_format: yuv422"
	json_setval ${p_vpm_file} isp_dma_output_format 8
	${COMMON_DIR}vpm_gtest -T 0 -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.vapi_isp_cond_test
	ret=$?

	echo "isp_output_format: raw12"
	json_setval ${p_vpm_file} isp_dma_output_format 4
	${COMMON_DIR}vpm_gtest -T 0 -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.vapi_isp_cond_test
	ret=$((ret | $?))

	echo "isp_output_format: raw16+yuv422"
	json_setval ${p_vpm_file} isp_dma_output_format 14
	${COMMON_DIR}vpm_gtest -T 0 -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -Z ${p_isp_freeze} -p0 --gtest_filter=VpmIspModuleTest.vapi_isp_cond_test
	ret=$((ret | $?))
	if [ $ret -eq 0 ]; then
		echo PASSED
	else
		echo FAILED
	fi
	exit $ret

elif test "$first_arg" == "ovx8blceFov30_1v_rx0_cim_otf_isp0_otf_pym_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx0_cim_otf_isp_otf_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_ovx8blceFov30.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	exit $ret

elif test "$first_arg" == "ovx3clceFov100_1v_rx0_cim_ddr_isp0_1280p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx0_cim_ddr_isp0_1280p.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_ovx3clceFov100.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	exit $ret

elif test "$first_arg" == "ovx3clceFov60_1v_rx0_cim_ddr_isp1_1280p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx0_cim_ddr_isp1_1280p.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_1v_ovx3clceFov60.json"
	echo "vpm_file:${p_vpm_file}"
	echo "cam_file:${p_cam_file}"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	exit $ret

elif test "$first_arg" == "sunny0820_1v_rx0_cim_otf_isp_ddr_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx0_cim_otf_isp_ddr_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_sunny0820.json"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	exit $ret

elif test "$first_arg" == "sunny0820_1v_rx0_cim_otf_isp_otf_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx0_cim_otf_isp_otf_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_sunny0820.json"
	p_isp_sched_mode=0
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	exit $ret

elif test "$first_arg" == "sunny0820_1v_rx2_cim_ddr_isp_ddr_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx2_cim_ddr_isp_ddr_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_sunny0820.json"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	exit $ret

elif test "$first_arg" == "sunny0820_1v_rx2_cim_ddr_isp_otf_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx2_cim_ddr_isp_otf_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_sunny0820.json"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	exit $ret

elif test "$first_arg" == "sensing0820_1v_rx0_cim_otf_isp_ddr_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx0_cim_otf_isp_ddr_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_sensing0820.json"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	exit $ret

elif test "$first_arg" == "sensing0820_1v_rx0_cim_otf_isp_otf_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx0_cim_otf_isp_otf_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_sensing0820.json"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	exit $ret

elif test "$first_arg" == "sensing0820_1v_rx2_cim_ddr_isp_ddr_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx2_cim_ddr_isp_ddr_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_sensing0820.json"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	exit $ret

elif test "$first_arg" == "sensing0820_1v_rx2_cim_ddr_isp_otf_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_1v_rx2_cim_ddr_isp_otf_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_sensing0820.json"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -p0 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_test
	ret=$?
	exit $ret

elif test "$first_arg" == "sensingx3c_4v_rx0_cim_otf_isp_otf_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_rx0_cim_otf_isp_otf_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_sensingx3c.json"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -M 15 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	exit $ret

elif test "$first_arg" == "sensingx3c_4v_rx0_cim_otf_isp_ddr_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_rx0_cim_otf_isp_ddr_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_sensingx3c.json"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -M 15 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	exit $ret

elif test "$first_arg" == "sensingx3c_4v_rx3_cim_ddr_isp_otf_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_rx3_cim_ddr_isp_otf_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_sensingx3c.json"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -M 15 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	exit $ret

elif test "$first_arg" == "sensingx3c_4v_rx3_cim_ddr_isp_ddr_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/vpm_config_4v_rx3_cim_ddr_isp_ddr_pym.json"
	p_cam_file="/app/testcase/S09_VPS/testsuite/cfg/isp_module_test/hb_j6dev_sensingx3c.json"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -X ${p_vio_start_stop} -S ${p_hbplayer_show} -v ${p_vpm_file} -c ${p_cam_file} -l ${p_loop} -d ${p_dump} -M 15 --gtest_filter=VpmIspModuleTest.${api_list[${p_isp_api}]}_isp_multi_test
	ret=$?
	exit $ret

# =========================================== cim-isp case ===================================================
elif test "$first_arg" == "1v_cpe0_tp_cim_online_isp_mode2_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/1v_cpe0_tp_cim_online_isp_mode2_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.1v_cpe0_tp_cim_online_isp_mode2_4k
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "1v_cpe0_tp_cim_ddr_isp_mode0_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp/1v_cpe0_tp_cim_ddr_isp_mode0_4k/vpm_config.json" -p 0 -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.1v_cpe0_tp_cim_ddr_isp_mode0_4k
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "1v_cpe0_tp_cim_rgbir_online_isp_mode1_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/1v_cpe0_tp_cim_rgbir_online_isp_mode1_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.1v_cpe0_tp_cim_rgbir_online_isp_mode1_4k
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "1v_cpe0_tp_cim_rgbir_ddr_isp_mode0_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/1v_cpe0_tp_cim_rgbir_ddr_isp_mode0_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.1v_cpe0_tp_cim_rgbir_ddr_isp_mode0_4k
	file_umount ${p_vpm_file}
elif test "$first_arg" == "1v_cpe0_tp_cim_src_roi_isp_mode0_muilt_size"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/1v_cpe0_tp_cim_src_roi_isp_mode0_muilt_size/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.1v_cpe0_tp_cim_src_roi_isp_mode0_muilt_size
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "2v_cpe0_cim0_isp0_mode0_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/2v_cpe0_cim0_isp0_mode0_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.2v_cpe0_cim0_isp0_mode0_4k
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "9v_cpe0_cim0_isp0_mode0_720p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/9v_cpe0_cim0_isp0_mode0_720p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.9v_cpe0_cim0_isp0_mode0_720p
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "1v_cpe1_tp_cim_online_isp_mode2_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/1v_cpe1_tp_cim_online_isp_mode2_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.1v_cpe1_tp_cim_online_isp_mode2_4k
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "1v_cpe1_tp_cim_ddr_isp_mode0_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/1v_cpe1_tp_cim_ddr_isp_mode0_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.1v_cpe1_tp_cim_ddr_isp_mode0_4k
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "1v_cpe1_tp_cim_rgbir_online_isp_mode1_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/1v_cpe1_tp_cim_rgbir_online_isp_mode1_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.1v_cpe1_tp_cim_rgbir_online_isp_mode1_4k
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "1v_cpe1_tp_cim_rgbir_ddr_isp_mode0_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/1v_cpe1_tp_cim_rgbir_ddr_isp_mode0_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.1v_cpe1_tp_cim_rgbir_ddr_isp_mode0_4k
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "1v_cpe1_tp_cim_src_roi_isp_mode0_muilt_size"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/1v_cpe1_tp_cim_src_roi_isp_mode0_muilt_size/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.1v_cpe1_tp_cim_src_roi_isp_mode0_muilt_size
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "2v_cpe1_cim1_isp1_mode0_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/2v_cpe1_cim1_isp1_mode0_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.2v_cpe1_cim1_isp1_mode0_4k
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "9v_cpe1_cim1_isp1_mode0_720p"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/9v_cpe1_cim1_isp1_mode0_720p/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.9v_cpe1_cim1_isp1_mode0_720p
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "2v_cpe01_cim0_ddr_isp1_cim1_ddr_isp0_mode01_cross0110_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/2v_cpe01_cim0_ddr_isp1_cim1_ddr_isp0_mode01_cross0110_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.2v_cpe01_cim0_ddr_isp1_cim1_ddr_isp0_mode01_cross0110_4k
	file_umount ${p_vpm_file}
elif test "$first_arg" == "8v_cpe01_cim0_ddr_isp1_cim1_ddr_isp0_mode01_cross0110_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/8v_cpe01_cim0_ddr_isp1_cim1_ddr_isp0_mode01_cross0110_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.8v_cpe01_cim0_ddr_isp1_cim1_ddr_isp0_mode01_cross0110_4k
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "2v_cpe0_cim0_ddr_isp0_mode0_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/2v_cpe0_cim0_ddr_isp0_mode0_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmCimIspTest.2v_cpe0_cim0_ddr_isp0_mode0_4k
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret
elif test "$first_arg" == "2v_cpe1_cim1_ddr_isp1_mode0_4k"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/2v_cpe1_cim1_ddr_isp1_mode0_4k/vpm_config.json"
	func_parse_params "-l=30" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode $p_isp_sched_mode
	${COMMON_DIR}vpm_gtest -v ${p_vpm_file}  -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -M 3 \
	--gtest_filter=VpmScenarioTest.multi_streams_isp
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

# =========================================== isp stl case ===================================================
elif test "$first_arg" == "isp_hw0_stl_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 51
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 52
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 53
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 54
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 55
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 56
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 57
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 58
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 59
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 60
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 61
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 62
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 63
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 64
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 65
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 66
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 67
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 68
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 69
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 70
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 71
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 72
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 73
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 74
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 75
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 76
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 77
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 78
	func_stl_inject ${p_loop} 1 -F 1 -m 501 -f 12 -c 80

elif test "$first_arg" == "isp_hw1_stl_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 51
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 52
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 53
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 54
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 55
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 56
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 57
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 58
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 59
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 60
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 61
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 62
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 63
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 64
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 65
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 66
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 67
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 68
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 69
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 70
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 71
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 72
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 73
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 74
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 75
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 76
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 77
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 78
	func_stl_inject ${p_loop} 1 -F 1 -m 502 -f 13 -c 80
else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"
fi
