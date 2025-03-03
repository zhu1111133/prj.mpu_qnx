#!/bin/bash
let index=${1}-1
let module=511+$index
CMD_DIR=

dmesg -C
if [ "$2" = "diag_interrupt" ]; then
	let err=17+$index*14
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep mipi_csi_tx${index}_diag_interrupt | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret
elif [ "$2" = "apb_reg_parity_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "amba_apb_interface_register_fault" | grep "reg_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "apb_sig_pulse_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 001
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "amba_apb_interface_register_fault" | grep "sig_pulse_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "phy_reg_parity_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 100
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "phy_interface_ctrl_register_fault" | grep "reg_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "phy_sig_pulse_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 101
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "phy_interface_ctrl_register_fault" | grep "sig_pulse_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "phy_lane_mgr_reg_parity_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 102
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "phy_interface_ctrl_register_fault" | grep "lane_mgr_reg_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "phy_elastbuf_duplicate_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 103
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "phy_interface_ctrl_register_fault" | grep "elastbuf_duplicate_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret


elif [ "$2" = "phy_scrambler_duplicate_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 104
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "phy_interface_ctrl_register_fault" | grep "scrambler_duplicate_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "pkt_reg_parity_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 200
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "packt_interface_register_fault" | grep "reg_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "pkt_chn_sel_duplicate_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 201
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "packt_interface_register_fault" | grep "chn_sel_duplicate_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "pkt_idi_ipi_ctrl_reg_parity_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 202
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "packt_interface_register_fault" | grep "idi_ipi_ctrl_reg_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "bank_reg_parity_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 300
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "register_bank_register_fault" | grep "reg_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "bank_sig_pulse_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 301
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "register_bank_register_fault" | grep "sig_pulse_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "cmu_reg_parity_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 400
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "cmu_register_fault" | grep "reg_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ecf_reg_parity_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 500
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "ecf_register_fault" | grep "reg_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "pkt_builder_reg_parity_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 600
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "packet_builder_register_fault" | grep "reg_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "pkt_builder_elasbuf_duplicate_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 601
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "packet_builder_register_fault" | grep "elastbuf_duplicate_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_reg_parity_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 700
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "idi_register_fault" | grep "reg_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_fifo_reg_parity_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 800
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "idi_fifo_register_fault" | grep "reg_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_fifo_elastbuf_duplicate_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 801
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "idi_fifo_register_fault" | grep "elastbuf_duplicate_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_reg_parity_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 900
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "ipi_register_fault" | grep "reg_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_fifo_reg_parity_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "ipi_fifo_register_fault" | grep "reg_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_fifo_elastbuf_duplicate_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1001
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "ipi_fifo_register_fault" | grep "elastbuf_duplicate_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "sync_duplicate_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1100
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "sync_register_fault" | grep "duplicate_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "handler_duplicate_err" ]; then
	let err=19-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1200
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault0" | grep "err_handler_register_fault" | grep "duplicate_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_hddp_ecc_err" ]; then
	let err=20-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault1" | grep "idi_fifo_ctrl_ecc_cf" | grep "hddp_ecc_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_pldp_ecc_err" ]; then
	let err=20-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 001
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault1" | grep "idi_fifo_ctrl_ecc_cf" | grep "pldp_ecc_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_hddp_ecc_err" ]; then
	let err=20-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 100
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault1" | grep "ipi_fifo_ctrl_ecc_cf" | grep "hddp_ecc_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_pldp_ecc_err" ]; then
	let err=20-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 101
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault1" | grep "ipi_fifo_ctrl_ecc_cf" | grep "pldp_ecc_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_hddp_eccmul_err" ]; then
	let err=21-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault2" | grep "idi_fifo_ctrl_ecc_ncf" | grep "hddp_eccmul_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_pldp_eccmul_err" ]; then
	let err=21-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 001
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault2" | grep "idi_fifo_ctrl_ecc_ncf" | grep "pldp_eccmul_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_hddp_eccmul_err" ]; then
	let err=21-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 100
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault2" | grep "ipi_fifo_ctrl_ecc_ncf" | grep "hddp_eccmul_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_pldp_eccmul_err" ]; then
	let err=21-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 101
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault2" | grep "ipi_fifo_ctrl_ecc_ncf" | grep "pldp_eccmul_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "pkt_builder_pldp_crc_err" ]; then
	let err=22-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault3" | grep "packet_builder_crc" | grep "pldp_crc_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_input_parity_err" ]; then
	let err=23-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault4" | grep "idi_input_parity" | grep "idi_input_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_input_parity_err" ]; then
	let err=23-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 100
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault4" | grep "ipi_input_parity" | grep "ipi_input_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "apb_input_parity_err" ]; then
	let err=23-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 200
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault4" | grep "apb_input_parity" | grep "apb_input_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "sync_diag0_err" ]; then
	let err=24-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault5" | grep "sync_diag0" | grep "sync_diag0_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "phy_to_hs_tx_err" ]; then
	let err=25-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault6" | grep "phy_fault" | grep "to_hs_tx_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "phy_contention_lp0_err" ]; then
	let err=25-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 001
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault6" | grep "phy_fault" | grep "contention_lp0_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "phy_contention_lp1_err" ]; then
	let err=25-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 002
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault6" | grep "phy_fault" | grep "contention_lp1_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_proto_errwc" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "idi_protocol_fault" | grep "idi_errwc"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_proto_vc0_errf_seq" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 001
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "idi_protocol_fault" | grep "idi_vc0_errf_seq"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_proto_vc1_errf_seq" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 002
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "idi_protocol_fault" | grep "idi_vc1_errf_seq"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_proto_vc2_errf_seq" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 003
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "idi_protocol_fault" | grep "idi_vc2_errf_seq"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_proto_vc3_errf_seq" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 004
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "idi_protocol_fault" | grep "idi_vc3_errf_seq"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_proto_vc0_errl_seq" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 005
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "idi_protocol_fault" | grep "idi_vc0_errl_seq"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_proto_vc1_errl_seq" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 006
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "idi_protocol_fault" | grep "idi_vc1_errl_seq"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_proto_vc2_errl_seq" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 007
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "idi_protocol_fault" | grep "idi_vc2_errl_seq"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_proto_vc3_errl_seq" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 008
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "idi_protocol_fault" | grep "idi_vc3_errl_seq"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_proto_fifo_overflow_err" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 009
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "idi_protocol_fault" | grep "idi_fifo_overflow_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_proto_errpixel" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 100
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi_errpixel"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_proto_fifo_overflow_err" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 101
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi_fifo_overflow"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_proto_errline" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 102
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi_errline"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_proto_fifo_underflow_err" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 103
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi_fifo_underflow"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_proto_trans_conflict" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 104
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi_trans_conflict"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

# elif [ "$2" = "ipi2_proto_errpixel" ]; then
# 	let err=26-$index*10
# 	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 105
# 	sleep 0.1
# 	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi2_errpixel"
# 	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	# echo Fault-Inject Result: $result
	exit $ret

# elif [ "$2" = "ipi2_proto_fifo_overflow_err" ]; then
# 	let err=26-$index*10
# 	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 106
# 	sleep 0.1
# 	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi2_fifo_overflow"
# 	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	# echo Fault-Inject Result: $result
	exit $ret

# elif [ "$2" = "ipi2_proto_errline" ]; then
# 	let err=26-$index*10
# 	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 107
# 	sleep 0.1
# 	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi2_errline"
# 	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	# echo Fault-Inject Result: $result
	exit $ret

# elif [ "$2" = "ipi2_proto_fifo_underflow_err" ]; then
# 	let err=26-$index*10
# 	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 108
# 	sleep 0.1
# 	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi2_fifo_underflow"
# 	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	# echo Fault-Inject Result: $result
	exit $ret

# elif [ "$2" = "ipi3_proto_errpixel" ]; then
# 	let err=26-$index*10
# 	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 109
# 	sleep 0.1
# 	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi3_errpixel"
# 	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	# echo Fault-Inject Result: $result
	exit $ret

# elif [ "$2" = "ipi3_proto_fifo_overflow_err" ]; then
# 	let err=26-$index*10
# 	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1010
# 	sleep 0.1
# 	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi3_fifo_overflow"
# 	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	# echo Fault-Inject Result: $result
	exit $ret

# elif [ "$2" = "ipi3_proto_errline" ]; then
# 	let err=26-$index*10
# 	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1011
# 	sleep 0.1
# 	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi3_errline"
# 	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	# echo Fault-Inject Result: $result
	exit $ret

# elif [ "$2" = "ipi3_proto_fifo_underflow_err" ]; then
# 	let err=26-$index*10
# 	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1012
# 	sleep 0.1
# 	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi3_fifo_underflow"
# 	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	# echo Fault-Inject Result: $result
	exit $ret

# elif [ "$2" = "ipi4_proto_errpixel" ]; then
# 	let err=26-$index*10
# 	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1013
# 	sleep 0.1
# 	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi4_errpixel"
# 	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	# echo Fault-Inject Result: $result
	exit $ret

# elif [ "$2" = "ipi4_proto_fifo_overflow_err" ]; then
# 	let err=26-$index*10
# 	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1014
# 	sleep 0.1
# 	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi4_fifo_overflow"
# 	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	# echo Fault-Inject Result: $result
	exit $ret

# elif [ "$2" = "ipi4_proto_errline" ]; then
# 	let err=26-$index*10
# 	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1015
# 	sleep 0.1
# 	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi4_errline"
# 	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	# echo Fault-Inject Result: $result
	exit $ret

# elif [ "$2" = "ipi4_proto_fifo_underflow_err" ]; then
# 	let err=26-$index*10
# 	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 1016
# 	sleep 0.1
# 	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "ipi_protocol_fault" | grep "ipi4_fifo_underflow"
# 	if [ "$?" -eq "0" ];then result="Successful";ret=0;else result="Failure";ret=1;fi;
	# echo Fault-Inject Result: $result
	exit $ret

elif [ "$2" = "vpg_proto_pkg_lost" ]; then
	let err=26-$index*10
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 200
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_diag_fault7" | grep "vpg_protocol_fault" | grep "vpg_pkt_lost"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_raddr_parity_err" ]; then
	let err=54-$index*13
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_idi_mem_raddr_parity" | grep "idi_mem_raddr_parity" | grep "idi_raddr_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_raddr_parity_err" ]; then
	let err=55-$index*13
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_ipi_mem_raddr_parity" | grep "ipi_mem_raddr_parity" | grep "ipi_raddr_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "idi_waddr_parity_err" ]; then
	let err=56-$index*13
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_idi_mem_waddr_parity" | grep "idi_mem_waddr_parity" | grep "idi_waddr_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "ipi_waddr_parity_err" ]; then
	let err=57-$index*13
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_ipi_mem_waddr_parity" | grep "ipi_mem_waddr_parity" | grep "ipi_waddr_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "apb_out_parity_err" ]; then
	let err=58-$index*13
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_apb_output_parity" | grep "apb_parity" | grep "apb_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "vc_parity_err" ]; then
	let err=82+$index*2
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_vc_reg_parity_error" | grep "vc_parity" | grep "vc_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "frmid_parity_err" ]; then
	let err=81+$index*2
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 000
	sleep 0.1
	dmesg | grep "mipi_csi_tx${index}_frmid_reg_parity_error" | grep "frm_id_parity" | grep "frmid_parity_err"
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "dpi2ipi_idi_dcls" ]; then
	let err=33-$index*4
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep dpi2ipi${index}_idi_dcls_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

elif [ "$2" = "dpi2ipi_ipi_dcls" ]; then
	let err=31-$index*4
	${CMD_DIR}stl_service_tool -F 1 -m $module -f 15 -c $err -s 0
	sleep 0.1
	dmesg | grep dpi2ipi${index}_ipi_dcls_error | grep $2
	if [ "$?" -eq "0" ];then echo "Fault-Inject Result: Successful";else echo "Fault-Inject Result: Failed";exit 1;fi;

	cnt=`dmesg | grep "time_1" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_1 Successful";ret=0;else echo "Fault-Inject Result: time_1 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_2" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_2 Successful";ret=0;else echo "Fault-Inject Result: time_2 Failed";exit 1;fi;

	cnt=`dmesg | grep "time_5" | grep "(15, $err," | wc -l`
	if [ $cnt -eq "1" ];then echo "Fault-Inject Result: time_5 Successful";ret=0;else echo "Fault-Inject Result: time_3 Failed";exit 1;fi;

	exit $ret

fi