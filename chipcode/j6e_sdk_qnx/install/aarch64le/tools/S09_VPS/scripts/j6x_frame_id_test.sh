#!/bin/bash
. ./01_test_operation_libs.sh 
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun
p_vpm_file=
p_mount_dir="/tmp/vpm_script"
p_pid=$$
p_mount_flag=0
api_list=("vapi" "hbn")
ret=0

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
shift 1	#pop出第一个参数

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
	cp -f ${dir}/* ${mount_dir}
	mount ${mount_dir} ${dir}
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
	if [[ $3  -ne -1 ]]; then
		if [ ! -f "$1" ]; then
			echo "=====================Error: json file $1 does not exist."
		return 1
		fi
		file_mount $1
		sed -i "s/\"$2\":\s*[0-9]*/\"$2\": $3/g" $1
		output=$(grep "\"$2\": $3" $1)
		if [ -n "$output" ]; then
			echo "$1 replaced successfully, \"$2\": $3"
		else
			echo "Json replace failed."
		fi
	fi
}

if test "$first_arg" == "1v_frame_id"; then
	echo "Run $first_arg"
	p_vpm_script="/app/testcase/S09_VPS/testsuite"
	func_parse_params "-l=30" "-d=0" "$@"
	#json_setval ${p_vpm_script} sched_mode $p_isp_sched_mode
	log_file=1v_frame_id.log
	#touch 1v_frame_id.log
	logcat -c
	sleep 3
	logcat -v time | grep normal_buf_info_print > ${log_file} &
	#${COMMON_DIR}vpm_gtest -v ${p_vpm_script} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmIspModuleTest.vpm_isp_file_raw_feedback
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 1V_cpe0_tp_cim0_raw_isp0_bind_4k
	sleep 3
	kill -9 `ps | grep logcat| grep -v grep |awk '{print $1}'`
	check_same_frameid_with_loop ${log_file} 0 0 1000 1 
	cat ${log_file} | grep "Total time"
	ret=$?
	#file_umount ${p_vpm_script}
	exit $ret

elif test "$first_arg" == "4v_frame_id"; then
	echo "Run $first_arg"
	p_vpm_script="/app/testcase/S09_VPS/testsuite"
	func_parse_params "-l=30" "-d=0" "$@"
	#file_mount ${p_vpm_script}
	log_file=4v_frame_id.log
	#touch 4v_frame_id.log
	#chmod 777 4v_frame_id.log
	logcat -c
	sleep 1
	logcat -v time | grep pym_buf_info_print > ${log_file} &
	#${COMMON_DIR}vpm_gtest -v ${p_vpm_script} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmIspModuleTest.vpm_isp_file_raw_feedback
	/app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh 4V_cpe0_sen_cim0_ddr_isp0_pym0_mode0_4k
	sleep 5
	kill -9 `ps | grep logcat| grep -v grep |awk '{print $1}'`
	check_same_frameid_with_loop ${log_file} 0 3 300 1 
	cat ${log_file} | grep "Total time"
	ret=$?
	#file_umount ${p_vpm_script}
	exit $ret
else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"
fi
