#!/bin/sh

LOGDIR=/tmp

if test "$1" == "share_cicd_quad_sen_cimdma_isp0_pym0_1280p_one_sen_cimdma_isp1_tdmf_pym1_4k"; then
	# pipe0~4 in process0, process1~3 share pipe4's data 
	echo 1 > /sys/module/hobot_cim/parameters/vio_mp_en
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_cimdma_isp0_pym0_1280p_one_sen_cimdma_isp1_tdmf_pym1_4k > $LOGDIR/CICD-1.log &
	sleep 3
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cimdma_isp1_tdmf_pym1_4k_pipe4 > $LOGDIR/CICD-2.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cimdma_isp1_tdmf_pym1_4k_pipe4 > $LOGDIR/CICD-3.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cimdma_isp1_tdmf_pym1_4k_pipe4 > $LOGDIR/CICD-4.log &
	sleep 20
	echo 0 > /sys/module/hobot_cim/parameters/vio_mp_en

	err=$(grep -nr "FAILED" $LOGDIR/CICD-*.log | wc -l)
	rm $LOGDIR/CICD-*.log
	if [[ $err -ne 0 ]];then
		echo "FAILED"
		exit 1
	else
		echo "PASS"
	fi

elif test "$1" == "share_cicd_quad_sen_cimdma_isp0_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k"; then
	# pipe0~4 in process0, process1~3 share pipe4's data 
	echo 1 > /sys/module/hobot_cim/parameters/vio_mp_en
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_cimdma_isp0_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k > $LOGDIR/CICD-1.log &
	sleep 3
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cim_isp1_passthru_pym1_4k_pipe4 > $LOGDIR/CICD-2.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cim_isp1_passthru_pym1_4k_pipe4 > $LOGDIR/CICD-3.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cim_isp1_passthru_pym1_4k_pipe4 > $LOGDIR/CICD-4.log &
	sleep 20
	echo 0 > /sys/module/hobot_cim/parameters/vio_mp_en

	err=$(grep -nr "FAILED" $LOGDIR/CICD-*.log | wc -l)
	rm $LOGDIR/CICD-*.log
	if [[ $err -ne 0 ]];then
		echo "FAILED"
		exit 1
	else
		echo "PASS"
	fi

elif test "$1" == "share_cicd_quad_sen_cimdma_isp0_tdmf_pym0_1280p_one_sen_cimdma_isp1_tdmf_pym1_4k"; then
	# pipe0~4 in process0, process1~3 share pipe4's data 
	echo 1 > /sys/module/hobot_cim/parameters/vio_mp_en
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_cimdma_isp0_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k > $LOGDIR/CICD-1.log &
	sleep 3
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cimdma_isp1_tdmf_pym1_4k_pipe4 > $LOGDIR/CICD-2.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cimdma_isp1_tdmf_pym1_4k_pipe4 > $LOGDIR/CICD-3.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cimdma_isp1_tdmf_pym1_4k_pipe4 > $LOGDIR/CICD-4.log &
	sleep 20
	echo 0 > /sys/module/hobot_cim/parameters/vio_mp_en

	err=$(grep -nr "FAILED" $LOGDIR/CICD-*.log | wc -l)
	rm $LOGDIR/CICD-*.log
	if [[ $err -ne 0 ]];then
		echo "FAILED"
		exit 1
	else
		echo "PASS"
	fi

elif test "$1" == "share_cicd_quad_sen_cimdma_isp0_tdmf_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k"; then
	# pipe0~4 in process0, process1~3 share pipe4's data 
	echo 1 > /sys/module/hobot_cim/parameters/vio_mp_en
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_cimdma_isp0_tdmf_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k > $LOGDIR/CICD-1.log &
	sleep 3
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cim_isp1_passthru_pym1_4k_pipe4 > $LOGDIR/CICD-2.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cim_isp1_passthru_pym1_4k_pipe4 > $LOGDIR/CICD-3.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cim_isp1_passthru_pym1_4k_pipe4 > $LOGDIR/CICD-4.log &
	sleep 20
	echo 0 > /sys/module/hobot_cim/parameters/vio_mp_en

	err=$(grep -nr "FAILED" $LOGDIR/CICD-*.log | wc -l)
	rm $LOGDIR/CICD-*.log
	if [[ $err -ne 0 ]];then
		echo "FAILED"
		exit 1
	else
		echo "PASS"
	fi

elif test "$1" == "share_cicd_quad_sen_cim_isp0_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k"; then
	# pipe0~4 in process0, process1~3 share pipe4's data 
	echo 1 > /sys/module/hobot_cim/parameters/vio_mp_en
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_cim_isp0_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k > $LOGDIR/CICD-1.log &
	sleep 3
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cim_isp1_passthru_pym1_4k_pipe4 > $LOGDIR/CICD-2.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cim_isp1_passthru_pym1_4k_pipe4 > $LOGDIR/CICD-3.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cim_isp1_passthru_pym1_4k_pipe4 > $LOGDIR/CICD-4.log &
	sleep 20
	echo 0 > /sys/module/hobot_cim/parameters/vio_mp_en

	err=$(grep -nr "FAILED" $LOGDIR/CICD-*.log | wc -l)
	rm $LOGDIR/CICD-*.log
	if [[ $err -ne 0 ]];then
		echo "FAILED"
		exit 1
	else
		echo "PASS"
	fi

elif test "$1" == "share_cicd_quad_sen_cim_isp0_tdmf_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k"; then
	# pipe0~4 in process0, process1~3 share pipe4's data 
	echo 1 > /sys/module/hobot_cim/parameters/vio_mp_en
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_quad_sen_cim_isp0_tdmf_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k > $LOGDIR/CICD-1.log &
	sleep 3
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cim_isp1_passthru_pym1_4k_pipe4 > $LOGDIR/CICD-2.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cim_isp1_passthru_pym1_4k_pipe4 > $LOGDIR/CICD-3.log &
	/app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh cicd_sen_cim_isp1_passthru_pym1_4k_pipe4 > $LOGDIR/CICD-4.log &
	sleep 20
	echo 0 > /sys/module/hobot_cim/parameters/vio_mp_en

	err=$(grep -nr "FAILED" $LOGDIR/CICD-*.log | wc -l)
	rm $LOGDIR/CICD-*.log
	if [[ $err -ne 0 ]];then
		echo "FAILED"
		exit 1
	else
		echo "PASS"
	fi
elif test "$1" == "share_cicd_loop_test_sen_cim_isp0_pym0_4k_ar0820"; then
	echo 1 > /sys/module/hobot_cim/parameters/vio_mp_en
	for i in $(seq 1 10)
	do
		/app/testcase/S09_VPS/testsuite/vcs_test -m1 -v /app/testcase/S09_VPS/testsuite/cfg/cicd_a/sen_cim_isp0_pym0_4k_ar0820/vpm_config.json -p 0 -c /app/testcase/S09_VPS/testsuite/cfg/cicd_a/sen_cim_isp0_pym0_4k_ar0820/hb_j5dev.json -i 0  -P 1 -C 1000 > $LOGDIR/CICD-1.log &
		/app/testcase/S09_VPS/testsuite/vcs_test -m1 -v /app/testcase/S09_VPS/testsuite/cfg/cicd_a/sen_cim_isp0_pym0_4k_ar0820/vpm_config.json -p 0 -c /app/testcase/S09_VPS/testsuite/cfg/cicd_a/sen_cim_isp0_pym0_4k_ar0820/hb_j5dev.json -i 0  -P 1 -C 1000 > $LOGDIR/CICD-2.log &
		sleep 3
		/app/testcase/S09_VPS/testsuite/vcs_test -m1 -v /app/testcase/S09_VPS/testsuite/cfg/cicd_a/sen_cim_isp0_pym0_4k_ar0820/vpm_config.json -p 0 -c /app/testcase/S09_VPS/testsuite/cfg/cicd_a/sen_cim_isp0_pym0_4k_ar0820/hb_j5dev.json -i 0  -P 1 -C 1000 > $LOGDIR/CICD-3.log &
		/app/testcase/S09_VPS/testsuite/vcs_test -m1 -v /app/testcase/S09_VPS/testsuite/cfg/cicd_a/sen_cim_isp0_pym0_4k_ar0820/vpm_config.json -p 0 -c /app/testcase/S09_VPS/testsuite/cfg/cicd_a/sen_cim_isp0_pym0_4k_ar0820/hb_j5dev.json -i 0  -P 1 -C 1000 > $LOGDIR/CICD-4.log &
		sleep 10
		killall vcs_test
		sleep 2
	done
	echo 0 > /sys/module/hobot_cim/parameters/vio_mp_en
	err=$(grep -nr "fail" $LOGDIR/CICD-*.log | wc -l)
	rm $LOGDIR/CICD-*.log
	if [[ $err -ne 0 ]];then
		echo "FAILED"
		exit 1
	else
		echo "PASS"
	fi
elif test "$1" == "share_cicd_loop_test_quad_sen_cim_isp0_tdmf_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k"; then
	echo 1 > /sys/module/hobot_cim/parameters/vio_mp_en
	for i in $(seq 1 10)
	do
		/app/testcase/S09_VPS/testsuite/vcs_test -m 2 -v /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cim_isp0_tdmf_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/vpm_config.json -M31 -c /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cim_isp0_tdmf_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/hb_j5dev.json -i 0 -P 1 -C 1000 > $LOGDIR/CICD-1.log &
		sleep 3
		/app/testcase/S09_VPS/testsuite/vcs_test -m 2 -v /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cim_isp0_tdmf_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/vpm_config.json -M16 -c /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cim_isp0_tdmf_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/hb_j5dev.json -i 0 -P 1 -C 1000 > $LOGDIR/CICD-2.log &
		/app/testcase/S09_VPS/testsuite/vcs_test -m 2 -v /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cim_isp0_tdmf_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/vpm_config.json -M16 -c /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cim_isp0_tdmf_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/hb_j5dev.json -i 0 -P 1 -C 1000 > $LOGDIR/CICD-3.log &
		/app/testcase/S09_VPS/testsuite/vcs_test -m 2 -v /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cim_isp0_tdmf_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/vpm_config.json -M16 -c /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cim_isp0_tdmf_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/hb_j5dev.json -i 0 -P 1 -C 1000 > $LOGDIR/CICD-4.log &
		sleep 10
		killall vcs_test
		sleep 2
	done
	echo 0 > /sys/module/hobot_cim/parameters/vio_mp_en
	err=$(grep -nr "fail" $LOGDIR/CICD-*.log | wc -l)
	rm $LOGDIR/CICD-*.log
	if [[ $err -ne 0 ]];then
		echo "FAILED"
		exit 1
	else
		echo "PASS"
	fi
elif test "$1" == "share_cicd_loop_test_quad_sen_cimdma_isp0_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k"; then
	echo 1 > /sys/module/hobot_cim/parameters/vio_mp_en
	for i in $(seq 1 10)
	do
		/app/testcase/S09_VPS/testsuite/vcs_test -m 2 -v /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cimdma_isp0_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/vpm_config.json -M31 -c /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cimdma_isp0_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/hb_j5dev.json -i 0 -P 1 -C 1000 > $LOGDIR/CICD-1.log &
		sleep 3
		/app/testcase/S09_VPS/testsuite/vcs_test -m 2 -v /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cimdma_isp0_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/vpm_config.json -M16 -c /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cimdma_isp0_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/hb_j5dev.json -i 0 -P 1 -C 1000 > $LOGDIR/CICD-2.log &
		/app/testcase/S09_VPS/testsuite/vcs_test -m 2 -v /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cimdma_isp0_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/vpm_config.json -M16 -c /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cimdma_isp0_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/hb_j5dev.json -i 0 -P 1 -C 1000 > $LOGDIR/CICD-3.log &
		/app/testcase/S09_VPS/testsuite/vcs_test -m 2 -v /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cimdma_isp0_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/vpm_config.json -M16 -c /app/testcase/S09_VPS/testsuite/cfg/cicd_a/quad_sen_cimdma_isp0_pym0_1280p_one_sen_cim_isp1_passthru_pym1_4k/hb_j5dev.json -i 0 -P 1 -C 1000 > $LOGDIR/CICD-4.log &
		sleep 10
		killall vcs_test
		sleep 2
	done
	echo 0 > /sys/module/hobot_cim/parameters/vio_mp_en
	err=$(grep -nr "fail" $LOGDIR/CICD-*.log | wc -l)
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

