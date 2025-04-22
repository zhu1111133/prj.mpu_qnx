#!/bin/bash
RED='\033[1;31m'
GREEN='\033[0;32m'
YELOW='\033[33m'
RESET='\033[0m'


function sen_diag_inject_and_clean() {
	logcat -v time > ${log_file} &
	echo "diag_show=-1 > /tmp/cam_diag_test${pid}"
	# 写节点打印出所有Diag Node信息
	echo "diag_show=-1" > /tmp/cam_diag_test${pid}
	# 筛选出Sensor Diag Node ID导出到文件
	sleep 9
	cat ${log_file} |grep -E "diag_id=0x40"|awk -F "diag_id=" '{print $2}'|awk -F ", status" '{print $1}' > ${diag_id_file}
	sleep 1
	# 统计Sensor Diag_id个数
	line_cnt=$(grep -c "" ${diag_id_file})
	echo "line_cnt=$line_cnt"
	for ((m=1;m<=${line_cnt};m++))
	do
		# 依次获取Diag_id
		diag_id=$(sed -n "${m}p" "${diag_id_file}")
		# 由Diag_id转换得出对应module_id和event_id
		module_id=0xc00${diag_id:6:1}
		subtype=${diag_id:6:1}
		event_id=0x000${diag_id:4:1}
		# 由Diag_id解析出对应port号
		port=`expr $((16#${diag_id:4:1})) - ${inc}`
		if [ -z "$1" ];then
			echo "-------------------------------------------------"
		else
			# 有传参时会解析传参的对应bit, 对应bit为1时才会测试对应port的故障
			if (( ($1 >> $port) & 1 )); then 
				echo "-------------------------------------------------"
			else
				echo -e "$GREEN Param2 bit${port} is null, Skip port_${port} test ... ${RESET}"
				continue
			fi
		fi
		echo "Port:${port} ->  module_id=${module_id} event_id=${event_id}"
		if [ ${subtype} == "E" -o ${subtype} == "4" ];then
			echo -e "$GREEN Diag type is ERRB or FCNT, Skip... ${RESET}"
                	continue
        fi

		echo "diag_id=${diag_id} > /tmp/cam_diag_test${pid}"
		echo "diag_id=${diag_id}" > /tmp/cam_diag_test${pid}
		sleep 2
		cnt=`grep -icE "module_id: ${module_id}, event_id: ${event_id}, prio: 2, status: 1" ${log_file}`
		sleep 1
		# 通过log筛选判断是否故障注入成功
		if [[ ${cnt} -gt 0 ]]; then
			echo -e "$GREEN Cam diag inject ${diag_id} success! ${RESET}"
		else
			echo -e "$RED Cam diag inject ${diag_id} failed! ${RESET}"
			err_num=`expr ${err_num} + ${inc}`
			#break
		fi
		echo "clean_diag_id=${diag_id} > /tmp/cam_diag_test${pid}"
		echo "clean_diag_id=${diag_id}" > /tmp/cam_diag_test${pid}
		sleep 2
		# 通过log筛选判断是否故障清除成功
		clean_cnt=`grep -icE "module_id: ${module_id}, event_id: ${event_id}, prio: 2, status: 0" ${log_file}`
		if [[ ${clean_cnt} -gt 0 ]]; then
			echo -e "$GREEN Cam diag clean ${diag_id} success! ${RESET}"
		else
			echo -e "$RED Cam diag clean ${diag_id} failed! ${RESET}"
			err_num=`expr ${err_num} + ${inc}`
			#break
		fi
		sleep 1
		node_num=`expr ${node_num} + ${inc}`
	done
}

echo -e "$YELOW >>>>>> J6 Sensor Diag Fault Inject/Clean Test <<<<<< ${RESET}"
start_time=$(date +%s)

log_file="/tmp/sensor_diag_test.log"
diag_id_file="/tmp/diag_id.log"
node_num=0
err_num=0
inc=1

if [ -f "${log_file}" ];then
        rm ${log_file}
        rm ${diag_id_file}
fi

start_time=$(date +%s)
killall -15 vpm_gtest

if [ -z "$1" ];then
	echo "no input parameter, will read board_id auto test ..."
else
	sleep 8
	echo -e "$YELOW ==== Run $1  ==== ${RESET}"
	logcat -c;/app/testcase/S09_VPS/testsuite/scripts/BU_j6x_scenario_test_case.sh $1 &
	sleep 12
	logcat -c
	pid=`ps |grep vpm_gtest|grep -v grep|awk '{print $1}'`

	sen_diag_inject_and_clean $2

	sleep 3
	kill -15 ${pid}
	killall logcat
	current_time=$(date +%s)
	elapsed_time=$((current_time - start_time))
	echo "Test ${node_num} node, time elapsed ${elapsed_time} s"
	if [[ ${err_num} -ne 0 ]];then
        	echo -e "$RED Test fail, err_num = ${err_num} ${RESET}"
	        exit ${err_num}
	else
        	echo -e "$GREEN No err, all successful ${RESET}"
        	exit 0
	fi
fi


kill -15 ${pid}
sleep 1
killall logcat

current_time=$(date +%s)
elapsed_time=$((current_time - start_time))
echo "Test ${node_num} node, time elapsed ${elapsed_time} s"

if [[ ${err_num} -ne 0 ]];then
        echo -e "$RED Test fail, err_num = ${err_num} ${RESET}"
        exit ${err_num}
else
        echo -e "$GREEN No err, all successful ${RESET}"
        exit 0
fi
