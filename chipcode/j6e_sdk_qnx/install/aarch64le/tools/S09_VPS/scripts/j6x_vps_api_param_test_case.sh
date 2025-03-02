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

yuv420_md5=d0799a1a4d293c2c9afaeb9bf6c8723a
yuv422_md5=28662062fb6b9b7753df15810dc44448
yuv444_md5=1c75332ea8b766ad9558cce10a35124d
raw8_md5=51aad450e845426bc7a2ef90759ca00e
raw10_md5=d3eb9332b11ce601ae6c7fc0a4194382
raw12_md5=be7c2fda02123c5669000a151aa2546d
raw16_md5=f422269bc5e9da3e1984e738ad7beab0
raw24_md5=34f41e28ee008909ab0f780d2834aef2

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
		umount ${dir}
	fi

	mountpoint -q ${dir}
	if [ $? -eq 0 ]; then
		echo $dir mountpoint check failed
		return 0
	fi

	mount_dir=${p_mount_dir}${dir}
	mkdir -p ${mount_dir}
	cp -rf ${dir}/* ${mount_dir}
	mount --bind ${mount_dir} ${dir}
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
	file_umount ${p_vpm_file}
	exit 0
}

trap cleanup INT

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

function json_setstr() {
	if [ ! -f "$1" ]; then
		echo "=====================Error: json file $1 does not exist."
		return 1
	fi

	if [ -z "$3" ]; then
		return 0
	fi

	file_mount $1
	escaped_value=$(sed 's/[\*\.&/]/\\&/g' <<< "$3")
	pattern="\"$2\": *[\"'].*[\"']"
	sed -i "s/$pattern/\"$2\": \"$escaped_value\"/g" $1
	output=$(grep "\"$2\": \"$3\"" $1)
	if [ -n "$output" ]; then
		echo "$1 replaced successfully. \"$2\": \"$escaped_value\""
	else
		echo "ERROR $2 replaced failed!!!!!!!!!!!!!!!!!!!!!!!!!"
	fi
}

# =========================================== vps api case sets ===================================================
if test "$first_arg" == "api_ynr_link_mode_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} link_mode 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_link_mode_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_link_mode_is_1"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} link_mode 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_link_mode_is_1
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_link_mode_is_2"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} link_mode 2
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_link_mode_is_2
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_link_mode_is_3"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} link_mode 3
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_link_mode_is_3
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_sched_mode_is_2_link_mode_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/1v_cpe1_ddr_isp1_ynr1_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode 2
	json_setval ${p_vpm_file} link_mode 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_sched_mode_is_2_link_mode_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_sched_mode_is_0_link_mode_is_2"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/1v_cpe1_ddr_isp1_ynr1_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} sched_mode 0
	json_setval ${p_vpm_file} link_mode 2
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_sched_mode_is_0_link_mode_is_2
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_bind_vin_link_mode_is_1"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_ynr/1v_cpe1_tp_cim1_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} link_mode 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_bind_vin_link_mode_is_1
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_link_mode_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} link_mode -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_link_mode_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_link_mode_is_100"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} link_mode 100
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_link_mode_is_100
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_ch_img_width_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ch_img_width -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_ch_img_width_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_ch_img_width_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ch_img_width 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_ch_img_width_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_ch_img_width_is_4"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ch_img_width 4
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_ch_img_width_is_4
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_ch_img_width_is_4098"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ch_img_width 4098
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_ch_img_width_is_4098
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_ch_img_width_is_odd"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ch_img_width 119
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_ch_img_width_is_odd
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_ch_img_height_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ch_img_height -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_ch_img_height_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_ch_img_height_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ch_img_height 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_ch_img_height_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_ch_img_height_is_4"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ch_img_height 4
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_ch_img_height_is_4
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_ch_img_height_is_4098"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ch_img_height 4098
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_ch_img_height_is_4098
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_ynr_ch_img_height_is_odd"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ch_img_height 119
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_ynr_ch_img_height_is_odd
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_output_buf_num_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} output_buf_num 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_output_buf_num_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_output_buf_num_is_100"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} output_buf_num 100
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_output_buf_num_is_100
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_hw_id_is_2"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 2
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_hw_id_is_2
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_hw_id_is_4"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_hw_id_is_4
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_hw_id_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_hw_id_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_mode_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} pym_mode -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_mode_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_mode_is_5"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} pym_mode 5
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_mode_is_5
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_mode_is_4_isp_sched_mode_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} pym_mode 4
	json_setval ${p_vpm_file} sched_mode 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_mode_is_4_isp_sched_mode_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_mode_is_3_isp_sched_mode_is_1"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} pym_mode 3
	json_setval ${p_vpm_file} sched_mode 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_mode_is_3_isp_sched_mode_is_1
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_mode_is_0_isp_sched_mode_is_2"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} pym_mode 2
	json_setval ${p_vpm_file} sched_mode 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_mode_is_0_isp_sched_mode_is_2
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_layer_num_trans_next_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} layer_num_trans_next -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_layer_num_trans_next_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_layer_num_trans_next_is_100"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} layer_num_trans_next 100
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_layer_num_trans_next_is_100
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_layer_num_trans_next_is_3_but_ds_is_only_1"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} layer_num_trans_next 3
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_layer_num_trans_next_is_3_but_ds_is_only_1
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_src_in_width_is_greater_than_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_in_width 2688
	json_setval ${p_vpm_file} src_in_stride_y 2688
	json_setval ${p_vpm_file} src_in_stride_uv 2688
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_src_in_width_is_greater_than_real
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_pym0_src_in_height_is_greater_than_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_in_height 1944
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_src_in_height_is_greater_than_real
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_src_in_width_is_smaller_than_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_in_width 960
	json_setval ${p_vpm_file} src_in_stride_y 960
	json_setval ${p_vpm_file} src_in_stride_uv 960
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_src_in_width_is_smaller_than_real
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_pym0_src_in_height_is_smaller_than_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_in_height 720
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_src_in_height_is_smaller_than_real
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_src_size_is_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_src_size_is_real
	ret=$?
	exit $ret


elif test "$first_arg" == "api_pym0_src_in_stride_y_is_not_16bit_aligned"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_in_stride_y 2687
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_src_in_stride_y_is_not_16bit_aligned
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_src_in_stride_uv_is_not_16bit_aligned"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_in_stride_uv 2687
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_src_in_stride_uv_is_not_16bit_aligned
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_bl_max_layer_en_is_greater_than_5"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} bl_max_layer_en 6
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_bl_max_layer_en_is_greater_than_5
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_bl_max_layer_en_is_less_than_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} bl_max_layer_en -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_bl_max_layer_en_is_less_than_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_bl_max_layer_en_is_5"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} bl_max_layer_en 5
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_bl_max_layer_en_is_5
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_bl_max_layer_en_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} bl_max_layer_en 0
	json_setval ${p_vpm_file} ds_roi_sel 0
	json_setval ${p_vpm_file} ds_roi_layer 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_bl_max_layer_en_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_layer_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_layer -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_layer_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_sel_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_sel -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_sel_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_sel_is_2"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_sel 2
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_sel_is_2
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_sel_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_sel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_sel_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_sel_is_1"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vpf_case/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_sel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_sel_is_1
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_sel_is_0_ds_roi_layer_is_1"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_sel 0
	json_setval ${p_vpm_file} ds_roi_layer 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_sel_is_0_ds_roi_layer_is_1
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_sel_is_0_ds_roi_layer_is_1"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_sel 0
	json_setval ${p_vpm_file} ds_roi_layer 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_sel_is_0_ds_roi_layer_is_1
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_bl_without_enable"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} bl_max_layer_en 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_bl_without_enable
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_start_top_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_start_top -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_start_top_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_start_left_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_start_left -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_start_left_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_region_width_is_less_than_32"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_region_width 31
	json_setval ${p_vpm_file} ds_roi_out_width 31
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_region_width_is_less_than_32
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_region_height_is_less_than_32"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_region_height 31
	json_setval ${p_vpm_file} ds_roi_out_height 31
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_region_height_is_less_than_32
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_region_size_is_32x32"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_region_height 32
	json_setval ${p_vpm_file} ds_roi_region_width 32
	json_setval ${p_vpm_file} ds_roi_out_height 32
	json_setval ${p_vpm_file} ds_roi_out_width 32
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_region_size_is_32x32
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_crop_start_is_half_of_base_and_width_is_greater_than_base"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_start_top 960
	json_setval ${p_vpm_file} ds_roi_start_left 540
	json_setval ${p_vpm_file} ds_roi_region_width 1921
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_crop_start_is_half_of_base_and_width_is_greater_than_base
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_crop_start_is_half_of_base_and_height_is_greater_than_base"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_start_top 960
	json_setval ${p_vpm_file} ds_roi_start_left 540
	json_setval ${p_vpm_file} ds_roi_region_height 1081
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_crop_start_is_half_of_base_and_height_is_greater_than_base
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_stride_y_is_not_16bit_aligned"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_wstride_y 121
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_stride_y_is_not_16bit_aligned
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_stride_uv_is_not_16bit_aligned"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_wstride_uv 121
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_stride_uv_is_not_16bit_aligned
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_out_width_is_greater_than_ds_roi_region_width"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_out_width 1921
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_out_width_is_greater_than_ds_roi_region_width
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_out_height_is_greater_than_ds_roi_region_height"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_out_height 1081
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_out_height_is_greater_than_ds_roi_region_height
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_out_size_is_equal_to_ds_roi_region_size"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_out_size_is_equal_to_ds_roi_region_size
	ret=$?
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_out_size_is_smaller_than_32x32"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_out_width 31
	json_setval ${p_vpm_file} ds_roi_out_height 31
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_out_size_is_smaller_than_32x32
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_out_width_is_smaller_than_supported_reduction_ratio"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_out_width 959
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_out_width_is_smaller_than_supported_reduction_ratio
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym0_ds_roi_out_height_is_smaller_than_supported_reduction_ratio"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} ds_roi_out_height 539
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym0_ds_roi_out_height_is_smaller_than_supported_reduction_ratio
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_src_in_width_is_greater_than_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} src_in_width 2688
	json_setval ${p_vpm_file} src_in_stride_y 2688
	json_setval ${p_vpm_file} src_in_stride_uv 2688
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_src_in_width_is_greater_than_real
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_pym1_src_in_height_is_greater_than_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} src_in_height 1944
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_src_in_height_is_greater_than_real
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_src_in_width_is_smaller_than_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} src_in_width 960
	json_setval ${p_vpm_file} src_in_stride_y 960
	json_setval ${p_vpm_file} src_in_stride_uv 960
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_src_in_width_is_smaller_than_real
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_src_in_height_is_smaller_than_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} src_in_height 720
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_src_in_height_is_smaller_than_real
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_src_size_is_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_src_size_is_real
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_src_in_stride_y_is_not_16bit_aligned"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} src_in_stride_y 2687
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_src_in_stride_y_is_not_16bit_aligned
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_src_in_stride_uv_is_not_16bit_aligned"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} src_in_stride_uv 2687
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_src_in_stride_uv_is_not_16bit_aligned
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_bl_max_layer_en_is_greater_than_5"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} bl_max_layer_en 6
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_bl_max_layer_en_is_greater_than_5
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_bl_max_layer_en_is_less_than_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} bl_max_layer_en -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_bl_max_layer_en_is_less_than_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_bl_max_layer_en_is_5"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} bl_max_layer_en 5
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_bl_max_layer_en_is_5
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_bl_max_layer_en_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} bl_max_layer_en 0
	json_setval ${p_vpm_file} ds_roi_sel 0
	json_setval ${p_vpm_file} ds_roi_layer 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_bl_max_layer_en_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_layer_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_layer -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_layer_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_sel_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_sel -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_sel_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_sel_is_2"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_sel 2
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_sel_is_2
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_sel_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_sel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_sel_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_sel_is_1"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_sel 1
	json_setval ${p_vpm_file} ds_roi_region_width 960
	json_setval ${p_vpm_file} ds_roi_region_height 540
	json_setval ${p_vpm_file} ds_roi_out_width 960
	json_setval ${p_vpm_file} ds_roi_out_height 540
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_sel_is_1
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_sel_is_0_ds_roi_layer_is_1"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_sel 0
	json_setval ${p_vpm_file} ds_roi_layer 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_sel_is_0_ds_roi_layer_is_1
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_bl_without_enable"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} bl_max_layer_en 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_bl_without_enable
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_start_top_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_start_top -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_start_top_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_start_left_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_start_left -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_start_left_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_region_width_is_less_than_32"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_region_width 31
	json_setval ${p_vpm_file} ds_roi_out_width 31
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_region_width_is_less_than_32
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_region_height_is_less_than_32"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_region_height 31
	json_setval ${p_vpm_file} ds_roi_out_height 31
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_region_height_is_less_than_32
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_region_size_is_32x32"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_region_height 32
	json_setval ${p_vpm_file} ds_roi_region_width 32
	json_setval ${p_vpm_file} ds_roi_out_height 32
	json_setval ${p_vpm_file} ds_roi_out_width 32
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_region_size_is_32x32
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_crop_start_is_half_of_base_and_width_is_greater_than_base"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_start_top 960
	json_setval ${p_vpm_file} ds_roi_start_left 540
	json_setval ${p_vpm_file} ds_roi_region_width 1921
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_crop_start_is_half_of_base_and_width_is_greater_than_base
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_crop_start_is_half_of_base_and_height_is_greater_than_base"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_start_top 960
	json_setval ${p_vpm_file} ds_roi_start_left 540
	json_setval ${p_vpm_file} ds_roi_region_height 1081
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_crop_start_is_half_of_base_and_height_is_greater_than_base
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_stride_y_is_not_16bit_aligned"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_wstride_y 121
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_stride_y_is_not_16bit_aligned
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_stride_uv_is_not_16bit_aligned"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_wstride_uv 121
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_stride_uv_is_not_16bit_aligned
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_out_width_is_greater_than_ds_roi_region_width"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_out_width 1921
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_out_width_is_greater_than_ds_roi_region_width
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_out_height_is_greater_than_ds_roi_region_height"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_out_height 1081
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_out_height_is_greater_than_ds_roi_region_height
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_out_size_is_equal_to_ds_roi_region_size"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_out_size_is_equal_to_ds_roi_region_size
	ret=$?
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_out_size_is_smaller_than_32x32"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_out_width 31
	json_setval ${p_vpm_file} ds_roi_out_height 31
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_out_size_is_smaller_than_32x32
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_out_width_is_smaller_than_supported_reduction_ratio"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_out_width 959
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_out_width_is_smaller_than_supported_reduction_ratio
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym1_ds_roi_out_height_is_smaller_than_supported_reduction_ratio"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 1
	json_setval ${p_vpm_file} ds_roi_out_height 539
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym1_ds_roi_out_height_is_smaller_than_supported_reduction_ratio
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_src_in_width_is_greater_than_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} src_in_width 2688
	json_setval ${p_vpm_file} src_in_stride_y 2688
	json_setval ${p_vpm_file} src_in_stride_uv 2688
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_src_in_width_is_greater_than_real
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret

elif test "$first_arg" == "api_pym4_src_in_height_is_greater_than_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} src_in_height 1944
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_src_in_height_is_greater_than_real
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_src_in_width_is_smaller_than_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} src_in_width 960
	json_setval ${p_vpm_file} src_in_stride_y 960
	json_setval ${p_vpm_file} src_in_stride_uv 960
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_src_in_width_is_smaller_than_real
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_src_in_height_is_smaller_than_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} src_in_height 720
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_src_in_height_is_smaller_than_real
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_src_size_is_real"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_src_size_is_real
	ret=$?
	exit $ret


elif test "$first_arg" == "api_pym4_src_in_stride_y_is_not_16bit_aligned"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} src_in_stride_y 2687
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_src_in_stride_y_is_not_16bit_aligned
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_src_in_stride_uv_is_not_16bit_aligned"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} src_in_stride_uv 2687
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_src_in_stride_uv_is_not_16bit_aligned
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_bl_max_layer_en_is_greater_than_5"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} bl_max_layer_en 6
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_bl_max_layer_en_is_greater_than_5
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_bl_max_layer_en_is_less_than_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} bl_max_layer_en -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_bl_max_layer_en_is_less_than_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_bl_max_layer_en_is_5"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} bl_max_layer_en 5
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_bl_max_layer_en_is_5
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_bl_max_layer_en_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} bl_max_layer_en 0
	json_setval ${p_vpm_file} ds_roi_sel 0
	json_setval ${p_vpm_file} ds_roi_layer 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_bl_max_layer_en_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_layer_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_layer -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_layer_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_sel_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_sel -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_sel_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_sel_is_2"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_sel 2
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_sel_is_2
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_sel_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_sel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_sel_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_sel_is_1"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_sel 1
	json_setval ${p_vpm_file} ds_roi_region_width 960
	json_setval ${p_vpm_file} ds_roi_region_height 540
	json_setval ${p_vpm_file} ds_roi_out_width 960
	json_setval ${p_vpm_file} ds_roi_out_height 540
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_sel_is_1
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_sel_is_0_ds_roi_layer_is_1"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_sel 0
	json_setval ${p_vpm_file} ds_roi_layer 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_sel_is_0_ds_roi_layer_is_1
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_bl_without_enable"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ddr_pym0_4k_set_bl_max_layer_en/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} bl_max_layer_en 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_bl_without_enable
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_start_top_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_start_top -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_start_top_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_start_left_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_start_left -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_start_left_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_region_width_is_less_than_32"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_region_width 31
	json_setval ${p_vpm_file} ds_roi_out_width 31
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_region_width_is_less_than_32
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_region_height_is_less_than_32"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_region_height 31
	json_setval ${p_vpm_file} ds_roi_out_height 31
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_region_height_is_less_than_32
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_region_size_is_32x32"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_region_height 32
	json_setval ${p_vpm_file} ds_roi_region_width 32
	json_setval ${p_vpm_file} ds_roi_out_height 32
	json_setval ${p_vpm_file} ds_roi_out_width 32
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_region_size_is_32x32
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_crop_start_is_half_of_base_and_width_is_greater_than_base"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_start_top 960
	json_setval ${p_vpm_file} ds_roi_start_left 540
	json_setval ${p_vpm_file} ds_roi_region_width 1921
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_crop_start_is_half_of_base_and_width_is_greater_than_base
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_crop_start_is_half_of_base_and_height_is_greater_than_base"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_start_top 960
	json_setval ${p_vpm_file} ds_roi_start_left 540
	json_setval ${p_vpm_file} ds_roi_region_height 1081
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_crop_start_is_half_of_base_and_height_is_greater_than_base
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_stride_y_is_not_16bit_aligned"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_wstride_y 121
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_stride_y_is_not_16bit_aligned
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_stride_uv_is_not_16bit_aligned"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_wstride_uv 121
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_stride_uv_is_not_16bit_aligned
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_out_width_is_greater_than_ds_roi_region_width"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_out_width 1921
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_out_width_is_greater_than_ds_roi_region_width
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_out_height_is_greater_than_ds_roi_region_height"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_out_height 1081
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_out_height_is_greater_than_ds_roi_region_height
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_out_size_is_equal_to_ds_roi_region_size"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_out_size_is_equal_to_ds_roi_region_size
	ret=$?
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_out_size_is_smaller_than_32x32"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_out_width 31
	json_setval ${p_vpm_file} ds_roi_out_height 31
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_out_size_is_smaller_than_32x32
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_out_width_is_smaller_than_supported_reduction_ratio"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_out_width 959
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_out_width_is_smaller_than_supported_reduction_ratio
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_pym4_ds_roi_out_height_is_smaller_than_supported_reduction_ratio"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} hw_id 4
	json_setval ${p_vpm_file} ds_roi_out_height 539
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_pym4_ds_roi_out_height_is_smaller_than_supported_reduction_ratio
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_input_width_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} input_width -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_input_width_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_input_width_is_80"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} input_width 80
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_input_width_is_80
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_input_width_is_4096"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} input_width 4096
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_input_width_is_4096
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_input_width_is_odd"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} input_width 1281
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_input_width_is_odd
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_input_height_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} input_height -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_input_height_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_input_height_is_80"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} input_height 80
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_input_height_is_80
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_input_width_is_2160_input_height_is_3840"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} input_width 2160
	json_setval ${p_vpm_file} input_height 3840
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_input_width_is_2160_input_height_is_3840
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_input_width_is_3840_input_height_is_3840"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} input_width 3840
	json_setval ${p_vpm_file} input_height 3840
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_input_width_is_3840_input_height_is_3840
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_input_height_is_odd"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} input_height 721
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_input_height_is_odd
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_output_width_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} output_width -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_output_width_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_output_width_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} output_width 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_output_width_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_output_width_is_4096"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} output_width 4096
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_output_width_is_4096
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_output_width_is_odd"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} output_width 1281
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_output_width_is_odd
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_output_height_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} output_height -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_output_height_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_output_height_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} output_height 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_output_height_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_output_width_is_2160_output_height_is_3840"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} output_width 2160
	json_setval ${p_vpm_file} output_height 3840
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_output_width_is_2160_output_height_is_3840
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_output_width_is_3840_output_height_is_3840"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} output_width 3840
	json_setval ${p_vpm_file} output_height 3840
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_output_width_is_3840_output_height_is_3840
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_output_height_is_odd"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} output_height 721
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_output_height_is_odd
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_buf_num_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_buf_num_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_buf_num_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_buf_num_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_buf_num_is_33"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} buf_num 33
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_buf_num_is_33
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_fb_buf_num_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} fb_buf_num -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_fb_buf_num_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_fb_buf_num_is_0"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} fb_buf_num 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_fb_buf_num_is_0
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_gdc_fb_buf_num_is_33"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} fb_buf_num 33
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_gdc_fb_buf_num_is_33
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_wrong_isp_vin"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/cim_isp/1v_cpe0_tp_cim_ddr_isp_mode0_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source isp_node0
	json_setstr ${p_vpm_file} destination vin_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_wrong_isp_vin
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_wrong_pym_vin"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_pym0_480p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source pym_node0
	json_setstr ${p_vpm_file} destination vin_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_wrong_pym_vin
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_wrong_pym_isp"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source pym_node0
	json_setstr ${p_vpm_file} destination isp_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_wrong_pym_isp
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_wrong_ynr_vin"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_tp_cim1_ynr1_o0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source ynr_node0
	json_setstr ${p_vpm_file} destination vin_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_wrong_ynr_vin
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_wrong_ynr_isp"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/1v_cpe1_ddr_isp1_ynr1_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source ynr_node0
	json_setstr ${p_vpm_file} destination isp_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_wrong_ynr_isp
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_wrong_ynr_gdc"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/wrong_bind_ynr_gdc.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_wrong_ynr_gdc
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_bind_wrong_gdc_isp"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/wrong_bind_gdc_isp.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_wrong_gdc_isp
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_bind_wrong_gdc_vin"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/wrong_bind_gdc_vin.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_wrong_gdc_vin
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_bind_wrong_gdc_ynr"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/gdc_bind_ynr.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_wrong_gdc_ynr
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_bind_vin_isp_without_vin_node"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/wrong_bind_gdc_isp_without_vin_node.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_vin_isp_without_vin_node
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_bind_vin_isp_without_isp_node"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/wrong_bind_gdc_isp_without_isp_node.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_vin_isp_without_isp_node
	ret=$?
	exit $ret

elif test "$first_arg" == "api_vpm_bind_isp_ynr_without_ynr_node"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/wrong_bind_isp_ynr_without_ynr_node.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_isp_ynr_without_ynr_node
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_bind_isp_pym_without_pym_node"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/wrong_bind_isp_pym_without_pym_node.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_isp_pym_without_pym_node
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_bind_nonexist_source_node"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source abc^\&\@\%\$123
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_nonexist_source_node
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_nonexist_destination_node"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} destination abc^\&\@\%\$123
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_nonexist_destination_node
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_nonexist_source_isp_node2"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source isp_node2
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_nonexist_source_isp_node2
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_nonexist_source_pym_node2"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source pym_node2
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_nonexist_source_pym_node2
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_nonexist_destination_isp_node2"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} destination isp_node2
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_nonexist_destination_isp_node2
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_nonexist_destination_pym_node2"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} destination pym_node2
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_nonexist_destination_pym_node2
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_isp_pym_and_src_out_channel_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_isp_pym_and_src_out_channel_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_isp_pym_and_src_out_channel_is_100"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 100
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_isp_pym_and_src_out_channel_is_100
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_isp_pym_and_dst_input_channel_is_negative"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} dst_input_channel -1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_isp_pym_and_dst_input_channel_is_negative
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_bind_isp_pym_and_dst_input_channel_is_100"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} dst_input_channel 100
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_bind_isp_pym_and_dst_input_channel_is_100
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_isp_ddr_pym_and_mode_is_passthru"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	json_setval ${p_vpm_file} dst_input_channel 0
	json_setval ${p_vpm_file} pym_mode 2
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_isp_ddr_pym_and_mode_is_passthru
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_cim_online_bind_pym_and_isp"; then
	echo "Run $first_arg"
	echo "vin_online_bind_isp"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_isp.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_cim_online_bind_pym_and_isp
	
	echo "vin_online_bind_pym"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_pym.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} rx_index 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_cim_online_bind_pym_and_isp
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vpm_cim_online_bind_wrongly"; then
	echo "Run $first_arg"
	echo "vin_online_bind_ynr"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_ynr.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	json_setval ${p_vpm_file} ddr_enable 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_cim_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "vin_online_bind_gdc"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_gdc.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	json_setval ${p_vpm_file} ddr_enable 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_cim_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "vin_online_bind_sth"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_sth.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	json_setval ${p_vpm_file} ddr_enable 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_cim_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "vin_online_bind_idu"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	json_setval ${p_vpm_file} ddr_enable 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_cim_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "vin_online_bind_codec"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_codec.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	json_setval ${p_vpm_file} ddr_enable 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_cim_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "vin_online_bind_vin"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_online_bind_vin_wrong.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_cim_online_bind_wrongly
	
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_cim_offline_bind_pym_and_isp"; then
	echo "Run $first_arg"
	echo "vin_offline_bind_isp"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_isp.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	json_setval ${p_vpm_file} vc_index 3
	json_setval ${p_vpm_file} rx_index 1
	json_setval ${p_vpm_file} cim_isp_flyby 0
	json_setval ${p_vpm_file} slot_id 4
	json_setval ${p_vpm_file} ddr_enable 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_cim_offline_bind_pym_and_isp
	file_umount ${p_vpm_file}

	echo "vin_offline_bind_pym"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_pym.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	json_setval ${p_vpm_file} vc_index 3
	json_setval ${p_vpm_file} rx_index 1
	json_setval ${p_vpm_file} cim_pym_flyby 0
	json_setval ${p_vpm_file} ddr_enable 1
	json_setval ${p_vpm_file} pym_mode 3
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_cim_offline_bind_pym_and_isp
	file_umount ${p_vpm_file}
	
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_cim_offline_bind_cim"; then
	echo "Run $first_arg"
	echo "vin_offline_bind_vin"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_offline_bind_vin_wrong.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_cim_offline_bind_cim
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_isp_online_bind_ynr_and_pym"; then
	echo "Run $first_arg"
	echo "isp_online_bind_ynr"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/isp_bind_ynr.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_isp_online_bind_ynr_and_pym
	
	echo "isp_online_bind_pym"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/isp_bind_pym.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_isp_online_bind_ynr_and_pym

	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_isp_online_bind_wrongly"; then
	echo "Run $first_arg"
	echo "isp_online_bind_cim"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_isp.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source isp_node0
	json_setstr ${p_vpm_file} destination vin_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_isp_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "isp_online_bind_gdc"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/isp_bind_gdc.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_isp_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "isp_online_bind_sth"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/isp_bind_sth.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_isp_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "isp_online_bind_idu"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/isp_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_isp_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "isp_online_bind_codec"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/isp_bind_codec.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_isp_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "isp_online_bind_isp"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/isp_bind_isp_wrong.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_isp_online_bind_wrongly
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_isp_offline_bind_pym_and_gdc"; then
	echo "Run $first_arg"
	echo "isp_offline_bind_pym"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/isp_offline_bind_pym.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_isp_offline_bind_pym_and_gdc
	
	echo "isp_offline_bind_gdc"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/isp_offline_bind_gdc.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_isp_offline_bind_pym_and_gdc
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_isp_offline_bind_isp_and_cim"; then
	echo "Run $first_arg"
	echo "isp_offline_bind_isp"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/isp_bind_isp_wrong.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_isp_offline_bind_isp_and_cim
	
	echo "isp_offline_bind_cim"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_isp.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source isp_node0
	json_setval ${p_vpm_file} src_out_channel 0
	json_setstr ${p_vpm_file} destination vin_node0
	json_setval ${p_vpm_file} vc_index 3
	json_setval ${p_vpm_file} rx_index 1
	json_setval ${p_vpm_file} cim_isp_flyby 0
	json_setval ${p_vpm_file} slot_id 4
	json_setval ${p_vpm_file} ddr_enable 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_isp_offline_bind_isp_and_cim
	file_umount ${p_vpm_file}
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_ynr_online_bind_pym"; then
	echo "Run $first_arg"
	echo "ynr_online_bind_pym"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_pym.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_online_bind_pym
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_ynr_online_bind_wrongly"; then
	echo "Run $first_arg"
	echo "ynr_online_bind_vin"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_vin.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_online_bind_wrongly
	
	echo "ynr_online_bind_gdc"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_gdc.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_online_bind_wrongly

	echo "ynr_online_bind_sth"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_sth.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_online_bind_wrongly

	echo "ynr_online_bind_idu"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_online_bind_wrongly

	echo "ynr_online_bind_codec"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_codec.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_online_bind_wrongly

	echo "ynr_online_bind_isp"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_isp.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_online_bind_wrongly

	echo "ynr_online_bind_ynr"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_ynr.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_online_bind_wrongly

	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_ynr_offline_bind_wrongly"; then
	echo "Run $first_arg"
	echo "ynr_offline_bind_vin"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_vin.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_offline_bind_wrongly
	file_umount ${p_vpm_file}

	echo "ynr_offline_bind_gdc"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_gdc.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_offline_bind_wrongly
	file_umount ${p_vpm_file}

	echo "ynr_offline_bind_sth"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_sth.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_offline_bind_wrongly
	file_umount ${p_vpm_file}

	echo "ynr_offline_bind_idu"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_offline_bind_wrongly
	file_umount ${p_vpm_file}

	echo "ynr_offline_bind_codec"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_codec.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_offline_bind_wrongly
	file_umount ${p_vpm_file}

	echo "ynr_offline_bind_isp"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_isp.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_offline_bind_wrongly
	file_umount ${p_vpm_file}

	echo "ynr_offline_bind_ynr"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_ynr.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_ynr_offline_bind_wrongly
	file_umount ${p_vpm_file}
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_pym_online_bind_wrongly"; then
	echo "Run $first_arg"
	echo "pym_online_bind_cim"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/pym_bind_vin.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_pym_online_bind_wrongly

	echo "pym_online_bind_gdc"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_ddr_pym0_gdc0_bind_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_pym_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "pym_online_bind_sth"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/pym_bind_sth.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_pym_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "pym_online_bind_idu"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/pym_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_pym_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "pym_online_bind_codec"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/pym_bind_codec.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_pym_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "pym_online_bind_isp"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/pym_bind_isp.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_pym_online_bind_wrongly

	echo "pym_online_bind_ynr"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/pym_bind_ynr.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_pym_online_bind_wrongly

	echo "pym_online_bind_pym"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/pym_bind_pym.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_pym_online_bind_wrongly

	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_pym_offline_bind_gdc_idu"; then
	echo "Run $first_arg"
	echo "pym_offline_bind_gdc"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/1V_ddr_pym0_gdc0_bind_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_pym_offline_bind_gdc_idu

	echo "pym_offline_bind_idu"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/pym_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_pym_offline_bind_gdc_idu

	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_pym_offline_bind_wrongly"; then
	echo "Run $first_arg"
	echo "pym_offline_bind_cim"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/pym_bind_vin.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_pym_offline_bind_wrongly
	file_umount ${p_vpm_file}

	echo "pym_offline_bind_isp"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/pym_bind_isp.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_pym_offline_bind_wrongly
	file_umount ${p_vpm_file}
	
	echo "pym_offline_bind_ynr"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/pym_bind_ynr.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_pym_offline_bind_wrongly
	file_umount ${p_vpm_file}
	
	echo "pym_offline_bind_pym"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/pym_bind_pym.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_pym_offline_bind_wrongly
	file_umount ${p_vpm_file}

	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_gdc_online_bind_wrongly"; then
	echo "Run $first_arg"
	echo "gdc_online_bind_cim"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_gdc.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source gdc_node0
	json_setval ${p_vpm_file} src_out_channel 1
	json_setstr ${p_vpm_file} destination vin_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_gdc_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "gdc_online_bind_pym"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc_pym0_bind_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_gdc_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "gdc_online_bind_sth"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/gdc_bind_sth.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_gdc_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "gdc_online_bind_idu"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/gdc_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_gdc_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "gdc_online_bind_codec"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/gdc_bind_codec.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_gdc_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "gdc_online_bind_isp"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/isp_bind_gdc.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source gdc_node0
	json_setstr ${p_vpm_file} destination isp_node0
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_gdc_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "gdc_online_bind_ynr"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/gdc_bind_ynr.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_gdc_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "gdc_online_bind_gdc"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/gdc_bind_gdc.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_gdc_online_bind_wrongly
	file_umount ${p_vpm_file}

	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_gdc_offline_bind_pym_idu"; then
	echo "Run $first_arg"
	echo "gdc_online_bind_pym"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc_pym0_bind_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_gdc_offline_bind_pym_idu

	echo "gdc_online_bind_idu"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/gdc_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_gdc_offline_bind_pym_idu

	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_gdc_offline_bind_wrongly"; then
	echo "Run $first_arg"
	echo "gdc_offline_bind_cim"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_gdc.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source gdc_node0
	json_setstr ${p_vpm_file} destination vin_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_gdc_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "gdc_online_bind_isp"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/isp_bind_gdc.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source gdc_node0
	json_setstr ${p_vpm_file} destination isp_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_gdc_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "gdc_online_bind_ynr"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/gdc_bind_ynr.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_gdc_online_bind_wrongly

	echo "gdc_online_bind_gdc"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/gdc_bind_gdc.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_gdc_online_bind_wrongly

	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_idu_online_bind_wrongly"; then
	echo "Run $first_arg"
	echo "idu_online_bind_cim"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source idu_node0
	json_setval ${p_vpm_file} src_out_channel 1
	json_setstr ${p_vpm_file} destination vin_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "idu_online_bind_pym"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/pym_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source idu_node0
	json_setval ${p_vpm_file} src_out_channel 1
	json_setstr ${p_vpm_file} destination pym_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "idu_online_bind_gdc"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/gdc_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source idu_node0
	json_setval ${p_vpm_file} src_out_channel 1
	json_setstr ${p_vpm_file} destination gdc_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "idu_online_bind_sth"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/idu_bind_sth.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "idu_online_bind_codec"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/idu_bind_codec.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "idu_online_bind_isp"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/isp_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source idu_node0
	json_setval ${p_vpm_file} src_out_channel 1
	json_setstr ${p_vpm_file} destination isp_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "idu_online_bind_ynr"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source idu_node0
	json_setval ${p_vpm_file} src_out_channel 1
	json_setstr ${p_vpm_file} destination ynr_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_online_bind_wrongly
	file_umount ${p_vpm_file}

	echo "idu_online_bind_idu"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/idu_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} src_out_channel 1
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_online_bind_wrongly
	file_umount ${p_vpm_file}

	ret=$?
	exit $ret


elif test "$first_arg" == "api_vpm_idu_offline_bind_wrongly"; then
	echo "Run $first_arg"
	echo "idu_offline_bind_cim"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/vin_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source idu_node0
	json_setstr ${p_vpm_file} destination vin_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_offline_bind_wrongly
	file_umount ${p_vpm_file}

	echo "idu_offline_bind_pym"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/pym_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source idu_node0
	json_setstr ${p_vpm_file} destination pym_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_offline_bind_wrongly
	file_umount ${p_vpm_file}

	echo "idu_offline_bind_gdc"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/gdc_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source idu_node0
	json_setstr ${p_vpm_file} destination gdc_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_offline_bind_wrongly
	file_umount ${p_vpm_file}

	echo "idu_offline_bind_sth"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/idu_bind_sth.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_offline_bind_wrongly

	echo "idu_offline_bind_codec"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/idu_bind_codec.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_offline_bind_wrongly
	file_umount ${p_vpm_file}

	echo "idu_offline_bind_isp"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/isp_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source idu_node0
	json_setstr ${p_vpm_file} destination isp_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_offline_bind_wrongly
	file_umount ${p_vpm_file}

	echo "idu_offline_bind_ynr"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/ynr_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_vpm_file} source idu_node0
	json_setstr ${p_vpm_file} destination ynr_node0
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_offline_bind_wrongly
	file_umount ${p_vpm_file}

	echo "idu_offline_bind_idu"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/idu_bind_idu.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vpm_idu_offline_bind_wrongly

	ret=$?
	exit $ret


elif test "$first_arg" == "hb_cam_init_deserial_name_of_max96719"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	p_cam_file="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json";
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_cam_file} deserial_name max96719
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_deserial_name_of_max96719
	file_umount ${p_cam_file}

	ret=$?
	exit $ret


elif test "$first_arg" == "hb_cam_init_deserial_addr_of_0x81"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	p_cam_file="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json";
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_cam_file} deserial_addr 0x81
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_deserial_addr_of_0x81
	file_umount ${p_cam_file}

	ret=$?
	exit $ret


elif test "$first_arg" == "hb_cam_init_port_0_serial_addr_of_0x81"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	p_cam_file="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json";
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_cam_file} serial_addr 0x81
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_port_0_serial_addr_of_0x81
	file_umount ${p_cam_file}

	ret=$?
	exit $ret


elif test "$first_arg" == "hb_cam_init_port_0_eeprom_addr_of_0x81"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	p_cam_file="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json";
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_cam_file} eeprom_addr 0x81
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_port_0_eeprom_addr_of_0x81
	file_umount ${p_cam_file}

	ret=$?
	exit $ret


elif test "$first_arg" == "hb_cam_init_port_0_isp_addr_of_0x81"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_port_0_isp_addr_of_0x81

	ret=$?
	exit $ret


elif test "$first_arg" == "hb_cam_init_port_0_sensor_addr_of_0x81"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	p_cam_file="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json";
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_cam_file} sensor_addr 0x81
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_port_0_sensor_addr_of_0x81
	file_umount ${p_cam_file}

	ret=$?
	exit $ret


elif test "$first_arg" == "hb_cam_init_port_0_sensor_name_of_ar0800std"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	p_cam_file="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json";
	func_parse_params "-l=1" "-d=0" "$@"
	json_setstr ${p_cam_file} sensor_name ar0800std
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_port_0_sensor_name_of_ar0800std
	file_umount ${p_cam_file}

	ret=$?
	exit $ret


elif test "$first_arg" == "hb_cam_init_port_0_sensor_mode_of_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	p_cam_file="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json";
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_cam_file} sensor_mode 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_port_0_sensor_mode_of_1000
	file_umount ${p_cam_file}

	ret=$?
	exit $ret


elif test "$first_arg" == "hb_cam_init_port_0_width_of_8193"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	p_cam_file="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json";
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_cam_file} width 8193
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_port_0_width_of_8193
	file_umount ${p_cam_file}

	ret=$?
	exit $ret


elif test "$first_arg" == "hb_cam_init_port_0_height_of_4097"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	p_cam_file="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json";
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_cam_file} height 4097
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_port_0_height_of_4097
	file_umount ${p_cam_file}

	ret=$?
	exit $ret


elif test "$first_arg" == "hb_cam_init_port_0_extra_mode_of_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	p_cam_file="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json";
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_cam_file} extra_mode 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_port_0_extra_mode_of_1000
	file_umount ${p_cam_file}

	ret=$?
	exit $ret


elif test "$first_arg" == "hb_cam_init_port_0_config_index_of_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	p_cam_file="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json";
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_cam_file} config_index 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_port_0_config_index_of_1000
	file_umount ${p_cam_file}

	ret=$?
	exit $ret


elif test "$first_arg" == "hb_cam_init_port_0_deserial_index_of_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	p_cam_file="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json";
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_cam_file} deserial_index 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_port_0_deserial_index_of_1000
	file_umount ${p_cam_file}
	ret=$?
	exit $ret


elif test "$first_arg" == "hb_cam_init_port_0_deserial_port_of_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	p_cam_file="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json";
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_cam_file} deserial_port 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_port_0_deserial_port_of_1000
	ret=$?
	file_umount ${p_cam_file}
	exit $ret


elif test "$first_arg" == "hb_cam_init_port_0_calib_lname_of_hb_j6dev"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/BU_FPGA_Scenario_1V_cpe0_sen_cim0_isp0_pym0_mode2/vpm_config.json"
	p_cam_file="/app/testcase/S10_Camera/testsuite/cfg/case_matrix/1V_OVX8B_RX0/hb_j6dev.json";
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_cam_init.hb_cam_init_port_0_calib_lname_of_hb_j6dev
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vin_cim_input_mipi_enable_is_2"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} enable 2
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_input_mipi_enable_is_2
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_input_mipi_width_is_8193"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} width 8193
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_input_mipi_width_is_8193
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_input_mipi_height_is_5697"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} height 5697
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_input_mipi_height_is_5697
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_input_mipi_format_is_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} format 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_input_mipi_height_is_4097
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_input_mipi_vc_index_is_4"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} vc_index 4
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_input_mipi_vc_index_is_4
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_input_mipi_rx_index_is_10"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} rx_index 10
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_input_mipi_rx_index_is_10
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_input_mipi_function_enable_frame_id_is_2"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} enable_frame_id 2
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_input_mipi_function_enable_frame_id_is_2
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_input_mipi_function_enable_pattern_is_3"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} enable_pattern 3
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_input_mipi_function_enable_pattern_is_3
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_input_mipi_function_skip_frame_is_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} skip_frame 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_input_mipi_function_skip_frame_is_1000
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_input_mipi_ddr_in_wstride_is_8193"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} enable 0
	json_setval ${p_vpm_file} vc_index 3
	json_setval ${p_vpm_file} rdma_en 1
	json_setval ${p_vpm_file} wstride 8193
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_input_mipi_ddr_in_wstride_is_8193
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_input_mipi_ddr_in_pack_mode_is_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config_with_ddr_in_pack_mode.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} pack_mode 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_input_mipi_ddr_in_pack_mode_is_1000
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_cim_isp_cim_isp_flyby_is_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} cim_isp_flyby 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_cim_isp_cim_isp_flyby_is_1000
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_cim_isp_wstride_is_8193"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} wstride 8193
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_cim_isp_wstride_is_8193
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_cim_isp_pack_mode_is_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} pack_mode 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_cim_isp_pack_mode_is_1000
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_cim_isp_roi_roi_x_is_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} pack_mode 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_cim_isp_roi_roi_x_is_1000
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_cim_isp_roi_roi_en_is_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_cim_isp_roi_roi_en_is_1000.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_cim_isp_roi_roi_en_is_1000
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_cim_isp_roi_roi_x_is_8193"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_cim_isp_roi_roi_en_is_1.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} roi_x 8193
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_cim_isp_roi_roi_x_is_8193
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_cim_isp_roi_roi_y_is_4097"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_cim_isp_roi_roi_en_is_1.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} roi_y 4097
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_cim_isp_roi_roi_y_is_4097
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_cim_isp_roi_roi_width_is_8193"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_cim_isp_roi_roi_en_is_1.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} roi_width 8193
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_cim_isp_roi_roi_width_is_8193
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_cim_isp_roi_roi_height_is_4097"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_cim_isp_roi_roi_en_is_1.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} roi_height 4097
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_cim_isp_roi_roi_height_is_4097
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_cim_isp_rawds_rawds_en_is_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config_with_rawds_mode.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} rawds_en 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_cim_isp_rawds_rawds_en_is_1000
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_cim_isp_rawds_rawds_mode_is_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config_with_rawds_mode.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} rawds_mode 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_cim_isp_rawds_rawds_mode_is_1000
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_cim_isp_cim_pym_flyby_is_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/vpm_config_with_rawds_mode.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} cim_pym_flyby 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_cim_isp_cim_pym_flyby_is_1000
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_roi_roi_en_is_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_roi_roi_en_is_1000.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_roi_roi_en_is_1000
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_roi_roi_x_is_8193"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_roi_roi_en_is_1.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} roi_x 8193
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_roi_roi_x_is_8193
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_roi_roi_y_is_4097"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_roi_roi_en_is_1.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} roi_y 4097
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_roi_roi_y_is_4097
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_roi_roi_width_is_8193"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_roi_roi_en_is_1.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} roi_width 8193
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_roi_roi_width_is_8193
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_roi_roi_height_is_4097"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_roi_roi_en_is_1.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} roi_height 4097
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_roi_roi_height_is_4097
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_emb_roi_roi_en_is_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_emb_roi_roi_en_is_1000.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_emb_roi_roi_en_is_1000
	ret=$?
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_emb_roi_roi_x_is_8193"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_emb_roi_roi_en_is_1.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} roi_x 8193
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_emb_roi_roi_x_is_8193
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_emb_roi_roi_y_is_4097"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_emb_roi_roi_en_is_1.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} roi_y 4097
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_emb_roi_roi_y_is_4097
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_emb_roi_roi_width_is_8193"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_emb_roi_roi_en_is_1.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} roi_width 8193
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_emb_roi_roi_width_is_8193
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_emb_roi_roi_height_is_4097"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_emb_roi_roi_en_is_1.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} roi_height 4097
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_emb_roi_roi_height_is_4097
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_emb_emb_en_is_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_emb_roi_roi_en_is_1000.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} emb_en 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_emb_emb_en_is_1000
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_emb_embeded_dependence_is_1000"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_emb_roi_roi_en_is_1000.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} embeded_dependence 1000
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_emb_embeded_dependence_is_1000
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_emb_embeded_width_is_8193"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_emb_roi_roi_en_is_1000.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} embeded_width 8193
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_emb_embeded_width_is_8193
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_vin_cim_output_emb_embeded_height_is_4097"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/vio_api/1v_cpe0_sen_cim0_ddr_4k/cim_output_emb_roi_roi_en_is_1000.json"
	func_parse_params "-l=1" "-d=0" "$@"
	json_setval ${p_vpm_file} embeded_height 4097
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_vio_misc.api_vin_cim_output_emb_embeded_height_is_4097
	ret=$?
	file_umount ${p_vpm_file}
	exit $ret


elif test "$first_arg" == "api_param_test_hb_pym"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/cfg/ddr_isp0_pym0_mode0_1080p/vpm_config.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_pym*
	ret=$?
	exit $ret


elif test "$first_arg" == "api_param_test_hb_gdc"; then
	echo "Run $first_arg"
	p_vpm_file="/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json"
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_api_gtest -v ${p_vpm_file} -l ${p_loop} -d ${p_dump} --gtest_filter=param_test_hb_gdc_*
	ret=$?
	exit $ret


else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"
fi
