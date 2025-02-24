#!/bin/bash
let index=${1}-1
let module=503+$index

dmesg -C
if [ "$2" = "SoT_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "SoT_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "SoT_sync_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 001
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "SoT_sync_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "EoT_sync_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 002
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "EoT_sync_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "escape_mode_entry_cmd_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 003
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "escape_mode_entry_cmd_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "lp_transmit_sync_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 004
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "lp_transmit_sync_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "peri_timeout_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 005
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "peri_timeout_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "false_ctrl_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 006
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "false_ctrl_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ecc_error" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 007
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "ecc_error"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "eccmul_error" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 008
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "eccmul_error"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "long_pkt_checksum_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 009
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "long_pkt_checksum_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "datatype_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 0010
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "datatype_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "vcid_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 0011
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "vcid_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "transmit_length_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 0012
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "transmit_length_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "dsi_protocol_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 0013
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "dsi_protocol_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "lane0_ErrEsc" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 0014
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "lane0_ErrEsc"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "lane0_ErrSyncEsc" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 0015
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "lane0_ErrSyncEsc"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "lane0_ErrControl" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 0016
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "lane0_ErrControl"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "lane0_ErrContrentionLP0" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 0017
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "lane0_ErrContrentionLP0"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "lane0_ErrContrentionLP1" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 0018
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status0" | grep "lane0_ErrContrentionLP1"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "hs_tx_timeout_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 100
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status1" | grep "hs_tx_timeout_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "lp_rx_timeout_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 101
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status1" | grep "lp_rx_timeout_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "received_pkt_ecc_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 102
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status1" | grep "received_pkt_ecc_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "received_pkt_eccmul_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 103
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status1" | grep "received_pkt_eccmul_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "received_pkt_pld_crc_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 104
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status1" | grep "received_pkt_pld_crc_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "pkt_size_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 105
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status1" | grep "pkt_size_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "eot_pkt_trans_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 106
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status1" | grep "eot_pkt_trans_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "dpi_pld_wr_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 107
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status1" | grep "dpi_pld_wr_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "cmd_wr_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 108
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status1" | grep "cmd_wr_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "pld_wr_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 109
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status1" | grep "pld_wr_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "pld_send_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 110
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status1" | grep "pld_send_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "pld_rd_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 111
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status1" | grep "pld_rd_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "pld_recv_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 112
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status1" | grep "pld_recv_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "dpi_buff_pld_under" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 113
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status1" | grep "dpi_buff_pld_under"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "apb_in_parity_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 200
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "apb_in_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "edpi_in_parity_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 201
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "edpi_in_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "regbank_reg_parity_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 202
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "regbank_reg_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "to_hstx_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 203
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "to_hstx_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "to_lprx_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 204
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "to_lprx_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "to_hstxrdy_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 205
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "to_hstxrdy_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "to_lptxrdy_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 206
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "to_lptxrdy_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "to_lptxtrig_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 207
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "to_lptxtrig_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "to_lptxulps_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 208
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "to_lptxulps_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "to_bta_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 209
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "to_bta_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "dpipixelmem_ecc_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 210
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "dpipixelmem_ecc_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "genericpldmem_ecc_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 211
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "genericpldmem_ecc_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "genericreadmem_ecc_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 212
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "genericreadmem_ecc_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "dpipixelmem_ecc_multpl_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 213
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "dpipixelmem_ecc_multpl_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "genericpldmem_ecc_multpl_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 214
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "genericpldmem_ecc_multpl_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "genericreadmem_ecc_multpl_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 215
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "genericreadmem_ecc_multpl_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "bcm_pclk_ap_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 216
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "bcm_pclk_ap_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "bcm_lanebyteclk_ap_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 217
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "bcm_lanebyteclk_ap_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "bcm_dpiclk_ap_err" ]; then
	let err=18-$index*10
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 218
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_diag_interrupt" | grep "int_status2" | grep "bcm_dpiclk_ap_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "dpi_waddr_parity_err" ]; then
	let err=48-$index*13
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_dpi_waddr_parity" | grep "mipi_dsi${index}_dpi_waddr_parity" | grep "dpi_waddr_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "dpi_raddr_parity_err" ]; then
	let err=49-$index*13
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_dpi_raddr_parity" | grep "mipi_dsi${index}_dpi_raddr_parity" | grep "dpi_raddr_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "genread_waddr_parity_err" ]; then
	let err=50-$index*13
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_genread_waddr_parity" | grep "mipi_dsi${index}_genread_waddr_parity" | grep "genread_waddr_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "genread_raddr_parity_err" ]; then
	let err=51-$index*13
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_genread_raddr_parity" | grep "mipi_dsi${index}_genread_raddr_parity" | grep "genread_raddr_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "genpld_waddr_parity_err" ]; then
	let err=52-$index*13
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_genpld_waddr_parity" | grep "mipi_dsi${index}_genpld_waddr_parity" | grep "genpld_waddr_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "genpld_raddr_parity_err" ]; then
	let err=53-$index*13
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_genpld_raddr_parity" | grep "mipi_dsi${index}_genpld_raddr_parity" | grep "genpld_raddr_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "apb_out_parity_err" ]; then
	let err=59-$index*13
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_apb_out_parity" | grep "mipi_dsi${index}_apb_out_parity" | grep "apb_out_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "edpi_out_parity_err" ]; then
	let err=60-$index*13
	stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_dsi_host${index}_edpi_out_parity" | grep "mipi_dsi${index}_edpi_out_parity" | grep "edpi_out_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

fi