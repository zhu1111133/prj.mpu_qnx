#!/bin/sh

###################################################
# Usage:
# check vps test frameid, timestamp, tv is same
# Arguments:
# 	vps test logfile
# 	vps test pipes, 0~15
# 	check max frameid, eg 1001
# Returns:
# 	None
###################################################
function check_same_frameid(){
	check_log_file=$1
	pipe_nums=$2
	frames=$3
	echo "${check_log_file}"
	tmp_log_file="tmp.log"
	for i in $(seq 0 ${pipe_nums})
	do
		grep "frameid" ${check_log_file} | grep "pipe(${i})" > ${tmp_log_file}
		for j in $(seq 1 ${frames})
		do
			str="frameid=${j},"
			count=`grep ${str} ${tmp_log_file} | grep -v "HB_VIO_ISP_YUV_DATA" | wc -l`
			if [[ ${count} -gt 1 ]]; then
				echo " ERROR pipe(${i}) frame ${j} not unique... count:${count}"
				echo " ERROR pipe(${i}) frame ${j} not unique... count:${count}">>${check_log_file}
				grep ${str} ${tmp_log_file}
				grep ${str} ${tmp_log_file}>>${check_log_file}
			elif 	[[ ${count} -lt 1 ]]; then
			  echo " ERROR pipe(${i}) frame ${j} is loss"
				echo " ERROR pipe(${i}) frame ${j} is loss">>${check_log_file}
			fi
			line_num1=`cat ${tmp_log_file} | grep -n $str | grep -v "HB_VIO_ISP_YUV_DATA" | awk -F ":" '{print $1}' | head -n1`
      str1="frameid=`expr ${j} + 1`,"
      line_num2=`cat ${tmp_log_file} | grep -n $str1 | grep -v "HB_VIO_ISP_YUV_DATA" | awk -F ":" '{print $1}' | head -n1`
      if [[ -n "$line_num1" && -n "$line_num2" && $j -lt $frames ]]
      then
        if [ $line_num1 -gt $line_num2 ]
        then
          echo "ERROR pipe(${i}) frame ${j} and $str1 disorder"
        fi
      fi
		done
		echo "pipe(${i}) check frameid done..."
	done
	echo "check frameid done..."
	rm ${tmp_log_file}
}
###################################################
# Usage:
# check vps test 5 pipe preinterrupt frameid, timestamp, tv is same
# Arguments:
# 	vps test logfile
# 	vps test pipes, 0~15
# 	check max frameid, eg 1001
# Returns:
# 	None
###################################################
function preinterrupt_check_same_frameid_five(){
	check_log_file=$1
	pipe_nums=$2
	frames=$3
	# mod_param_val1=$4
	echo "${check_log_file}"
	tmp_log_file="tmp.log"
	for i in $(seq 0 ${pipe_nums})
		
	do
		grep "frameid" ${check_log_file} | grep "pipe(${i})" > ${tmp_log_file}
		for j in $(seq 1 ${frames})
		do
			str="frameid=${j},"
			count=`grep ${str} ${tmp_log_file} | grep -v "HB_VIO_ISP_YUV_DATA" | wc -l`
			if [[ ${count} -ne 2 ]]; then
				if [[ ${count} -eq 1 ]]; then
					echo " [ERROR] pipe(${i}) frame ${j} ... count:${count}"
					echo " [ERROR] pipe(${i}) frame ${j} ... count:${count}" >> ${check_log_file}
					grep ${str} ${tmp_log_file}
				elif [[ ${count} -eq 0 ]]; then
					echo " [WARING] pipe(${i}) frame ${j} ... count:${count}"
				fi
			fi
		done
	done
	echo "check frameid done..."
	rm ${tmp_log_file}
}
###################################################
# Usage:
# check vps test 5 pipe  frameid, timestamp, tv is same
# Arguments:
# 	vps test logfile
# 	vps test pipes, 0~15
# 	check max frameid, eg 1001
# Returns:
# 	None
###################################################
function check_HB_VIO_ISP_YUV_DATA_frameeid_five(){
	check_log_file=$1
	pipe_nums=$2
	frames=$3
	# mod_param_val1=$4
	echo "${check_log_file}"
	tmp_log_file="tmp.log"
	for i in $(seq 0 ${pipe_nums})
		
	do
		grep "frameid" ${check_log_file} | grep "pipe(${i})" > ${tmp_log_file}
		for j in $(seq 1 ${frames})
		do
			str="frameid=${j},"
			count=`grep ${str} ${tmp_log_file} | grep -v "HB_VIO_PYM_DATA_V2" | wc -l`
			if [[ ${count} -ne 2 ]]; then
				if [[ ${count} -eq 1 ]]; then
					echo " [ERROR] pipe(${i}) frame ${j} ... count:${count}"
					echo " [ERROR] pipe(${i}) frame ${j} ... count:${count}" >> ${check_log_file}
					grep ${str} ${tmp_log_file}
				elif [[ ${count} -eq 0 ]]; then
					echo " [WARING] pipe(${i}) frame ${j} ... count:${count}"
				fi
			fi
		done
	done
	echo "check frameid done..."
	rm ${tmp_log_file}
}

###################################################
# Usage:
# check vps test 1 pipe preinterrupt frameid, timestamp, tv is same
# Arguments:
# 	vps test logfile
# 	vps test pipes, 0~15
# 	check max frameid, eg 1001
# Returns:
# 	None
###################################################		
function preinterrupt_check_same_frameid(){
	check_log_file=$1
	pipe_nums=$2
	frames=$3
	# mod_param_val1=$4
	echo "${check_log_file}"
	tmp_log_file="tmp.log"
	for i in $(seq 0 ${pipe_nums})
		
	do
		grep "frameid" ${check_log_file} | grep "pipe(${i})" > ${tmp_log_file}
		for j in $(seq 1 ${frames})
		do
			str="frameid=${j},"
			count=`grep ${str} ${tmp_log_file} | grep -v "HB_VIO_ISP_YUV_DATA" | wc -l`
			if [[ ${count} -ne 2 ]]; then
				echo " ERROR pipe(${i}) frame ${j} not unique... count:${count}"
				echo " ERROR pipe(${i}) frame ${j} not unique... count:${count}" >> ${check_log_file}
				grep ${str} ${tmp_log_file}
			fi
		done
	done
	echo "check frameid done..."
	rm ${tmp_log_file}
}
###################################################
# Usage:
# check vps test frameid, timestamp, tv is same, with api loops test
# Arguments:
# 	vps test logfile
# 	vps test pipes, start_pipe: 0~15
# 	vps test pipes, end_pipe: 0~15
# 	check max frameid, eg 1001
# 	api loops, eg 3
# Returns:
# 	None
###################################################
function check_same_frameid_with_loop(){
	check_log_file=$1
	pipe_start=$2
	pipe_end=$3
	frames=$4
	loops=$5
	echo "${check_log_file}"
	tmp_log_file="tmp.log"
	for i in $(seq ${pipe_start} ${pipe_end})
	do
		grep "frame" ${check_log_file} | grep "pipe(${i})" > ${tmp_log_file}
		for j in $(seq 1 ${frames})
		do
			str="frame(${j})"
			count=`grep ${str} ${tmp_log_file} | grep -v "HB_VIO_ISP_YUV_DATA" | grep -v "HB_VIO_ISP_RAW_DATA" | wc -l`
			if [[ ${count} -ne ${loops} ]]; then
				echo "ERROR pipe(${i}) frame ${j} not unique... count:${count}, expect loop:${loops}"
				grep ${str} ${tmp_log_file}
			fi
		done
		echo "pipe(${i}) check frameid done..."
	done
	echo "check frameid done..."
	
	err_count=`grep -Ev 'OpenConfigFile|ShakeHand' ${check_log_file} | grep -c "error"`
	if [[ ${err_count} -ne 0 ]]; then
		echo "find ${err_count} ERROR"
	fi
	
	fail_count=`grep -Ev 'OpenConfigFile|ShakeHand' ${check_log_file} | grep -c "fail"`
	if [[ ${fail_count} -ne 0 ]]; then
		echo "find ${fail_count} fail"
	fi

	timeout_count=`grep -Ev 'OpenConfigFile|ShakeHand' ${check_log_file} | grep -c "timeout"`
	if [[ ${timeout_count} -ne 0 ]]; then
		echo "find ${timeout_count} timeout"
	fi
	echo "check log file done ..."
	
	rm ${tmp_log_file}
}

###################################################
# Usage:
# check vps test frameid, timestamp, tv is same, with api loops test
# Arguments:
# 	vps test logfile
# 	vps test pipes, start_pipe: 0~15
# 	vps test pipes, end_pipe: 0~15
# 	check max frameid, eg 1001
# 	api loops, eg 3
# Returns:
# 	None
###################################################
function check_same_frameid_with_loop_gt_8_pipes(){
	check_log_file=$1
	pipe_start=$2
	pipe_end=$3
	frames=$4
	loops=$5
	echo "${check_log_file}"
	# tmp_log_file="tmp.log"
	for i in $(seq ${pipe_start} ${pipe_end})
	do
		tmp_log_file="tmp_${i}.log"
		grep "frameid" ${check_log_file} | grep "pipe(${i})" > ${tmp_log_file}
		for j in $(seq 1 ${frames})
		do
			str="frameid=${j},"
			count=`grep ${str} ${tmp_log_file} | grep -v "HB_VIO_ISP_YUV_DATA" | wc -l`
			if [[ ${count} -ne ${loops} ]]; then
				echo " ERROR pipe(${i}) frame ${j} not unique... count:${count}, expect loop:${loops}"
				echo " ERROR pipe(${i}) frame ${j} not unique... count:${count}, expect loop:${loops}" >> ${check_log_file}
				grep ${str} ${tmp_log_file} | grep -v "HB_VIO_ISP_YUV_DATA" 
				grep ${str} ${tmp_log_file} | grep -v "HB_VIO_ISP_YUV_DATA" >> ${check_log_file} 
			fi
		done
		echo "pipe(${i}) check frameid done..."
		rm ${tmp_log_file}
	done
	echo "check frameid done..."
	# rm ${tmp_log_file}
}

###################################################
# Usage:
# check vps test tv used for lpwm sync
# Arguments:
# 	vps test logfile
# 	vps test pipes, 0~15
# 	check max frameid, eg 1001
# Returns:
# 	None
###################################################
function check_lpwm_sync(){
	check_log_file=$1
	pipe_start=$2
	pipe_end=$3
	frames=$4
	loops=$5
	if [[ $# != 6 ]]; then
		tv_diff=33333
	else
		tv_diff=$6
	fi
	echo "${check_log_file} begin to check ts for lpwm sync...."
	echo "tv_diff is ${tv_diff}"
	tmp_log_file="tmp.log"
	max_tv_diff=$(( $tv_diff + 100 ))
	min_tv_diff=$(( $tv_diff - 100 ))
	for i in $(seq ${pipe_start} ${pipe_end})
	do
		grep "frameid" ${check_log_file} | grep "pipe(${i})" | grep -v HB_VIO_ISP_YUV_DATA > ${tmp_log_file}
		for j in $(seq 2 ${frames})
		do
			str_cur="frameid=${j},"
			pre_index=$(( $j - 1 ))
			str_pre="frameid=${pre_index},"
			ts_cur=`grep ${str_cur} ${tmp_log_file} | awk -F"ts_dec=" '{print $2}' | awk -F"," '{print $1}'`
			ts_pre=`grep ${str_pre} ${tmp_log_file} | awk -F"ts_dec=" '{print $2}' | awk -F"," '{print $1}'`
			ts_diff=$((${ts_cur}-${ts_pre}))
			if [[ ${ts_diff} -gt ${max_tv_diff} ]] || [[ ${ts_diff} -lt ${min_tv_diff} ]]; then
				#statements
				echo "pipe(${i}) frame_cur: ${str_cur} frame_pre:${str_pre} ts_cur:${ts_cur} ts_pre:${ts_pre} ts_diff: ${ts_diff}"
			fi
		done
		echo "pipe(${i}) check timestamp done..."
	done

	# for i in $(seq ${pipe_start} ${pipe_end})
	# do
	# 	grep "frameid" ${check_log_file} | grep "pipe(${i})" | grep -v HB_VIO_ISP_YUV_DATA > ${tmp_log_file}
	# 	for j in $(seq 2 ${frames})
	# 	do
	# 		str_cur="frameid=${j},"
	# 		pre_index=$(( $j - 1 ))
	# 		str_pre="frameid=${pre_index},"

	# 		tv_cur=`grep ${str_cur} ${tmp_log_file} | awk -F"tv=" '{print $2}' | awk -F"," '{print $1}'`
	# 		tv_pre=`grep ${str_pre} ${tmp_log_file} | awk -F"tv=" '{print $2}' | awk -F"," '{print $1}'`
	# 		tv_diff=$((${tv_cur}-${tv_pre}))
	# 		if [[ ${tv_diff} -gt ${max_tv_diff} ]] || [[ ${tv_diff} -lt ${min_tv_diff} ]]; then
	# 			#statements
	# 			echo "pipe(${i}) frame_cur: ${str_cur} frame_pre:${str_pre} tv_cur:${tv_cur} tv_pre:${tv_pre} tv_diff: ${tv_diff}"
	# 		fi
	# 	done
	# 	echo "pipe(${i}) check tv done..."
	# done
	echo "check timestamp done..."
	rm ${tmp_log_file}
}


###################################################
# Usage:
# wait process exit
# Arguments:
# 	process name
# Returns:
# 	None
###################################################
function wait_process_done(){
	check_process=$1
	while [[ 1 ]]; do
		#statements
		proc_cnt=`ps | grep ${check_process} | grep -v "grep" | wc -l`
		if [[ ${proc_cnt} -gt 0 ]]; then
			#statements
			echo "wait_process_done: ${check_process} process cnt: ${proc_cnt}"
			sleep 3
		else
			break
		fi
	done
	echo "${check_process} done..."
}


###################################################
# Usage:
# wait process exit
# Arguments:
# 	process name
# Returns:
# 	None
###################################################
function check_pym_md5_value(){
	
	echo "check yuv md5 value...."
	id=$1
	
	all_value=""
	for i in $(md5sum pid*.yuv | sort | awk -F" " '{print $1}')
	do
		if [[ -z "`echo "$all_value" | grep $i 2>/dev/null`" ]]
		then
			all_value=$all_value" "$i
		fi
	done
		
	md5_value_bak=`cat 02_pym/real_md5_pym.txt | grep $id | awk -F":" '{print $2}'`
	
	echo "all_value:$all_value"
	echo "md5_value_bak:$md5_value_bak"
	if [[ "$all_value" == "$md5_value_bak" ]]
	then
		echo "the dump yuv picture is ok!"
	else
		echo "the dump yuv picture is failed..."
	fi
}

##################################################
#Usage:
# kill matched order process
# Arguments:
# 	process name
# 	matched order
# Returns:
# 	None
###################################################
function kill_process_opt(){
		test_process=$1
		kill_order=$2
		echo "kill ${test_process}"
		pids=$(ps | grep ${test_process} | grep -v grep | awk '{print $1}')
		echo "pids:${pids}"

		a=0
		for pid in ${pids}
		do
			a=$(($a+1))
			echo "pids[${a}]:${pid}"
			if [[ ${a} -eq ${kill_order} ]]; then
				kill -9 ${pid}
				echo "kill ${pid}"
				ps | grep ${pid}
				fi	
		done	
	
}

###################################################
# Usage:
# kill process
# Arguments:
# 	process name
# Returns:
# 	None
###################################################
function kill_process_done(){
	kill_process=$1
	while [[ 1 ]]; do
		#statements
		proc_cnt=`ps | grep ${kill_process} | grep -v "grep" | wc -l`
		if [[ ${proc_cnt} -gt 0 ]]; then
			#statements
			echo "kill_process_done: ${kill_process} process cnt: ${proc_cnt}"
			sleep 3
			killall ${kill_process}
			sleep 3
			kill -9 `ps | grep ${kill_process}| grep -v grep |awk '{print $1}'` 2>/dev/null
			sleep 3
		else
			break
		fi
	done
	echo "${kill_process} kill done..."
}

###################################################
# Usage:
# check stability bad log
# Arguments:
# 	log file
# Returns:
# 	None
###################################################
function check_stability_bad_log(){
	file_num=$1
	while [[ 1 ]]; do
		sleep 1
		if [[ ${file_num} -eq 1 ]]; then
			log_file1=$2
			bad_cnt1=`grep BAD ${log_file1} | grep -Ev "grep|consecutively" | wc -l`
			if [[ ${bad_cnt1} -gt 0 ]]; then
				killall vps_test_test
				break
			fi
		elif [[ ${file_num} -eq 2 ]]; then
			log_file1=$2
			log_file2=$3
			bad_cnt1=`grep BAD ${log_file1} | grep -Ev "grep|consecutively" | wc -l`
			bad_cnt2=`grep BAD ${log_file2} | grep -Ev "grep|consecutively" | wc -l`
			if [[ ${bad_cnt1} -gt 0 || ${bad_cnt2} -gt 0 ]]; then
				killall vps_test_test
				break
			fi
		elif [[ ${file_num} -eq 4 ]]; then
			log_file1=$2
			log_file2=$3
			log_file3=$4
			log_file4=$5
			bad_cnt1=`grep BAD ${log_file1} | grep -Ev "grep|consecutively" | wc -l`
			bad_cnt2=`grep BAD ${log_file2} | grep -Ev "grep|consecutively" | wc -l`
			bad_cnt3=`grep BAD ${log_file3} | grep -Ev "grep|consecutively" | wc -l`
			bad_cnt4=`grep BAD ${log_file4} | grep -Ev "grep|consecutively" | wc -l`
			if [[ ${bad_cnt1} -gt 0 || ${bad_cnt2} -gt 0 || ${bad_cnt3} -gt 0 || ${bad_cnt4} -gt 0 ]]; then
				killall vps_test_test
				break
			fi
		fi
	done
	echo
	echo "[--------------- BAD log exists ---------------]"
	echo "[------------------ Test stop -----------------]"
}

###################################################
# Usage:
# check loop stability bad log
# Arguments:
# 	log file
# Returns:
# 	None
###################################################
function check_loop_stability_bad_log(){
	file_num=$1
	for i in $(seq 0 300); do
		sleep 6
		if [[ ${file_num} -eq 1 ]]; then
			log_file1=$2
			bad_cnt1=`grep BAD ${log_file1} | grep -Ev "grep|consecutively" | wc -l`
			if [[ ${bad_cnt1} -gt 0 ]]; then
				killall vps_test_test
				echo
				echo "[--------------- BAD log exists ---------------]"
				echo "[------------------ Test stop -----------------]"
				break
			fi
		elif [[ ${file_num} -eq 2 ]]; then
			log_file1=$2
			log_file2=$3
			bad_cnt1=`grep BAD ${log_file1} | grep -Ev "grep|consecutively" | wc -l`
			bad_cnt2=`grep BAD ${log_file2} | grep -Ev "grep|consecutively" | wc -l`
			if [[ ${bad_cnt1} -gt 0 || ${bad_cnt2} -gt 0 ]]; then
				killall vps_test_test
				echo
				echo "[--------------- BAD log exists ---------------]"
				echo "[------------------ Test stop -----------------]"
				break
			fi
		elif [[ ${file_num} -eq 5 ]]; then
			log_file1=$2
			log_file2=$3
			log_file3=$4
			log_file4=$5
			log_file5=$6
			bad_cnt1=`grep BAD ${log_file1} | grep -Ev "grep|consecutively" | wc -l`
			bad_cnt2=`grep BAD ${log_file2} | grep -Ev "grep|consecutively" | wc -l`
			bad_cnt3=`grep BAD ${log_file3} | grep -Ev "grep|consecutively" | wc -l`
			bad_cnt4=`grep BAD ${log_file4} | grep -Ev "grep|consecutively" | wc -l`
			bad_cnt5=`grep BAD ${log_file5} | grep -Ev "grep|consecutively" | wc -l`
			if [[ ${bad_cnt1} -gt 0 || ${bad_cnt2} -gt 0 || ${bad_cnt3} -gt 0 || ${bad_cnt4} -gt 0 || ${bad_cnt5} -gt 0 ]]; then
				killall vps_test_test
				echo
				echo "[--------------- BAD log exists ---------------]"
				echo "[------------------ Test stop -----------------]"
				break
			fi
		fi
	done
}

###################################################
# Usage:
# check isp frame id
# Arguments:
# 	vps test logfile
# 	vps test pipes, 0~15
# 	check max frameid, eg 1001
# Returns:
# 	None
###################################################
function check_isp_frameid(){
	check_log_file=$1
	pipe_nums=$2
	frames=$3
	echo "${check_log_file}"
	tmp_log_file="tmp.log"
	for i in $(seq 0 ${pipe_nums})
	do
		grep "frameid" ${check_log_file} | grep "pipe(${i})" > ${tmp_log_file}
		for j in $(seq 1 ${frames})
		do
			str="frameid=${j},"
			count=`grep ${str} ${tmp_log_file} | grep "HB_VIO_ISP_YUV_DATA" | wc -l`
			if [[ ${count} -ne 1 ]]; then
				echo " ERROR pipe(${i}) HB_VIO_ISP_YUV_DATA frame ${j} not unique... count:${count}"
				echo " ERROR pipe(${i}) HB_VIO_ISP_YUV_DATA frame ${j} not unique... count:${count}">>${check_log_file}
				grep ${str} ${tmp_log_file}
				grep ${str} ${tmp_log_file}>>${check_log_file}
			fi
		done
		echo "pipe(${i}) HB_VIO_ISP_YUV_DATA check frameid done..."
	done
	echo "check HB_VIO_ISP_YUV_DATA frameid done..."
	rm ${tmp_log_file}
}

###################################################
# Usage:
# generate random integer
# Arguments:
# 	range start
# 	range end
# Returns:
# random integer between range start and range end
###################################################
function rand()
{
    min=$1
    max=$(($2-$min+1))
    num=$(($RANDOM+1000000000))
    echo $(($num%$max+$min))
}

###################################################
# Usage:
# check isp 2a ae
# Arguments:
# 	vps test logfile
# 	vps test pipes, 0~15
# 	check max frameid, eg 1001
# Returns:
# 	None
###################################################
function check_isp_2a_ae(){
	check_log_file=$1
	pipe_nums=$2
	frames=$3
	echo "${check_log_file}"
	tmp_log_file="tmp.log"
	for i in $(seq 0 ${pipe_nums})
	do
		grep "ae_exposure=" ${check_log_file} | grep "pipe(${i})" | grep -v "warning" > ${tmp_log_file}
		file_size=`ls -l "${tmp_log_file}" | awk '{print $5}'`
		if [[ $file_size -eq 0 ]];then
			echo "error ${tmp_log_file} size is 0"
			exit 1
		fi
		for j in $(seq 1 ${frames})
		do
			str="frameid(${j})"
			count=`grep ${str} ${tmp_log_file} | awk -F 'frameid' '{print $2}' | uniq | wc -l`
			if [[ ${count} -gt 1 ]]; then
				echo " ERROR pipe(${i}) frame ${j}  ae_info not unique... count:${count}"
				grep ${str} ${tmp_log_file} | uniq
			fi
		done
		echo "pipe(${i}) ae_info check done..."
	done
	echo "check ae_info done..."
	rm ${tmp_log_file}
}


###################################################
# Usage:
# check isp 2a awb
# Arguments:
# 	vps test logfile
# 	vps test pipes, 0~15
# 	check max frameid, eg 1001
# Returns:
# 	None
###################################################
function check_isp_2a_awb(){
	check_log_file=$1
	pipe_nums=$2
	frames=$3
	echo "${check_log_file}"
	tmp_log_file="tmp.log"
	for i in $(seq 0 ${pipe_nums})
	do
		grep "rgain=" ${check_log_file} | grep "pipe(${i})" > ${tmp_log_file}
		file_size=`ls -l "${tmp_log_file}" | awk '{print $5}'`
		if [[ $file_size -eq 0 ]];then
			echo "error ${tmp_log_file} size is 0"
			exit 1
		fi
		for j in $(seq 1 ${frames})
		do
			str="frameid(${j})"
			count=`grep ${str} ${tmp_log_file} | awk -F 'frameid' '{print $2}' | uniq | wc -l`
			if [[ ${count} -gt 1 ]]; then
				echo " ERROR pipe(${i}) frame ${j}  awb_info not unique... count:${count}"
				grep ${str} ${tmp_log_file} | uniq
			fi
		done
		echo "pipe(${i}) awb_info check done..."
	done
	echo "check awb_info done..."
	rm ${tmp_log_file}
}

###################################################
# Usage:
# check isp 2a ae stat md5
# Arguments:
# 	vps test logfile
# 	vps test pipes, 0~15
# 	check max frameid, eg 1001
# Returns:
# 	None
###################################################
function check_isp_2a_ae_stat_md5(){
	check_log_file=$1
	pipe_nums=$2
	frames=$3
	echo "${check_log_file}"
	tmp_log_file="tmp.log"
	for i in $(seq 0 ${pipe_nums})
	do
		grep "ae_statistics md5=" ${check_log_file} | grep "pipe(${i})" > ${tmp_log_file}
		file_size=`ls -l "${tmp_log_file}" | awk '{print $5}'`
		if [[ $file_size -eq 0 ]];then
			echo "error ${tmp_log_file} size is 0"
			exit 1
		fi
		for j in $(seq 1 ${frames})
		do
			str="frameid(${j})"
			count=`grep ${str} ${tmp_log_file} | awk -F 'frameid' '{print $2}' |  uniq | wc -l`
			if [[ ${count} -gt 1 ]]; then
				echo " ERROR pipe(${i}) frame ${j}  ae_statistics md5 not unique... count:${count}"
				grep ${str} ${tmp_log_file} | uniq
			fi
		done
		echo "pipe(${i}) ae_statistics md5 check done..."
	done
	echo "check ae_statistics md5 done..."
	rm ${tmp_log_file}
}

###################################################
# Usage:
# check isp 2a awb stat md5
# Arguments:
# 	vps test logfile
# 	vps test pipes, 0~15
# 	check max frameid, eg 1001
# Returns:
# 	None
###################################################
function check_isp_2a_awb_stat_md5(){
	check_log_file=$1
	pipe_nums=$2
	frames=$3
	echo "${check_log_file}"
	tmp_log_file="tmp.log"
	for i in $(seq 0 ${pipe_nums})
	do
		grep "awb_statistics md5=" ${check_log_file} | grep "pipe(${i})" > ${tmp_log_file}
		file_size=`ls -l "${tmp_log_file}" | awk '{print $5}'`
		if [[ $file_size -eq 0 ]];then
			echo "error ${tmp_log_file} size is 0"
			exit 1
		fi
		for j in $(seq 1 ${frames})
		do
			str="frameid(${j})"
			count=`grep ${str} ${tmp_log_file} | awk -F 'frameid' '{print $2}' | uniq | wc -l`
			if [[ ${count} -gt 1 ]]; then
				echo " ERROR pipe(${i}) frame ${j}  awb_statistics md5 not unique... count:${count}"
				grep ${str} ${tmp_log_file} | uniq
			fi
		done
		echo "pipe(${i}) awb_statistics md5 check done..."
	done
	echo "check awb_statistics md5 done..."
	rm ${tmp_log_file}
}

###################################################
# Usage:
# check isp 2a awb stat
# Arguments:
# 	vps test logfile
# 	vps test pipes, 0~15
# 	check max frameid, eg 1001
# Returns:
# 	None
###################################################
function check_isp_2a_awb_stat(){
	check_log_file=$1
	pipe_nums=$2
	frames=$3
	echo "${check_log_file}"
	awb_rg_mean="awb_rg_mean.log"
	awb_bg_mean="awb_bg_mean.log"
	for i in $(seq 0 ${pipe_nums})
	do
		grep "get_awb_statistics rg_mean" ${check_log_file} | grep "pipe(${i})" > pipe${i}_${awb_rg_mean}
		grep "get_awb_statistics bg_mean" ${check_log_file} | grep "pipe(${i})" > pipe${i}_${awb_bg_mean}
		file_size=`ls -l "pipe${i}_${awb_rg_mean}" | awk '{print $5}'`
		if [[ $file_size -eq 0 ]];then
			echo "error pipe${i}_${awb_rg_mean} size is 0"
			exit 1
		fi
		file_size=`ls -l "pipe${i}_${awb_bg_mean}" | awk '{print $5}'`
		if [[ $file_size -eq 0 ]];then
			echo "error pipe${i}_${awb_bg_mean} size is 0"
			exit 1
		fi

		rg_mean=`cat "pipe${i}_${awb_rg_mean}" | awk -F '=' '{print $3}'`
		num=0
		cur_rg_mean=0
		for j in $rg_mean
		do
			d_rg_mean=$(($j-$cur_rg_mean))
			if [[ $d_rg_mean -gt 100 ]] || [[ $d_rg_mean -lt -100 ]];then
				if [[ $num -gt 10 ]];then
					echo "error pipe${i} count:$num rg_mean:$j Float out of range."
				else
					:
				fi
			fi
			let num++
			cur_rg_mean=$j
		done

		bg_mean=`cat "pipe${i}_${awb_bg_mean}" | awk -F '=' '{print $3}'`
		num=0
		cur_bg_mean=0
		for j in $bg_mean
		do
			d_bg_mean=$(($j-$cur_bg_mean))
			if [[ $d_bg_mean -gt 100 ]] || [[ $d_bg_mean -lt -100 ]];then
				if [[ $num -gt 10 ]];then
					echo "error pipe${i} count:$num bg_mean:$j Float out of range."
				else
					:
				fi
			fi
			let num++
			cur_bg_mean=$j
		done
	done
	echo "check awb_statistics done..."
}

###################################################
# Usage:
# check isp 2a ae stat
# Arguments:
# 	vps test logfile
# 	vps test pipes, 0~15
# 	check max frameid, eg 1001
# Returns:
# 	None
###################################################
function check_isp_2a_ae_stat(){
	check_log_file=$1
	pipe_nums=$2
	frames=$3
	echo "${check_log_file}"
	ae_full_sum="ae_full_sum.log"
	ae_full_mean="ae_full_mean.log"
	for i in $(seq 0 ${pipe_nums})
	do
		grep "get_ae_statistics full_sum" ${check_log_file} | grep "pipe(${i})" > pipe${i}_${ae_full_sum}
		grep "get_ae_statistics full_mean" ${check_log_file} | grep "pipe(${i})" > pipe${i}_${ae_full_mean}
		file_size=`ls -l "pipe${i}_${ae_full_sum}" | awk '{print $5}'`
		if [[ $file_size -eq 0 ]];then
			echo "error pipe${i}_${ae_full_sum} size is 0"
			exit 1
		fi
		file_size=`ls -l "pipe${i}_${ae_full_mean}" | awk '{print $5}'`
		if [[ $file_size -eq 0 ]];then
			echo "error pipe${i}_${ae_full_mean} size is 0"
			exit 1
		fi
		full_sum=`cat "pipe${i}_${ae_full_sum}" | awk -F '=' '{print $3}'`
		num=0
		cur_full_sum=0
		for j in $full_sum
		do
			d_full_sum=$(($j-$cur_full_sum))
			if [[ $d_full_sum -gt 100000 ]] || [[ $d_full_sum -lt -100000 ]];then
				if [[ $num -gt 10 ]];then
					echo "error pipe${i} count:$num full_sum:$j Float out of range."
				else
					:
				fi
			fi
			let num++
			cur_full_sum=$j
		done

		full_mean=`cat "pipe${i}_${ae_full_mean}" | awk -F '=' '{print $3}'`
		num=0
		cur_full_mean=0
		for j in $full_mean
		do
			d_full_mean=$(($j-$cur_full_mean))
			if [[ $d_full_mean -gt 5 ]] || [[ $d_full_mean -lt -5 ]];then
				if [[ $num -gt 10 ]];then
					echo "error pipe${i} count:$num full_mean:$j Float out of range."
				else
					:
				fi
			fi
			let num++
			cur_full_mean=$j
		done		
	done
	echo "check ae_statistics done..."
}