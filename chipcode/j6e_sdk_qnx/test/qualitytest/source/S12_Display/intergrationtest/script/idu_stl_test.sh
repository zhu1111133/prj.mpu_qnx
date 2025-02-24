#!/bin/bash

let index=${1}-1
let module=335+$index
CMD_DIR=

dmesg -C
if [ "$2" = "frame_repeat_err" ]; then
	let err=91+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep idu${index}_repeat_frame_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "reg_parity_err" ]; then
	let err=92+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep idu${index}_mission_int_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "conflict_error" ]; then
	let err=93+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep idu${index}_conflict_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "wr_pattern_compare_err" ]; then
	let err=94+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep idu${index}_test_pattern_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd6_pattern_compare_err" ]; then
	let err=94+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1
	sleep 0.1
	dmesg | grep idu${index}_test_pattern_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd5_pattern_compare_err" ]; then
	let err=94+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 2
	sleep 0.1
	dmesg | grep idu${index}_test_pattern_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd4_pattern_compare_err" ]; then
	let err=94+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 3
	sleep 0.1
	dmesg | grep idu${index}_test_pattern_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd3_pattern_compare_err" ]; then
	let err=94+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 4
	sleep 0.1
	dmesg | grep idu${index}_test_pattern_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd2_pattern_compare_err" ]; then
	let err=94+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 5
	sleep 0.1
	dmesg | grep idu${index}_test_pattern_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd1_pattern_compare_err" ]; then
	let err=94+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 6
	sleep 0.1
	dmesg | grep idu${index}_test_pattern_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "upscale_mission_ecc" ]; then
	let err=95+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep idu${index}_upscale_mission_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "upscale6_mission_crc" ]; then
	let err=95+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1
	sleep 0.1
	dmesg | grep idu${index}_upscale_mission_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "upscale5_mission_crc" ]; then
	let err=95+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 2
	sleep 0.1
	dmesg | grep idu${index}_upscale_mission_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "upscale4_mission_crc" ]; then
	let err=95+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 3
	sleep 0.1
	dmesg | grep idu${index}_upscale_mission_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "upscale3_mission_crc" ]; then
	let err=95+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 4
	sleep 0.1
	dmesg | grep idu${index}_upscale_mission_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "upscale_latent_ecc" ]; then
	let err=96+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep idu${index}_upscale_latent_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "clut_mission_ecc" ]; then
	let err=97+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep idu${index}_clut_mission_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "clut_latent_ecc" ]; then
	let err=98+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep idu${index}_clut_latent_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd1_lbuf_compare_crc" ]; then
	let err=99+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep idu${index}_lbuf_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd2_lbuf_compare_crc" ]; then
	let err=99+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1
	sleep 0.1
	dmesg | grep idu${index}_lbuf_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd3_lbuf_compare_crc" ]; then
	let err=99+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 2
	sleep 0.1
	dmesg | grep idu${index}_lbuf_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd4_lbuf_compare_crc" ]; then
	let err=99+$index*14
	echo $module
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 3
	sleep 0.1
	dmesg | grep idu${index}_lbuf_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd5_lbuf_compare_crc" ]; then
	let err=99+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 4
	sleep 0.1
	dmesg | grep idu${index}_lbuf_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd6_lbuf_compare_crc" ]; then
	let err=99+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 5
	sleep 0.1
	dmesg | grep idu${index}_lbuf_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "wr_fifo_ctrl_dcls_rd" ]; then
	let err=100+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep idu${index}_dcls_fifoctrl_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "wr_fifo_ctrl_dcls_wr" ]; then
	let err=100+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1
	sleep 0.1
	dmesg | grep idu${index}_dcls_fifoctrl_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd_fifo_ctrl_dcls_wr" ]; then
	let err=100+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 2
	sleep 0.1
	dmesg | grep idu${index}_dcls_fifoctrl_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd_fifo_ctrl_dcls_rd" ]; then
	let err=100+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 3
	sleep 0.1
	dmesg | grep idu${index}_dcls_fifoctrl_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd1_err_fusadcls_dma_dcls" ]; then
	let err=101+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep idu${index}_dcls_datapack_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd2_err_fusadcls_dma_dcls" ]; then
	let err=101+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1
	sleep 0.1
	dmesg | grep idu${index}_dcls_datapack_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd3_err_fusadcls_dma_dcls" ]; then
	let err=101+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 2
	sleep 0.1
	dmesg | grep idu${index}_dcls_datapack_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd4_err_fusadcls_dma_dcls" ]; then
	let err=101+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 3
	sleep 0.1
	dmesg | grep idu${index}_dcls_datapack_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd5_err_fusadcls_dma_dcls" ]; then
	let err=101+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 4
	sleep 0.1
	dmesg | grep idu${index}_dcls_datapack_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd6_err_fusadcls_dma_dcls" ]; then
	let err=101+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 5
	sleep 0.1
	dmesg | grep idu${index}_dcls_datapack_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "wr_err_fusadcls_dma_dcls" ]; then
	let err=101+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 6
	sleep 0.1
	dmesg | grep idu${index}_dcls_datapack_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "upscale_size_err" ]; then
	let err=102+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep idu${index}_time_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "int_ap_upscale_data_stuck" ]; then
	let err=102+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1
	sleep 0.1
	dmesg | grep idu${index}_time_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "frame_time_err" ]; then
	let err=102+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 2
	sleep 0.1
	dmesg | grep idu${index}_time_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "line_time_err" ]; then
	let err=102+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 3
	sleep 0.1
	dmesg | grep idu${index}_time_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "int_ap_dpi_data_stuck" ]; then
	let err=102+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 4
	sleep 0.1
	dmesg | grep idu${index}_time_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "wrdma_compare_err" ]; then
	let err=103+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1
	sleep 0.1
	dmesg | grep idu${index}_dma_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd_sram_compare_err" ]; then
	let err=103+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep idu${index}_dma_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd_dma2_compare_err" ]; then
	let err=103+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 2
	sleep 0.1
	dmesg | grep idu${index}_dma_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd_dma1_compare_err" ]; then
	let err=103+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 3
	sleep 0.1
	dmesg | grep idu${index}_dma_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd_dma0_compare_err" ]; then
	let err=103+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 4
	sleep 0.1
	dmesg | grep idu${index}_dma_compare_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd4_mux_ctrl_dcls" ]; then
	let err=104+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep idu${index}_dcls_muxctrl_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rd3_mux_ctrl_dcls" ]; then
	let err=104+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1
	sleep 0.1
	dmesg | grep idu${index}_dcls_muxctrl_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "wr_mux_ctrl_dcls" ]; then
	let err=104+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 2
	sleep 0.1
	dmesg | grep idu${index}_dcls_muxctrl_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "dpi2ipi_ipi_parity" ]; then
	let err=87+$index*3
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep dpi2ipi${index}_ipi_parity_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "dpi2ipi_dpi_parity" ]; then
	let err=86+$index*3
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep dpi2ipi${index}_dpi_parity_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rgb2yuv_dpi_parity" ]; then
	let err=85+$index*3
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep rgb2yuv${index}_dpi_parity_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "rgb2yuv_dcls" ]; then
	let err=34-$index*4
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep rgb2yuv${index}_dcls_parity_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "dpi2ipi_dpi_dcls" ]; then
	let err=32-$index*4
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep dpi2ipi${index}_dpi_dcls_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ide_reg_parity" ]; then
	let err=3
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep ide_reg_parity_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret


fi

