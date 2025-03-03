#!/bin/bash

if [ -z "${LOGLEVEL}" ]; then
export LOGLEVEL=3
fi

grep "hobot.socver=5.2.0" /proc/cmdline >/dev/null 2>&1

export LD_LIBRARY_PATH=/app/testcase/S09_VPS/testsuite/lib:$LD_LIBRARY_PATH
export LD_LIBRARY_PATH=/usr/lib/aarch64-linux-gnu:$LD_LIBRARY_PATH
export LD_LIBRARY_PATH=/usr/hobot/lib:$LD_LIBRARY_PATH
export LD_LIBRARY_PATH=/usr/hobot/lib/sensor:$LD_LIBRARY_PATH

LOGDIR=/log/
# Define default values for N optional parameters
p_gdc_process=0
p_loop=10	#拿数据帧次数
p_run_time=5	#限制运行时间
p_dump=0	#dump输出图像
p_md5_check=0	#输出结果比对MD5
p_kill_start=0	#单进程、多进程kill start
p_kill_cnt=10	#单进程、多进程kill start 次数
p_cam_start_stop=0
p_vio_start_stop=0
p_condition_time=0 #-T
p_pipe_mask=0 #-M
p_pym_hbplayer_show=0 #-e
p_hbplayer_show=0 #-S
p_isp_hbplayer_show=0 #-E
p_vio_start_stop=0 #-X

p_isp_sched_mode=	#isp调度模式
p_major_pid=$$	#isp多进程主进程标识
p_isp_axi_mode=
p_isp_freeze=0 #isp freeze firmware标识
p_isp_api=0  #isp api,0为vapi 1为hbn api


p_black_list="fail\|error"	#logcheck 使用，黑名单
p_white_list=""	#logcheck 使用

COMMON_DIR=/system/bin/
SCRIPTS_DIR=/app/testcase/S09_VPS/testsuite/scripts/
VPS_TEST_SHELLS=("${SCRIPTS_DIR}/j6x_sth_test_case.sh"\
				"${SCRIPTS_DIR}/j6x_gdc_test_case.sh"\
				"${SCRIPTS_DIR}/j6x_service_test_case.sh"\
				"${SCRIPTS_DIR}/j6x_ynr_test_case.sh"\
				"${SCRIPTS_DIR}/j6x_pym_test_case.sh"\
				"${SCRIPTS_DIR}/j6x_scenario_test_case.sh"\
				"${SCRIPTS_DIR}/BU_j6x_scenario_test_case.sh"\
				"${SCRIPTS_DIR}/j6x_isp_test_case.sh"\
				"${SCRIPTS_DIR}/j6x_vin_test_case.sh"\
				"${SCRIPTS_DIR}/galaxy_j6x_scenario_test_case.sh")
#OUTPUT_DIR_PREFIX=/userdata/camsys/

ispcfg_idx="0 0 0 0 1 2 0 2 1 7 5 0 1 2 10 0 0 3 0"
static_param="256 512 960 0 128 2 32 32 512 2 16 8 16 512 8 0 0 512 0"
dynamic_param="0 0 0 1920 1920 0 0 0 0 0 0 0 0 0 0 16 512 0 16384"

# Parse command line arguments and update parameter values
function func_parse_params() {
	for i in "$@"
	do
		case $i in
			-E=*|--isp_hbplayer_show=*)
			p_isp_hbplayer_show="${i#*=}"
			shift
			;;
			-e=*|--pym_hbplayer_show=*)
			p_pym_hbplayer_show="${i#*=}"
			shift
			;;
			-T=*|--condition_time=*)
			p_condition_time="${i#*=}"
			shift
			;;
			-M=*|--pipe_mask=*)
			p_pipe_mask="${i#*=}"
			shift
			;;
			-S=*|--hbplayer_show=*)
			p_hbplayer_show="${i#*=}"
			shift
			;;
			-G=*|--gdc_process=*)
			p_gdc_process="${i#*=}"
			shift
			;;
			-l=*|--loop=*)
			p_loop="${i#*=}"
			shift
			;;
			-r=*|--run_time=*)
			p_run_time="${i#*=}"
			shift
			;;
			-d=*|--dump=*)
			p_dump="${i#*=}"
			shift
			;;
			-m=*|--md5_check=*)
			p_md5_check="${i#*=}"
			shift
			;;
			-kstart=*|--kill_start=*)
			p_kill_start="${i#*=}"
			shift
			;;
			-cam_rstart=*|--cam_start_stop=*)
			p_cam_start_stop="${i#*=}"
			shift
			;;
			-vio_rstart=*|--vio_start_stop=*)
			p_vio_start_stop="${i#*=}"
			shift
			;;
			-kcnt=*|--kill_cnt=*)
			p_kill_cnt="${i#*=}"
			shift
			;;
			-blist=*|--black_list=*)
			p_black_list="${i#*=}"
			shift
			;;
			-wlist=*|--white_list=*)
			p_white_list="${i#*=}"
			shift
			;;
			-sched=*|--isp_sched=*)
			p_isp_sched_mode="${i#*=}"
			shift
			;;
			-m_pid=*|--major_pid=*)
			p_major_pid="${i#*=}"
			shift
			;;
			-axi_mode=*|--isp_axi_mode=*)
			p_isp_axi_mode="${i#*=}"
			shift
			;;
			-Z=*|--isp_freeze=*)
			p_isp_freeze="${i#*=}"
			shift
			;;
			-api=*)
			p_isp_api="${i#*=}"
			shift
			;;
			-idu_cfg=*)
			p_idu_cfg="${i#*=}"
			shift
			;;
			-X=*)
			p_vio_start_stop="${i#*=}"
			shift
			;;
			*)
			echo "Illegal input parameter: $i"
			exit 1
			;;
		esac
	done
}

function func_get_params() {
	local args=()
    args+=("-G=${p_gdc_process}")
    args+=("-l=${p_loop}")
    args+=("-r=${p_run_time}")
	args+=("-d=${p_dump}")
	args+=("-m=${p_md5_check}")
	args+=("-kstart=${p_kill_start}")
	args+=("-cam_rstart=${p_cam_start_stop}")
	args+=("-vio_rstart=${p_vio_start_stop}")
	args+=("-kcnt=${p_kill_cnt}")
	args+=("-sched=${p_isp_sched_mode}")
	args+=("-m_pid=${p_major_pid}")
	args+=("-api=${p_isp_api}")
    echo "${args[@]}"
}
draw_progress_bar() {
    local progress=$1
    local total=$2
    local bar_length=50
    local percent=$((progress * 100 / total))
    local num_chars=$((percent * bar_length / 100))

    # Draw the progress bar
    printf "cost time["
    for ((i=0; i<num_chars; i++)); do
        printf "="
    done
    for ((i=num_chars; i<bar_length; i++)); do
        printf " "
    done
    printf "] %d%%\r" $percent
}

func_stl_inject() {
	loop=$1
	cnt=$2
	shift 2

	for j in $(seq 1 $loop); do
		dmesg -C
		stl_service_tool "$@"
		sleep 1
		dmesg | grep -E "Rcv_Occur_msg|Rcv_Fixed_msg"
		fail_cnt=$(dmesg | grep -c "Rcv_Occur_msg")
		fixed_cnt=$(dmesg | grep -c "Rcv_Fixed_msg")

		if [[ $fail_cnt -ne $fixed_cnt ]];then
			echo "Occur_cnt $fail_cnt neq fixed_cnt $fixed_cnt INJECT FAIL"
			exit 1
		fi

		if [[ $fixed_cnt -ne $cnt ]];then
			echo "Occur_cnt $fail_cnt fixed_cnt $fixed_cnt neq $cnt INJECT FAIL"
			exit 1
		fi
	done
}


func_mcu_stl_inject() {
	loop=$1
	cnt=$2
	shift 2
	for j in $(seq 1 $loop); do
		echo "" > /log/mcu/message
		stl_service_tool "$@"
		sleep 1
		cat /log/mcu/message | grep -E "time_1|time_2"
		fail_cnt=$(cat /log/mcu/message  | grep -c "time_1")
		fixed_cnt=$(cat /log/mcu/message  | grep -c "time_2")
		if [[ $fail_cnt -ne $fixed_cnt ]];then
			echo "fail_cnt $fail_cnt neq fixed_cnt $fixed_cnt INJECT FAIL"
			exit 1
		fi

		if [[ $fixed_cnt -ne $cnt ]];then
			echo "fail_cnt $fail_cnt fixed_cnt $fixed_cnt neq $cnt INJECT FAIL"
			exit 1
		fi
	done
}

function func_camera_diag_inject_kill() {
	log_file="/tmp/camera_diag_test.log"
	diag_id_file="/tmp/diag_id.log"
	wait_pid_cnt=0
	while [ 1 ]
	do
		pid=`ps -aux | grep hbn_camera_test | grep -v grep | grep -v "hbn_camera_test.sh" | awk '{print $2}'`
		if [[ ${pid} -eq "" ]];then
			let wait_pid_cnt=$wait_pid_cnt+1
		else
			break
		fi
		sleep 1
		if [[ $wait_pid_cnt -eq 50 ]];then
			break
		fi
	done

	pid=`ps -aux | grep hbn_camera_test | grep -v grep | grep -v "hbn_camera_test.sh" | awk '{print $2}'`
	if [[ ${pid} -eq "" ]];then
		echo "==== Camera case exec failed ===="
		exit 1
	fi

	logcat -c


	wait_diag_node_cnt=0
	while [ 1 ]
	do
		ls /tmp/cam_diag_test$pid
		if [ "$?" -eq "0" ];then
			echo -e "==== diag_nod=/tmp/cam_diag_test$pid ===="
			break
		else
			let wait_diag_node_cnt=$wait_diag_node_cnt+1
		fi
		sleep 1
		if [[ $wait_diag_node_cnt -eq 50 ]];then
			break
		fi
	done

	logcat -v time > ${log_file} &
	echo "diag_show=-1" > /tmp/cam_diag_test${pid}
	sleep 10
	sync
	strings ${log_file} |grep -E "diag_id=0x40"| grep "0E0"|awk -F "diag_id=" '{print $2}'|awk -F ", status" '{print $1}' > ${diag_id_file}
	strings ${log_file} |grep -E "diag_id=0x40"| grep "031"|awk -F "diag_id=" '{print $2}'|awk -F ", status" '{print $1}' >> ${diag_id_file}
	strings ${log_file} |grep -E "diag_id=0x40"| grep "032"|awk -F "diag_id=" '{print $2}'|awk -F ", status" '{print $1}' >> ${diag_id_file}
	strings ${log_file} |grep -E "diag_id=0x40"| grep "033"|awk -F "diag_id=" '{print $2}'|awk -F ", status" '{print $1}' >> ${diag_id_file}
	strings ${log_file} |grep -E "diag_id=0x40"| grep "055"|awk -F "diag_id=" '{print $2}'|awk -F ", status" '{print $1}' >> ${diag_id_file}
	strings ${log_file} |grep -E "diag_id=0x40"| grep "078"|awk -F "diag_id=" '{print $2}'|awk -F ", status" '{print $1}' >> ${diag_id_file}
        sleep 1
	line_cnt=$(grep -c "" ${diag_id_file})
	for ((m=1;m<=${line_cnt};m++))
	do
		# 依次获取Diag_id
		diag_id=$(sed -n "${m}p" "${diag_id_file}")
		subtype=${diag_id:6:1}
		if [ ${subtype} == "3" -o ${subtype} == "5" -o ${subtype} == "E" -o ${subtype} == "7" ];then
			# echo "diag_id=${diag_id} > /tmp/cam_diag_test${pid}"
			echo "diag_id=${diag_id}" > /tmp/cam_diag_test${pid}
		fi
	done
	sleep 0.1
	kill -2 $pid
	wait $pid
}


function vio_kill_all() {
	pids=$(ps |grep $1 | awk '{print $1}')
	echo "vio_kill_all $pids"
	kill -9 $pids
}

function func_clear_process() {
	if [[ -z $1 ]]; then
		echo "Please set timeout"
		exit 1
	fi
	vio_kill_all vpm_gtest   #杀掉所有的重新起进程测试
	for j in $(seq 1 $1); do
		pids=$(ps | grep vpm_gtest | grep -v grep | awk '{print $1}')
		if [ -z "${pids}" ]; then
			return;
		else
			echo "waiting kill ${pids}"
			sleep 1
		fi
	done
	echo "Kill process $1 timeout!!"
	exit 1
}

function func_kill_start() {
	local ret=0
	local vio_kill_cnt=0
	local proc_cnt=1
	local sleep_time=5
	local m_process_cnt=0
	local cases=()

	if [ $1 ];then
		vio_kill_cnt=$1
	fi
	if [ $2 ];then
		sleep_time=$2
	fi
	if [ $3 ];then
		m_process_cnt=$3
	fi
	shift 3 #pop前两个输入参数
	for i in $(seq 1 $m_process_cnt); do
		cases+=("$1")
		shift 1
	done

	# echo "cases: ${cases[@]}"
	# echo "parm: $@"
	for i in $(seq 0 $vio_kill_cnt); do
		func_clear_process 15
		for arg in "${cases[@]}"; do
			#先check  再后台跑case 返回值为先check的返回值
			${SCRIPTS_DIR}/j6x_vio_test_case.sh $arg "$@" -r=5 -l=5 -kstart=0
			if [ "$?" -ne "0" ]; then
				echo "===================================== kill start test FAIL !!!"
				vio_kill_all vpm_gtest
				exit 1
			fi
			${SCRIPTS_DIR}/j6x_vio_test_case.sh $arg "$@" -r=1000 -l=900000 -kstart=0 > $LOGDIR/VPS_GTEST.log &
		done
		local timeout=500	#超时时间
		while true	#通过检查是否有所有进程都起来了，来自动确定休眠时间
		do
			pids=$(ps | grep vpm_gtest | grep -v grep | awk '{print $1}')  # 获取所有test进程的PID
			draw_progress_bar $((500-timeout))  500
			proc_cnt=$(echo $pids | wc -w)  # 统计test进程的数量
			if [[ $proc_cnt -eq $m_process_cnt ]];then
				break
			fi
			sleep 0.01
			timeout=$((timeout-1))
			if [[ $timeout -eq 0 ]];then
				echo "Waiting for process timeout, please check!"
				exit 1
			fi
		done
		t_sleep_cnt=$(expr $(seq $sleep_time | shuf -n 1)) 	#随机休眠1-sleep_time ms
		t_sleep_sec=$(printf "%d.%03d" $((t_sleep_cnt/1000)) $((t_sleep_cnt%1000)))
		echo "sleep ${t_sleep_sec}"
		sleep ${t_sleep_sec}
		#随机杀进程
		pids=$(ps | grep vpm_gtest | grep -v grep | awk '{print $1}')  # 获取所有test进程的PID
		# echo  "pids ${pids}"
		proc_cnt=$(echo $pids | wc -w)  # 统计test进程的数量
		if [[ $proc_cnt -ne 0 ]]; then
			random_kill_N=$(seq $proc_cnt | shuf -n 1)  #随机产生1-proc_cnt的随机数
			for j in $(seq $random_kill_N); do
				random_pid=$(echo $pids | tr ' ' '\n' | shuf -n 1)
				kill $random_pid
				echo "killed $random_pid"
				# 从进程列表中删除已杀死的进程
				pids=$(echo $pids | tr ' ' '\n' | grep -v $random_pid | tr '\n' ' ')
			done
		else
			echo "===================no pid kill start test FAIL !!!"
			vio_kill_all vpm_gtest
			exit 1
		fi
		sleep 1
	done
	echo "===================================== kill start test PASS !!!"
	vio_kill_all vpm_gtest
	exit 0
}

function func_muti_process() {
	local m_process_cnt=$1
	local cases=()

	shift 1
	for i in $(seq 1 $m_process_cnt); do
		cases+=("$1")
		shift 1
	done

	# echo "cases: ${cases[@]}"
	# echo "parm: $@"
	rm $LOGDIR/VPS_GTEST-*.log
	local index=0
	for arg in "${cases[@]}"
	do
		echo "run $arg"
		index=$((index+1))
		${SCRIPTS_DIR}/j6x_vio_test_case.sh  ${arg} "$@" > $LOGDIR/VPS_GTEST-$index.log &
	done
	sleep 4
	while true	#通过检查是否有在运行的进程，来自动确定退出时间
	do
		pids=$(ps | grep vpm_gtest | grep -v grep | awk '{print $1}')  # 获取所有test进程的PID
		# echo  "pids ${pids}"
		proc_cnt=$(echo $pids | wc -w)  # 统计test进程的数量
		if [[ $proc_cnt -eq 0 ]];then
			break
		fi
		sleep 1
	done
	sleep 1
	err=$(grep -nr "FAILED" $LOGDIR/VPS_GTEST-*.log | wc -l)
	if [[ $err -ne 0 ]];then
		echo "FAILED"
		exit 1
	else
		echo "PASS"
	fi
}

# m_process_cnt must be an even number greater than 2.  e.g. P0-P1-P0-P1
function func_muti_process_loop() {
	local m_process_cnt=$1
	local cases=()
	local concurrent_process_cnt=$((m_process_cnt / 2))

	shift 1
	for i in $(seq 1 $m_process_cnt); do
		cases+=("$1")
		shift 1
	done

	# echo "cases: ${cases[@]}"
	# echo "parm: $@"
	rm $LOGDIR/VPS_GTEST-*.log
	local index=0
	pids_array=()
	for arg in "${cases[@]}"
	do
		echo "run $arg"
		index=$((index+1))
		${SCRIPTS_DIR}/j6x_vio_test_case.sh  ${arg} "$@" > $LOGDIR/VPS_GTEST-$index.log &
		pid=$!  # 获取最后一个后台进程的PID
		#echo "pid: ${pid}"
		pids_array+=("$pid")  # 将PID存入数组
		sleep 5
		if [[ $index -ge $concurrent_process_cnt ]];then
			while true
			do
				if [[ ${#pids_array[@]} -gt 0 ]]; then
					old_pid="${pids_array[index - $concurrent_process_cnt]}"
					#echo "pid: ${old_pid}"
				else
					echo "No processes have been started."
				fi
				if ! ps aux | grep -v grep | grep "$old_pid" > /dev/null; then
					break;
				fi
			done
		fi
	done
	sleep 4
	while true	#通过检查是否有在运行的进程，来自动确定退出时间
	do
		pids=$(ps | grep vpm_gtest | grep -v grep | awk '{print $1}')  # 获取所有test进程的PID
		# echo  "pids ${pids}"
		proc_cnt=$(echo $pids | wc -w)  # 统计test进程的数量
		if [[ $proc_cnt -eq 0 ]];then
			break
		fi
		sleep 1
	done
	sleep 1
	err=$(grep -nr "FAILED" $LOGDIR/VPS_GTEST-*.log | wc -l)
	if [[ $err -ne 0 ]];then
		echo "FAILED"
		exit 1
	else
		echo "PASS"
	fi
}

function judge_case_name() {
	local test_file=$1
	local case_list=$($test_file --list)
	local __case=$(echo -e "$case_list\n" | awk '{print $2}' |grep -Fx "$2")
	local __case_cnt=$(echo $__case | wc -w)
	shift 2 #pop出参数
	if [[ $__case_cnt -ne 0 ]];then
		$test_file ${__case} "$@"
		if [ "$?" -ne "0" ]; then
			echo "case: \"${__case} $@\"  FAIL !!!"
			exit 1
		fi
	fi
}
function advanced_features() {
	local file=$1
	local arg=$2
	shift 2
	if [ "$arg" == "--list" ]; then
		case_list=$(grep -n 'test "$first_arg"' $file | grep -v '#.*test "$first_arg"' | grep -v "print $4"| awk -F '"' '{print "["NR"]",$4}')
		if [ -n "$1" ]; then
			echo "support cases :"
			echo -e "$case_list\n" |grep $1
		else
			echo "all support cases :"
			echo -e "$case_list\n"
		fi
	elif [ "$arg" == "--run" ]; then
		case_list=$(grep -n 'test "$first_arg"' $file |grep -v "print $4"| awk -F '"' '{print "["NR"]",$4}')
		if [ -n "$1" ]; then
			local __case=$(echo -e "$case_list\n" |grep "\[$1\]" | awk '{print $2}')
			shift 1
			$file ${__case} "$@"
		else
			echo "Please input the index of the case which you want to run."
			echo "eg: --run 1"
		fi
	elif [ "$arg" == "--log_check" ]; then
		case_list=$(grep -n 'test "$first_arg"' $file |grep -v "print $4"| awk -F '"' '{print "["NR"]",$4}')
		if [ -n "$1" ]; then
			if echo "$1" | grep -qE '^[0-9]+$'; then
				local __case=$(echo -e "$case_list\n" |grep "\[$1\]" | awk '{print $2}')
			else
				local __case=$1
			fi
			shift 1
			#clear log
			dmesg -C
			logcat -c
			$file ${__case} "$@"
			#check log
			func_parse_params "$@"

			if [ -z "$p_white_list" ]; then
				local res=$(logcat -d | grep "${p_black_list}" | wc | awk '{print $1}')
				local tmp=$(dmesg | grep "${p_black_list}" | wc | awk '{print $1}')
			else
				local res=$(logcat -d | grep "${p_black_list}" | grep -v "${p_white_list}" | wc | awk '{print $1}')
				local tmp=$(dmesg | grep "${p_black_list}" | grep -v "${p_white_list}" | wc | awk '{print $1}')
			fi
			res=$((res + tmp))
			if [ $res -ne "0" ];then
				echo "LogCheck faild, There is an black_list=${p_black_list}, white_list=${p_white_list} in the $LOGDIR${__case}_dmesg.log & $LOGDIR${__case}_logcat.log"
				dmesg > "$LOGDIR/${__case}_dmesg.log"
				logcat -d >> "$LOGDIR/${__case}_logcat.log"
			fi
		else
			echo "Please input the index of the case which you want to run."
			echo "eg: --log_check case_index"
		fi
	elif [ "$arg" == "--help" ]; then
		print_usage
	else
		echo "invaild cmd input : $arg "
		print_usage
		exit 1
	fi
}

# $1 md5sum eg:89bc2d3b92642d1195b1cdd277aad94a
# $2 filter eg:_5_
function md5_check() {
	if [[ -z $1 ]]; then
		echo "Error: don't have md5sum"
		return 1
	fi
	golden_md5=$1
	for check_file in *.yuv *.raw; do
		echo $check_file | grep -q $2
		local ret_val=$?
		if [[ -n $2 && $ret_val -ne 0 ]]; then
			continue;
		fi
		current_md5=$(md5sum "$check_file" | awk '{print $1}')
		if [[ "$current_md5" != "$golden_md5" ]]; then
			echo "Error: $check_file md5check failed, golden_md5=$golden_md5, file_md5=$current_md5"
			return 1
		else
			echo "$check_file $golden_md5 md5check successfully"
			return 0
		fi
	done
	# rm *.yuv
	# ret=$(($ret | $?))
	echo "Error, no matched file $2"
	return 1
}

function print_usage() {
	echo "testsuite/scripts/j6x_vio_test_case.sh --list : list all case"
	echo "testsuite/scripts/j6x_vio_test_case.sh --list xxx: list all case which containing xxx"
	echo "testsuite/scripts/j6x_vio_test_case.sh test_case_name [-l=N] [-r=N]"
	echo "eg: testsuite/scripts/j6x_vio_test_case.sh ddr_sth_apa"
}

first_arg=$1 #获取第一个参数
shift 1 #pop出第一个参数
if [ "$first_arg" == "--list" ]; then
	case_list=$(grep -n 'test "$first_arg"' ${VPS_TEST_SHELLS[@]} |grep -v "print $4"| awk -F '"' '{print "["NR"]",$4}')
	if [ -n "$1" ]; then
		echo "support cases :"
		echo -e "$case_list\n" |grep $1
	else
		echo "all support cases :"
		echo -e "$case_list\n"
fi
elif [ "$first_arg" == "--run" ]; then
	case_list=$(grep -n 'test "$first_arg"' ${VPS_TEST_SHELLS[@]} |grep -v "print $4"| awk -F '"' '{print "["NR"]",$4}')
	if [ -n "$1" ]; then
		__case=$(echo -e "$case_list\n" |grep "\[$1\]" | awk '{print $2}')
		shift 1
		for file in "${VPS_TEST_SHELLS[@]}"
		do
			judge_case_name "$file" "$__case" "$@"
		done
	else
		echo "Please input the index of the case which you want to run."
		echo "eg: --run 1"
	fi
elif [ "$first_arg" == "--notrun" ]; then
	:
elif [ "$first_arg" == "--help" ]; then
	print_usage
else
	for file in "${VPS_TEST_SHELLS[@]}"
	do
		judge_case_name "$file" "$first_arg" "$@"
	done
fi
