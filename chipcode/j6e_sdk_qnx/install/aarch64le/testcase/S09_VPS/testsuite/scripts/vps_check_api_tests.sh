#!/bin/bash
LOG_FILE_VPM="/userdata/vpslogfile_vpm.log"
LOG_FILE_SERVICE="/userdata/vpslogfile_service.log"
LOG_FILE_PARAM="/userdata/vpslogfile_param.log"
ERROR_PATTERN="FAILED"
first_arg=$1 #获取第一个参数
 


if [ "$first_arg" == "api_vpm" ]; then
	echo "run $first_arg"
	echo 0 > /sys/module/hobot_vio_common/parameters/vio_mp_en
    /app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh j6_api_test_hb_vpm > $LOG_FILE_VPM 
	cat /userdata/vpslogfile_vpm.log
	if grep "$ERROR_PATTERN" "$LOG_FILE_VPM" > /dev/null; then
		echo "Errors were found in the log file."
		exit 1
	else
		echo "No errors were found in the log file."
		exit 0
	fi
	
fi

if [ "$first_arg" == "api_service" ]; then
	echo "run $first_arg"
    /app/testcase/S09_VPS/testsuite/scripts/j6x_scenario_test_case.sh j6_api_test_service_hb_vpm > $LOG_FILE_SERVICE 
	cat /userdata/vpslogfile_service.log
	if grep "$ERROR_PATTERN" "$LOG_FILE_SERVICE" > /dev/null; then
		echo "Errors were found in the log file."
		exit 1
	else
		echo "No errors were found in the log file."
		exit 0
	fi
	
fi

if [ "$first_arg" == "api_param" ]; then
	echo "run $first_arg"
	echo 0 > /sys/module/hobot_vio_common/parameters/vio_mp_en
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vps_api_test_case_all.sh p > $LOG_FILE_PARAM 
	if grep "$ERROR_PATTERN" "$LOG_FILE_PARAM" > /dev/null; then
		echo "Errors were found in the log file."
		exit 1
	else
		echo "No errors were found in the log file."
		exit 0
	fi
fi


	