#!/bin/sh

LOGDIR=/tmp

if test "$1" == "oxy_sen_4proc_manual"; then
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_4cim_isp0_pym0_1080p > $LOGDIR/CICD-1.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_4cim_isp1_pym1_1080p > $LOGDIR/CICD-2.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_4cimdma_isp0_pym0_1080p > $LOGDIR/CICD-3.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_4cimdma_isp1_pym1_1080p > $LOGDIR/CICD-4.log &
	sleep 20

	err=$(grep -nr "FAILED" $LOGDIR/CICD-*.log | wc -l)
	rm $LOGDIR/CICD-*.log
	if [[ $err -ne 0 ]];then
		echo "FAILED"
		exit 1
	else
		echo "PASS"
	fi

elif test "$1" == "oxy_sen_4proc_tdmf"; then
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_4cim_isp0_tdmf_pym0_1080p > $LOGDIR/CICD-1.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_4cim_isp1_tdmf_pym1_1080p > $LOGDIR/CICD-2.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_4cimdma_isp0_tdmf_pym0_1080p > $LOGDIR/CICD-3.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_4cimdma_isp1_tdmf_pym1_1080p > $LOGDIR/CICD-4.log &
	sleep 20

	err=$(grep -nr "FAILED" $LOGDIR/CICD-*.log | wc -l)
	rm $LOGDIR/CICD-*.log
	if [[ $err -ne 0 ]];then
		echo "FAILED"
		exit 1
	else
		echo "PASS"
	fi

elif test "$1" == "oxy_sen_4proc_tdmf_manual"; then
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_4cim_isp0_tdmf_pym0_1080p > $LOGDIR/CICD-1.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_4cim_isp1_pym1_1080p > $LOGDIR/CICD-2.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_4cimdma_isp0_tdmf_pym0_1080p > $LOGDIR/CICD-3.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_4cimdma_isp1_pym1_1080p > $LOGDIR/CICD-4.log &
	sleep 20

	err=$(grep -nr "FAILED" $LOGDIR/CICD-*.log | wc -l)
	rm $LOGDIR/CICD-*.log
	if [[ $err -ne 0 ]];then
		echo "FAILED"
		exit 1
	else
		echo "PASS"
	fi

else
	echo "invaild cmd input : $1 "
fi

exit 0

