#!/bin/bash

RED='\033[1;31m'
GREEN='\033[0;32m'
YELOW='\033[33m'
RESET='\033[0m'


camera_case=$1
test_type=$2

log_file="/tmp/camera_diag_test.log"
diag_id_file="/tmp/diag_id.log"
record_file="/tmp/fail_record.log"
node_num=0
err_num=0
inc=1

function do_camera_cmd() {
        echo -e "==== Run $camera_case ===="
        $camera_case > /dev/null &
	sleep 5
	try_cnt=0
	while [ 1 ]
	do
		pid=`ps -aux | grep hbn_camera_test | grep -v grep | grep -v "hbn_camera_test.sh" | grep -v "/bin/bash" | awk '{print $2}'`
		if [[ ${pid} -eq "" ]];then
			let try_cnt=$try_cnt+1
		else
			break
		fi
		sleep 1
		if [[ $try_cnt -eq 50 ]];then
			break
		fi
	done

	echo "==================begin: try $try_cnt===================="

        pid=`ps -aux | grep hbn_camera_test | grep -v grep | grep -v "hbn_camera_test.sh" | grep -v "/bin/bash" | awk '{print $2}'`
	if [[ ${pid} -eq "" ]];then
		echo "==== Camera case exec failed ===="
		exit 1
	fi
	logcat -c
	try_cnt=0
	while [ 1 ]
	do
		ls /tmp/cam_diag_test$pid
		if [ "$?" -eq "0" ];then
			echo -e "==== diag_nod=/tmp/cam_diag_test$pid ===="
			break
		else
			let try_cnt=$try_cnt+1
		fi
		sleep 1
		if [[ $try_cnt -eq 50 ]];then
			break
		fi
	done
}

function sensor_diag_inject_test() {
        if [ -f "${log_file}" ];then
                rm ${log_file}
                rm ${diag_id_file}
        fi
        logcat -v time > ${log_file} &
        echo "diag_show=-1" > /tmp/cam_diag_test${pid}
        sleep 10
	sync
        cat ${log_file} |grep -E "diag_id=0x40"|awk -F "diag_id=" '{print $2}'|awk -F ", status" '{print $1}' > ${diag_id_file}
        sleep 1

        # 统计Sensor Diag_id个数
        line_cnt=$(grep -c "" ${diag_id_file})
        echo -e "==== sensor diag id count = $line_cnt ===="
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
		sleep 1
		cnt=`grep -icE "module_id: ${module_id}, event_id: ${event_id},.* status: 1" ${log_file}`
		sleep 0.5
		# 通过log筛选判断是否故障注入成功
		if [[ ${cnt} -gt 0 ]]; then
			echo -e "$GREEN Cam diag inject ${diag_id} success! ${RESET}"
		else
			echo -e "$RED Cam diag inject ${diag_id} failed! ${RESET}"
                        echo "diag_id=${diag_id} > /tmp/cam_diag_test${pid}" >> ${record_file}
			err_num=`expr ${err_num} + ${inc}`
			#break
		fi
		echo "clean_diag_id=${diag_id} > /tmp/cam_diag_test${pid}"
		echo "clean_diag_id=${diag_id}" > /tmp/cam_diag_test${pid}
		sleep 1
		# 通过log筛选判断是否故障清除成功
		clean_cnt=`grep -icE "module_id: ${module_id}, event_id: ${event_id},.* status: 0" ${log_file}`
		if [[ ${clean_cnt} -gt 0 ]]; then
			echo -e "$GREEN Cam diag clean ${diag_id} success! ${RESET}"
		else
			echo -e "$RED Cam diag clean ${diag_id} failed! ${RESET}"
                        echo "clean_diag_id=${diag_id} > /tmp/cam_diag_test${pid}" >> ${record_file}
			err_num=`expr ${err_num} + ${inc}`
			#break
		fi
		sleep 0.5
		node_num=`expr ${node_num} + ${inc}`
	done
}

function deserial_diag_inject_test() {
        if [ -f "${log_file}" ];then
                rm ${log_file}
                rm ${diag_id_file}
        fi
        logcat -v time > ${log_file} &
        echo "diag_show=-1" > /tmp/cam_diag_test${pid}
        sleep 10
	sync
        cat ${log_file} |grep -E "diag_id=0x1"|awk -F "diag_id=" '{print $2}'|awk -F ", status" '{print $1}' > ${diag_id_file}
        sleep 1

        # 统计Sensor Diag_id个数
        line_cnt=$(grep -c "" ${diag_id_file})
        echo -e "==== sensor diag id count = $line_cnt ===="
        for ((m=1;m<=${line_cnt};m++))
	do
		# 依次获取Diag_id
		diag_id=$(sed -n "${m}p" "${diag_id_file}")
		# 由Diag_id转换得出对应module_id和event_id
		module_id=0xc01${diag_id:6:1}
		subtype=${diag_id:6:1}
		event_id=0x00${diag_id:3:2}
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
		if [ ${subtype} == "F" -o ${subtype} == "0" ];then
			echo -e "$GREEN Diag type is ERRB or UNLOCK, Skip... ${RESET}"
                	continue
                fi

		echo "diag_id=${diag_id} > /tmp/cam_diag_test${pid}"
		echo "diag_id=${diag_id}" > /tmp/cam_diag_test${pid}
                if [ ${subtype} == "3" ];then
			sleep 30
                fi
		sleep 1
		cnt=`grep -icE "module_id: ${module_id}, event_id: ${event_id},.* status: 1" ${log_file}`
		sleep 0.5
		# 通过log筛选判断是否故障注入成功
		if [[ ${cnt} -gt 0 ]]; then
			echo -e "$GREEN Cam diag inject ${diag_id} success! ${RESET}"
		else
			echo -e "$RED Cam diag inject ${diag_id} failed! ${RESET}"
                        echo "diag_id=${diag_id} > /tmp/cam_diag_test${pid}" >> ${record_file}
			err_num=`expr ${err_num} + ${inc}`
			#break
		fi
		echo "clean_diag_id=${diag_id} > /tmp/cam_diag_test${pid}"
		echo "clean_diag_id=${diag_id}" > /tmp/cam_diag_test${pid}
		sleep 1
		# 通过log筛选判断是否故障清除成功
		clean_cnt=`grep -icE "module_id: ${module_id}, event_id: ${event_id},.* status: 0" ${log_file}`
		if [[ ${clean_cnt} -gt 0 ]]; then
			echo -e "$GREEN Cam diag clean ${diag_id} success! ${RESET}"
		else
			echo -e "$RED Cam diag clean ${diag_id} failed! ${RESET}"
                        echo "clean_diag_id=${diag_id} > /tmp/cam_diag_test${pid}" >> ${record_file}
			err_num=`expr ${err_num} + ${inc}`
			#break
		fi
		sleep 0.5
		node_num=`expr ${node_num} + ${inc}`
	done
}

function poc_diag_inject_test() {
        if [ -f "${log_file}" ];then
                rm ${log_file}
                rm ${diag_id_file}
        fi
        logcat -v time > ${log_file} &
        echo "diag_show=-1" > /tmp/cam_diag_test${pid}
        sleep 10
        cat ${log_file} |grep -E "diag_id=0x2"|awk -F "diag_id=" '{print $2}'|awk -F ", status" '{print $1}' > ${diag_id_file}
	sync
        sleep 1

        # 统计Sensor Diag_id个数
        line_cnt=$(grep -c "" ${diag_id_file})
        echo -e "==== sensor diag id count = $line_cnt ===="
        for ((m=1;m<=${line_cnt};m++))
	do
		# 依次获取Diag_id
		diag_id=$(sed -n "${m}p" "${diag_id_file}")
		# 由Diag_id转换得出对应module_id和event_id
		module_id=0xc02${diag_id:6:1}
		subtype=${diag_id:6:1}
		event_id=0x00${diag_id:3:2}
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
		if [ ${subtype} == "4" -o ${subtype} == "5" -o ${subtype} == "6" -o ${subtype} == "2" -o ${subtype} == "3" ];then
			echo -e "$GREEN Diag type is UVDD|OVDD|UVIN|OC|TS, Skip... ${RESET}"
                	continue
                fi

		echo "diag_id=${diag_id} > /tmp/cam_diag_test${pid}"
		echo "diag_id=${diag_id}" > /tmp/cam_diag_test${pid}
		sleep 1
		cnt=`grep -icE "module_id: ${module_id}, event_id: ${event_id},.* status: 1" ${log_file}`
		sleep 0.5
		# 通过log筛选判断是否故障注入成功
		if [[ ${cnt} -gt 0 ]]; then
			echo -e "$GREEN Cam diag inject ${diag_id} success! ${RESET}"
		else
			echo -e "$RED Cam diag inject ${diag_id} failed! ${RESET}"
                        echo "diag_id=${diag_id} > /tmp/cam_diag_test${pid}" >> ${record_file}
			err_num=`expr ${err_num} + ${inc}`
			#break
		fi
		echo "clean_diag_id=${diag_id} > /tmp/cam_diag_test${pid}"
		echo "clean_diag_id=${diag_id}" > /tmp/cam_diag_test${pid}
		sleep 1
		# 通过log筛选判断是否故障清除成功
		clean_cnt=`grep -icE "module_id: ${module_id}, event_id: ${event_id},.* status: 0" ${log_file}`
		if [[ ${clean_cnt} -gt 0 ]]; then
			echo -e "$GREEN Cam diag clean ${diag_id} success! ${RESET}"
		else
			echo -e "$RED Cam diag clean ${diag_id} failed! ${RESET}"
                        echo "clean_diag_id=${diag_id} > /tmp/cam_diag_test${pid}" >> ${record_file}
			err_num=`expr ${err_num} + ${inc}`
			#break
		fi
		sleep 0.5
		node_num=`expr ${node_num} + ${inc}`
	done
}

function do_test() {
        start_time=$(date +%s)
        do_camera_cmd
        if [ -z "$test_type" ] || [ "$test_type" == "all" ];then
                sensor_diag_inject_test
                deserial_diag_inject_test
                poc_diag_inject_test
        elif [ "$test_type" == "remote" ];then
                sensor_diag_inject_test
        elif [ "$test_type" == "sensor" ];then
                sensor_diag_inject_test
        elif [ "$test_type" == "local" ];then
                deserial_diag_inject_test
                poc_diag_inject_test
        elif [ "$test_type" == "deserial" ];then
                deserial_diag_inject_test
        elif [ "$test_type" == "poc" ];then
                poc_diag_inject_test
        fi
        kill -2 ${pid}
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
}

do_test
