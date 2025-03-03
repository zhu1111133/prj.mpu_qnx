#!/bin/bash

if [ $2 == "1" ];then
	hw_id=0
elif [ $2 == "2" ];then
	hw_id=1
elif [ $2 == "3" ];then
	hw_id=01
fi

if [ "$2" = "probe_time_test" ]; then

	dmesg | grep "start ide probe."
	dmesg | grep "hobot_idu_probe(0) sucess"
	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	for i in [1 2 3];do echo Command Result: $result;done;exit $ret;

elif [ "$2" = "idu_periodic_check_test" ]; then

	dmesg | grep "STL periodic check DE_REVISION" | grep "success"
	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	for i in [1 2 3];do echo Command Result: $result;done;exit $ret;

elif [ "$2" = "idu_selfcheck_test" ]; then

	dmesg | grep "[IDU0] STL selfcheck success"
	dmesg | grep "[IDU1] STL selfcheck success"
	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	for i in [1 2 3];do echo Command Result: $result;done;exit $ret;

elif [ "$2" = "dsi_periodic_check_test" ]; then

	dmesg | grep "STL periodic check DSI_REVISION" | grep "success"
	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	for i in [1 2 3];do echo Command Result: $result;done;exit $ret;

elif [ "$2" = "dsi_selfcheck_test" ]; then

	dmesg | grep "[MIPI DSI0] STL selfcheck success"
	dmesg | grep "[MIPI DSI1] STL selfcheck success"
	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	for i in [1 2 3];do echo Command Result: $result;done;exit $ret;

elif [ "$2" = "csi_periodic_check_test" ]; then

	dmesg | grep "STL periodic check CSI_REVISION" | grep "success"
	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	for i in [1 2 3];do echo Command Result: $result;done;exit $ret;

elif [ "$2" = "csi_selfcheck_test" ]; then

	dmesg | grep "[MIPI CSI TX0] STL selfcheck success"
	dmesg | grep "[MIPI CSI TX1] STL selfcheck success"
	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	for i in [1 2 3];do echo Command Result: $result;done;exit $ret;

elif [ "$2" = "idu_vpf_err_callback" ]; then
	dmesg | grep "idu" | grep "error callback"
	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	for i in [1 2 3];do echo Command Result: $result;done;exit $ret;
fi