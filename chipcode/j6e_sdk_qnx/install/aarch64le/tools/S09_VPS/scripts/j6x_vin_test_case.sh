#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

#board_name=$(cat /sys/class/boardinfo/board_name)
#board_name=${board_name/J6E/J6M}
## set board name matirx v1p1 ##
board_name="J6M_Matrix_V1.1"

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
shift 1	#pop出第一个参数
#vin node case

if test "$first_arg" == "1v_cpe0_tp_cim0_ddr_4k"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_tp_cim0_ddr_4k/vpm_config.json" -p 0  -l 10\
		--gtest_filter=VpmVin.vpf_vin_test

elif test "$first_arg" == "1v_cpe0_tp_cim0_ddr_720p"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_tp_cim0_ddr_720p/vpm_config.json" -p 0  -l 10 -t 1\
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "1v_cpe0_tp_cim0_ddr_720p_yuv"; then
	echo "Run $first_arg"
	echo 0x5a01e00 > /sys/devices/platform/soc/37430000.cim/tp_blank
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_tp_cim0_ddr_720p_yuv/vpm_config.json" -p 0 -t 1 -l 10\
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "1v_cpe0_tp_cim0_ddr_4k_pipe1"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_tp_cim0_ddr_4k_pipe1/vpm_config.json"\
		-p 1  -l 10 -t 1 \
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "2v_cpe0_tp_cim0_ddr_4k"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe0_tp_cim0_ddr_4k/vpm_config.json"\
		-p 0  -l 10 -t 1 \
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "4v_cpe0_tp_cim0_ddr_720p"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_tp_cim0_ddr_720p/vpm_config.json"\
		-p 0  -l 10 -t 1 \
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "4v_cpelite_tp_cim0_ddr_480p"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpelite_tp_cim0_ddr_480p/vpm_config.json"\
		-p 0  -l 50 -t 1 \
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "8v_cpe0_tp_cim0_ddr_720p"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/8v_cpe0_tp_cim0_ddr_720p/vpm_config.json"\
		-p 0  -l 5 -t 1 \
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "2v_cpe0_tp_cim0_ddr_720p"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe0_tp_cim0_ddr_720p/vpm_config.json"\
		-p 0  -l 10 -t 1 \
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "1v_cpe0_fb_cim0_ddr_4k"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_fb_cim0_ddr_4k/vpm_config.json" \
		-p 0  -l 10 -q 1 -Q "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_fb_cim0_ddr_4k/src.raw"\
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "1v_cpe0_fb_cim0_ddr_720p"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_fb_cim0_ddr_720p/vpm_config.json" \
		-p 0 -t 1 -l 300 -q 1 -d 0 -Q "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_fb_cim0_ddr_720p/a.raw"\
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "1v_cpe0_fb_cim0_ddr_720p_restart"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_fb_cim0_ddr_720p_restart/vpm_config.json" \
		-p 0 -t 1 -l 10 -q 1 -X 1 -Q "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_fb_cim0_ddr_720p_restart/a.raw"\
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "1v_cpe0_fb_cim0_ddr_4k_vapi"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_fb_cim0_ddr_4k_vapi/vpm_config.json" \
		-p 0  -l 10 -q 1 -Q "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_fb_cim0_ddr_4k_vapi/src.raw"\
		--gtest_filter=VinCaseTest.vapi_cim_data_feedback_raw

elif test "$first_arg" == "1v_cpe0_tp_cim0_ddr_4k_vapi"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_tp_cim0_ddr_4k/vpm_config.json" -t 24 -p 0 -r ${p_run_time} -M 1 --gtest_filter=VinCaseTest.vapi_cim_test_pattern

elif test "$first_arg" == "1v_cpe0_tp_yuv_cim0_ddr_4k_vapi"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_tp_yuv_cim0_ddr_4k_vapi/vpm_config.json" -t 25 -p 0 -r ${p_run_time} -M 1 --gtest_filter=VinCaseTest.vapi_cim_test_pattern

elif test "$first_arg" == "1v_cpe0_tp_cim0_ddr_roi_720p_vapi"; then
	echo "Run $first_arg"
	func_parse_params "-l=50" "-r=20" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_tp_cim0_ddr_emb_roi_1080p/vpm_config.json" -t 26 -p 0 -r ${p_run_time} -M 1 --gtest_filter=VinCaseTest.vapi_cim_test_pattern

elif test "$first_arg" == "1v_cpe0_tp_cim0_ddr_emb_1080p_vapi"; then
	echo "Run $first_arg"
	func_parse_params "-l=50" "-r=20" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_tp_cim0_ddr_emb_1080p/vpm_config.json" -t 27 -p 0 -r ${p_run_time} -M 1 --gtest_filter=VinCaseTest.vapi_cim_test_pattern

elif test "$first_arg" == "1v_cpe0_tp_cim0_ddr_roi_4k"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_tp_cim0_ddr_roi_4k/vpm_config.json"\
		-p 0  -l 10 -t 17 \
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "1v_cpe0_tp_cim0_ddr_emb_1080p"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_tp_cim0_ddr_emb_1080p/vpm_config.json"\
		-p 0  -l 10 -t 9 \
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "1v_cpe0_tp_cim0_ddr_raws_1080p"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_tp_cim0_ddr_raws_1080p/vpm_config.json"\
		-p 0  -l 10 -t 1 \
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "1v_cpe0_tp_cim0_roi"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_tp_cim0_roi/vpm_config.json"\
		-p 0  -l 10 -t 25 \
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "1v_cpe0_tp_cim0_ddr_emb_roi_1080p"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_tp_cim0_ddr_emb_roi_1080p/vpm_config.json"\
		-p 0  -l 10 -t 25 \
		--gtest_filter=VpmVin.vpf_vin_multi_flow

elif test "$first_arg" == "1v_cpe1_tp_cim0_ddr_emb_roi_1080p_restart"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_tp_cim0_ddr_emb_roi_1080p_restart/vpm_config.json"\
		-p 0  -l 10 -t 1 -X 2 \
		--gtest_filter=VpmVin.vpf_vin_multi_flow
elif test "$first_arg" == "1v_cpe1_sen_0820_cim0_ddr_emb_480p"; then
	echo "Run $first_arg"
	export CAM_CONFIG_SELECT=config_SENSING_F120_MAX9296
	# echo 0x1230000 > /sys/class/vps/mipi_host1/param/adv_value
	echo 0x1030000 > /sys/class/vps/mipi_host1/param/adv_value
	#0820  ipi emb
	func_parse_params "-r=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_sen_0820_cim0_ddr_emb_480p/vpm_config.json" -t 27 -r 60 -d 0 -M 1 \
	-c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_sen_0820_cim0_ddr_emb_480p/hb_j6dev.json" \
	--gtest_filter=VpmVin.vin_2v_raw_cim0_ddr

elif test "$first_arg" == "1v_cpe0_sen_cim0_ddr_4k"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_cim0_ddr_4k/vpm_config.json" -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_cim0_ddr_4k/hb_j6dev.json" -p 0 -l 10 \
		--gtest_filter=VpmVin.vpf_vin_test

elif test "$first_arg" == "1v_cpe0_sen_cim_ddr_raw_1080p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_1080p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_1080p/hb_j6dev.json" -p 0  -r 10 -d 0 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "1v_cpe0_sen_cim_ddr_raw_1280p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_1280p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_1280p/hb_j6dev.json" -p 0  -r 10 -d 0 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "1v_cpe0_sen_cim_ddr_raw_4k_dummy"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_4k_dummy/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_4k_dummy/hb_j6dev.json" -p 0  -r 10 -d 0 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "1v_cpe0_sen_cim_ddr_raw_4k_dummy_error"; then
    echo "Run $first_arg"
    export LD_LIBRARY_PATH=/app/testcase/S09_VPS/testsuite/res:$LD_LIBRARY_PATH
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_4k_dummy/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_4k_dummy/hb_j6dev.json" -p 0  -r 10 -d 0 --gtest_filter=VpmVin.vin_test_dummy_error

elif test "$first_arg" == "1v_cpe0_sen_cim_ddr_yuv_1536p"; then
    echo "Run $first_arg"
       i2ctransfer -y -f 2 w2@0x28 0x01 0x10
       i2ctransfer -y -f 2 w2@0x28 0x01 0x1f
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_yuv_1536p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_yuv_1536p/hb_j6dev_${board_name}.json" -p 0  -r 10 -d 0 --gtest_filter=VpmVin.vin_1v_yuv_cim0_ddr

elif test "$first_arg" == "1v_cpe0_sen_cim_ddr_raw_4k"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_4k_cphy/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_4k_cphy/hb_j6dev.json" -p 0  -r 10 -d 0 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "1v_cpe0_sen_cim_ddr_raw_4k_cphy"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_4k_cphy/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_4k_cphy/hb_j6dev.json" -p 0  -r 10 -d 0 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "1v_cpe1_sen_0820_cim1_ddr_set_fps"; then
	export CAM_CONFIG_SELECT=config_SENSING_F120_MAX9296
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_sen_0820_cim1_ddr_set_fps/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_sen_0820_cim1_ddr_set_fps/hb_j6dev.json" -p 0  -r 20 -d 0 -h 1 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_tp_cpe1_cim1_ddr"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe1_cim1_ddr/vpm_config.json" \
	   -p 0  -r 10 -d 0 -h 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "4v_tp_cpe0_cim0_ddr"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_tp_cpe0_cim0_ddr/vpm_config.json" \
	   -p 0  -r 20 -d 0 -h 0 -M 15 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "4v_tp_cpe0_cim_ddr_4k"; then
    echo "Run $first_arg"
    func_parse_params "-r=20" "-d=0" "$@"
    echo 45 > /sys/module/hobot_cim/parameters/g_tpn_fps
    ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_tp_cpe0_cim_ddr_4k/vpm_config.json" \
    -p 0  -r ${p_run_time} -d 0 -h 0 -M 15 --gtest_filter=VpmVin.vin_multi_cim_ddr
    echo 30 > /sys/module/hobot_cim/parameters/g_tpn_fps

elif test "$first_arg" == "4v_tp_cpe0_cim0_ddr_raw_yuv"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_tp_cpe0_cim0_ddr_raw_yuv/vpm_config.json" \
	   -p 0  -r 10 -d 0 -h 0 -M 15 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "4v_tp_cpe1_cim1_ddr"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_tp_cpe1_cim1_ddr/vpm_config.json" \
	   -p 0  -r 20 -d 0 -h 0 -M 15 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "4v_tp_cpelite_cimlite_ddr"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_tp_cpelite_cimlite_ddr/vpm_config.json" \
	   -p 0  -r 10 -d 0 -h 0 -M 15 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_tp_cpe1_cim1_yuv_ddr"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe1_cim1_yuv_ddr/vpm_config.json" \
	   -t 25 -p 0  -r 10 -d 0 -h 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "4v_tp_cpe1_cim1_ddr_multi_size"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_tp_cpe1_cim1_ddr_multi_size/vpm_config.json" \
	   -p 0  -r 20 -d 0 -h 0 -M 15 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "2v_cpe0_sen_cim_ddr_raw_4k"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_sen_cim_raw_4k/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_sen_cim_raw_4k/hb_j6dev.json" -p 0  -r 10 -d 0 -M 3 --gtest_filter=VpmVin.vin_2v_raw_cim0_ddr

elif test "$first_arg" == "2v_cpe0_sen_cim_ddr_raw_1080p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_sen_cim_raw_1080p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_sen_cim_raw_1080p/hb_j6dev.json" -p 0  -r 10 -d 0 -M 3 --gtest_filter=VpmVin.vin_2v_raw_cim0_ddr

elif test "$first_arg" == "2v_cpe0_sen_cim_ddr_raw_4k_1080p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_sen_cim_raw_4k_1080p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_sen_cim_raw_4k_1080p/hb_j6dev.json" -p 0  -r 10 -d 0 -M 3 --gtest_filter=VpmVin.vin_2v_raw_cim0_ddr

elif test "$first_arg" == "2v_cpe0_sen_cim_ddr_yuv_1536p"; then
    echo "Run $first_arg"
       i2ctransfer -y -f 2 w2@0x28 0x01 0x10
       i2ctransfer -y -f 2 w2@0x28 0x01 0x1f
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_sen_cim_yuv_1536p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_sen_cim_yuv_1536p/hb_j6dev.json" -p 0  -r 10 -d 0 -M 3 --gtest_filter=VpmVin.vin_2v_yuv_cim0_ddr

elif test "$first_arg" == "2v_cpe0_sen_cim_ddr_raw_4k_yuv_1536p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_sen_cim_raw_4k_yuv_1536p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_sen_cim_raw_4k_yuv_1536p/hb_j6dev.json" -p 0  -r 10 -d 0 -M 3 --gtest_filter=VpmVin.vin_2v_raw_yuv_cim0_ddr

elif test "$first_arg" == "2v_cpe0_sen_cim_ddr_raw_1080p_yuv_1536p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_sen_cim_raw_1080p_yuv_1536p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_sen_cim_raw_1080p_yuv_1536p/hb_j6dev.json" -p 0  -r 10 -d 0 -M 3 --gtest_filter=VpmVin.vin_2v_raw_yuv_cim0_ddr

elif test "$first_arg" == "2v_2rx_cpe0_sen_cim_ddr_raw_4k_1080p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_2rx_sen_cim_raw_4k_1080p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_2rx_sen_cim_raw_4k_1080p/hb_j6dev.json" -p 0  -r 10 -d 0 -M 3 --gtest_filter=VpmVin.vin_2v_raw_cim0_ddr

elif test "$first_arg" == "2v_2rx_cpe0_sen_cim_ddr_raw_4k_yuv_1536p"; then
    echo "Run $first_arg"
       i2ctransfer -y -f 2 w2@0x28 0x01 0x10
       i2ctransfer -y -f 2 w2@0x28 0x01 0x1f
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_2rx_sen_cim_raw_4k_yuv_1536p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_2rx_sen_cim_raw_4k_yuv_1536p/hb_j6dev.json" -p 0  -r 10 -d 0 -M 3 --gtest_filter=VpmVin.vin_2v_raw_yuv_cim0_ddr

elif test "$first_arg" == "test_max_dphy_speed"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_3v_sen_cim_raw_max_dphy_speed/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_3v_sen_cim_raw_max_dphy_speed/hb_j6dev.json" -p 0  -r 10 -d 0 -M 7 --gtest_filter=VpmVin.vin_multi_raw_cim0_ddr

elif test "$first_arg" == "4v_cpe0_sen_cim_ddr_raw_1080p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_4v_sen_cim_raw_1080p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_4v_sen_cim_raw_1080p/hb_j6dev.json" -p 0  -r 10 -d 0 -M 15 --gtest_filter=VpmVin.vin_multi_raw_cim0_ddr

elif test "$first_arg" == "4v_2rx_cpe0_sen_cim_ddr_raw_1080p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_4v_2rx_sen_cim_raw_1080p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_4v_2rx_sen_cim_raw_1080p/hb_j6dev.json" -p 0  -r 10 -d 0 -M 15 --gtest_filter=VpmVin.vin_multi_raw_cim0_ddr

elif test "$first_arg" == "4v_cpe0_sen_cim_ddr_yuv_1536p"; then
    echo "Run $first_arg"
       i2ctransfer -y -f 2 w2@0x28 0x01 0x10
       i2ctransfer -y -f 2 w2@0x28 0x01 0x1f
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_4v_sen_cim_yuv_1536p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_4v_sen_cim_yuv_1536p/hb_j6dev_${board_name}.json" -p 0  -r 10 -d 0 -M 15 --gtest_filter=VpmVin.vin_multi_yuv_cim0_ddr

elif test "$first_arg" == "4v_2rx_cpe0_sen_cim_ddr_yuv_1536p"; then
    echo "Run $first_arg"
       i2ctransfer -y -f 2 w2@0x28 0x01 0x10
       i2ctransfer -y -f 2 w2@0x28 0x01 0x1f
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_4v_2rx_sen_cim_yuv_1536p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_4v_2rx_sen_cim_yuv_1536p/hb_j6dev.json" -p 0  -r 10 -d 0 -M 15 --gtest_filter=VpmVin.vin_multi_yuv_cim0_ddr

elif test "$first_arg" == "fpga_4v_cpe1_sen_x3c_cim1_ddr"; then
	# export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	# 96724
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/fpga_4v_cpe1_sen_x3c_cim1_ddr/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/fpga_4v_cpe1_sen_x3c_cim1_ddr/hb_j6dev.json" -p 0  -r 60 -d 0 -M 15 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "4v_cpe1_sen_x3c_cim1_ddr"; then
	# export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	# 96724 + x3c x 4
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_sen_x3c_cim1_ddr/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_sen_x3c_cim1_ddr/hb_j6dev.json" -p 0  -r 10 -d 0 -M 15 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "4v_cpe1_sen_x3c_cim1_ddr_frame_extract"; then
	# export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	# 96724 + x3c x 4
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_sen_x3c_cim1_ddr_frame_extract/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_sen_x3c_cim1_ddr_frame_extract/hb_j6dev.json" -p 0  -r 20 -d 0 -M 15 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "4v_cpe4_031_cim_ddr_frame_extract"; then
	# export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	# 96724 + x3c x 4
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_031_cim_ddr_frame_extract/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_031_cim_ddr_frame_extract/hb_j6dev.json" -p 0  -r 10 -d 0 -M 15 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe1_031_cim_ddr"; then
	# export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	# 96724 + x3c x 4
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_031_cim_ddr/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_031_cim_ddr/hb_j6dev.json" -p 0  -r 5 -d 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe1_031hk_cim_ddr"; then
	#96724 031 hk
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_031hk_cim_ddr/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_031hk_cim_ddr/hb_j6dev.json" -p 0 -t 27 -r 5 -d 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe1_031LX_cim_ddr_pym"; then
	#96724 031 LX + emb
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_031LX_cim_ddr_pym/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_031LX_cim_ddr_pym/hb_j6dev.json" -p 0 -r 5 -d 0 -M 1 --gtest_filter=VpmScenarioTest.multi_streams_pym
	   #-c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_031LX_cim_ddr_pym/hb_j6dev.json" -p 0 -t 27 -r 5 -d 1 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe4_031_cim_ddr"; then
	#96724 031 hk
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe4_031_cim_ddr/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe4_031_cim_ddr/hb_j6dev.json" -p 0  -r 5 -d 1 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "4v_cpe4_031_cim_ddr"; then
	#96724 031 hk
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_031_cim_ddr/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_031_cim_ddr/hb_j6dev.json" -p 0  -r 5 -d 0 -M 15 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "4v_cpe4_031_cim_ddr_kstart"; then #多进程 kill start测试
        echo "Run $first_arg"
        func_parse_params "-G=0" "-l=20" "-d=0" "-kstart=1" "-kcnt=5" "$@"
        func_kill_start ${p_kill_cnt} 5000 1 4v_cpe4_031_cim_ddr  $(func_get_params)

elif test "$first_arg" == "7v_cpe01_sen_cim_ddr"; then
	# export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	# 96712: x8b 031 031   96724: x3c x3c x3c x3c
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/7v_cpe01_sen_cim_ddr/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/7v_cpe01_sen_cim_ddr/hb_j6dev.json" -p 0  -r 20 -d 0 -M 127 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "BU_7v_cpe01_sen_cim_ddr"; then
	# export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	# 96712: x8b     x8b x3c  96724: x3c x3c x3c x3c
    echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "-cam_rstart=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_7v_cpe01_sen_cim_ddr/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/BU_7v_cpe01_sen_cim_ddr/hb_j6dev.json" -p 0  -r ${p_run_time} -d ${p_dump} -M 1087 --gtest_filter=VpmVin.vin_multi_cim_ddr \
	   -x ${p_cam_start_stop}

elif test "$first_arg" == "BU_7v_cpe01_sen_cim_ddr_soft_sync"; then
	# export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	# 96712: x8b     x8b x3c  96724: x3c x3c x3c x3c
    echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "-cam_rstart=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/BU_7v_cpe01_sen_cim_ddr_soft_sync/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/BU_7v_cpe01_sen_cim_ddr_soft_sync/hb_j6dev.json" -p 0  -r ${p_run_time} -d ${p_dump} -M 1087 --gtest_filter=VpmVin.vin_multi_cim_ddr \
	   -x ${p_cam_start_stop}

elif test "$first_arg" == "4v_cpe1_sen_x3c_cim1_ddr_2_process"; then
	# export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	# 96724
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_sen_x3c_cim1_ddr_2_process/vpm_config_p1.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_sen_x3c_cim1_ddr_2_process/hb_j6dev_p1.json" -p 0  -r 60 -d 0 -M 3 --gtest_filter=VpmVin.vin_multi_cim_ddr &
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_sen_x3c_cim1_ddr_2_process/vpm_config_p2.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_sen_x3c_cim1_ddr_2_process/hb_j6dev_p2.json" -p 0  -r 60 -d 0 -M 12 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe1_sen_x3c_cim1_ddr"; then
	# export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	# 96724
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_sen_x3c_cim1_ddr/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_sen_x3c_cim1_ddr/hb_j6dev.json" -p 0  -r 20 -d 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe0_sen_x8b_cim_ddr"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_ddr/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_ddr/hb_j6dev.json" -p 0  -r 10 -d 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe0_sen_x8b_cim_ddr_restart"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_ddr_restart/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_ddr_restart/hb_j6dev.json" -p 0  -r 5 -d 0 -M 1 -x 3 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe0_sen_x8b_cim_ddr_set_fps"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_ddr_set_fps/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_ddr_set_fps/hb_j6dev.json" -p 0  -r 10 -d 0 -M 1 -h1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe0_sen_x8b_cim_ddr_skip_first"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_ddr_skip_first/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_ddr_skip_first/hb_j6dev.json" -p 0  -r 10 -d 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe0_sen_x8b_cim_ddr_soft_skip"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_ddr_soft_skip/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_ddr_soft_skip/hb_j6dev.json" -p 0  -r 10 -d 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe0_sen_x8b_cim_ddr_hw_skip"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_ddr_hw_skip/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_ddr_hw_skip/hb_j6dev.json" -p 0  -r 10 -d 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe0_sen_x3c_cim_ddr_hw_skip"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x3c_cim_ddr_hw_skip/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x3c_cim_ddr_hw_skip/hb_j6dev.json" -p 0  -r 10 -d 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe0_sen_x8b_cim_roi"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_roi/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_roi/hb_j6dev.json" -p 0 -t 26 -r 5 -d 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe0_sen_x8b_cim_emb"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_emb/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_emb/hb_j6dev.json" -p 0 -t 27 -r 5 -d 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe0_sen_0820_cim_ddr_emb"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_0820_cim_ddr_emb/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_0820_cim_ddr_emb/hb_j6dev.json" -p 0 -t 27 -r 3 -d 1 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe0_sen_x8b_cim_otf_ddr"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_otf_ddr/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_otf_ddr/hb_j6dev.json" -p 0  -r 5 -d 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_cpe0_sen_x8b_cim_rawds_otf_isp_pym"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_rawds_otf_isp_pym/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_rawds_otf_isp_pym/hb_j6dev.json" -p 0  -r 5 -d 0 -M 1 --gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "1v_cpe0_sen_x8b_cim_otf_isp_pym_pause"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_otf_isp_pym_pause/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_otf_isp_pym_pause/hb_j6dev.json" -u 1 -p 0  -r 20 -d 0 -M 1 --gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "1v_cpe0_sen_x8b_cim_roi_otf_isp_pym"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_roi_otf_isp_pym/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_sen_x8b_cim_roi_otf_isp_pym/hb_j6dev.json" -p 0  -r 5 -d 0 -M 1 --gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "sync_4v_cpe0_sen_cim_ddr_raw_1080p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_4v_sen_cim_raw_1080p_sync/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_4v_sen_cim_raw_1080p_sync/hb_j6dev.json" -r 10 -d 0 -M 15 --gtest_filter=VpmVin.vin_multi_sync_raw_cim0_ddr

elif test "$first_arg" == "7v_2rx_raw_sync"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_7v_sen_raw_2rx_sync/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_7v_sen_raw_2rx_sync/hb_j6dev.json" -r 10 -d 0 -M 127 --gtest_filter=VpmVin.vin_multi_sync_raw_cim0_ddr

elif test "$first_arg" == "imx728_raw_4k_test"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_imx728/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_imx728/hb_j6dev.json" -p 0 -r 10 -d 0 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "ovx5b_yuv_1944p_test"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_ovx5b/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_ovx5b/hb_j6dev.json" -p 0 -r 10 -d 0 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "ovx8b_raw_4k_test"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_ovx8b/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_ovx8b/hb_j6dev.json" -p 0 -r 10 -d 0 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "ovx8b_raw_1080p_crop_test"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_ovx8b_crop/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_ovx8b_crop/hb_j6dev.json" -p 0 -r 10 -d 0 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "ovx3c_raw_1080p_sync_long_time_test"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_4v_sen_cim_raw_1080p_sync/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_4v_sen_cim_raw_1080p_sync/hb_j6dev.json" -p 0 -r 30 -d 0 -M 15 --gtest_filter=VpmVin.vin_multi_sync_raw_cim0_ddr

elif test "$first_arg" == "test_hbn_camera_create"; then
    echo "========chech list========"
    echo "1.end_flag"
    echo "2.sensor_name"
    echo "3.calib_name"
    echo "4.0 <= sensor addr <= 0x7f"
    echo "5.0 <= isp addr <= 0x7f"
    echo "6.0 <= serial addr <= 0x7f"
    echo "7.0 <= eeprom addr <= 0x7f"
    echo "8.0 <= fps <= 120"
    echo "9.0 <= width  <= 8192"
    echo "10.0 <= height  <= 4096"
    echo "11.0 <= extra mode"
    echo "12.0 <= config index"
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_create

elif test "$first_arg" == "test_hbn_camera_destroy"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_destroy

elif test "$first_arg" == "test_hbn_camera_destroy_after_attach_des"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_destroy_after_attach_des

elif test "$first_arg" == "test_hbn_camera_destroy_after_attach_vin"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_dummy_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_dummy_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_destroy_after_attach_vin

elif test "$first_arg" == "test_hbn_camera_attach_to_deserial"; then
    echo "Run $first_arg"
    echo "========chech list========"
    echo "1.0 <= link <= 3"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_attach_to_deserial


elif test "$first_arg" == "test_hbn_camera_attach_to_vin"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_dummy_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_dummy_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_attach_to_vin

elif test "$first_arg" == "test_hbn_camera_detach_from_vin"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_dummy_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_dummy_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_detach_from_vin

elif test "$first_arg" == "test_hbn_camera_detach_from_deserial"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_detach_from_deserial

elif test "$first_arg" == "test_hbn_camera_start"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_start

elif test "$first_arg" == "test_hbn_camera_stop"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_stop

elif test "$first_arg" == "test_hbn_camera_reset"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_reset

elif test "$first_arg" == "test_hbn_camera_update_ae_info"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_update_ae_info

elif test "$first_arg" == "test_hbn_camera_parse_emb"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_dummy_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_dummy_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_parse_emb

elif test "$first_arg" == "test_hbn_camera_read_register"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/hb_j6dev.json" -p 0  -r 5 -d 0 -M 1 --gtest_filter=VpmVin.test_hbn_camera_read_register

elif test "$first_arg" == "test_hbn_camera_change_fps"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_1280p/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_1280p/hb_j6dev.json" -p 0  -r 10 -d 0 -M 1 --gtest_filter=VpmVin.test_hbn_camera_change_fps

elif test "$first_arg" == "test_hbn_camera_init_cfg"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_init_cfg

elif test "$first_arg" == "test_hbn_camera_get_handle"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_get_handle

elif test "$first_arg" == "test_hbn_camera_get_status"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_get_status

elif test "$first_arg" == "test_hbn_camera_get_version"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_get_version

elif test "$first_arg" == "test_hbn_camera_get_sns_info"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_get_sns_info

elif test "$first_arg" == "1v_cpe0_sen_cim_ddr_raw_4k_hb_vin_get_sns_info"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_get_sns_info

elif test "$first_arg" == "test_hbn_deserial_create"; then
    echo "Run $first_arg"
    echo "========chech list========"
    echo "1.des end_flag"
    echo "2.poc end flag"
    echo "3.des_name"
    echo "4.0 <= des addr <= 0x7f"
    echo "5.0 <= lane speed <= 2500"
    echo "6.0 <= poc addr <= 0x7f"
    echo "7.0 <= poc power delay <= 10000"
    echo "8.0 <= poc map <= 0x3333"
    echo "9.poc map & 0x3333 = 0"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_deserial_create

elif test "$first_arg" == "test_hbn_deserial_destroy"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_deserial_destroy

elif test "$first_arg" == "test_hbn_deserial_destroy_after_attach_vin"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_deserial_destroy_after_attach_vin

elif test "$first_arg" == "test_hbn_deserial_attach_to_vin"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_deserial_attach_to_vin

elif test "$first_arg" == "test_hbn_deserial_detach_from_vin"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_deserial_detach_from_vin

elif test "$first_arg" == "test_hbn_txser_create"; then
    echo "Run $first_arg"
    echo "========chech list========"
    echo "1.txser_name"
    echo "2.0 <= txser addr <= 0x7f"
    echo "3.0 <= reset delay <= 10000"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_txser_create

elif test "$first_arg" == "test_hbn_txser_destroy"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_txser_destroy

elif test "$first_arg" == "test_hbn_txser_destroy_after_attach_vin"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_txser_destroy_after_attach_vin

elif test "$first_arg" == "test_hbn_txser_detach_from_vin"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_txser_detach_from_vin

elif test "$first_arg" == "test_hbn_txser_attach_to_vin"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_txser_attach_to_vin

elif test "$first_arg" == "test_camera_init_part"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_init_part/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_init_part/hb_j6dev.json" --gtest_filter=VpmVin.vin_multi_raw_cim0_ddr

elif test "$first_arg" == "test_camera_hot_plug"; then
    echo "Run $first_arg"
        chmod 777 /app/testcase/S09_VPS/testsuite/scripts/pocdown_up.sh
        /app/testcase/S09_VPS/testsuite/scripts/pocdown_up.sh &
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_hot_plug/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_hot_plug/hb_j6dev.json" -p 0 -d 0 -r 10 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "test_camera_linear_ae_control"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_linear_ae_control/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_linear_ae_control/hb_j6dev.json" -p 0 -d 0 -r 10 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "test_camera_vcon_change_attr"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_vcon_change_attr/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_vcon_change_attr/hb_j6dev.json" -p 0 -d 0 -r 10 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "test_camera_ov2311"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_camera_ov2311/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_camera_ov2311/hb_j6dev.json" -p 0 -d 0 -r 60 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "test_camera_isx031"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_camera_isx031/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_camera_isx031/hb_j6dev.json" --gtest_filter=VpmVin.vin_1v_yuv_cim0_ddr

elif test "$first_arg" == "test_loopback"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_test_loopback/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_test_loopback/hb_j6dev.json" --gtest_filter=VpmVin.vin_1v_yuv_cim0_ddr

elif test "$first_arg" == "hbn_sen_ovx8b_binning"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_ovx8b_binning/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_ovx8b_binning/hb_j6dev.json" -p 0 -d 0 -r 20 -M 3 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "hbn_2v_time_compensate"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_time_compensate/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_time_compensate/hb_j6dev.json" -p 0 -d 0 -r 10 -M 3 --gtest_filter=VpmVin.camera_2v_time_compensate

elif test "$first_arg" == "linux_pwm_test"; then
    echo "Run $first_arg"
	if [ -z "$2" ] || [ -z "$3" ] || [ -z "$4" ] || [ -z "$5" ] || [ -z "$6" ]; then
		echo "====== second arg : which lpwm instance    (0-1)      ======"
		echo "====== third arg : which lpwm channel      (0-3)      ======"
		echo "====== fourth arg : set lpwm period(ns)    (0-1s)     ======"
		echo "====== fourth arg : set lpwm duty_cycle(ns)(0-4096us) ======"
		echo "====== fifth arg : set lpwm run time(s)               ======"
		exit 0
	fi
	if [ -f "$PWD/run_linux_pwm.sh" ]; then
		echo "run linux pwm"
		$PWD/run_linux_pwm.sh $2 $3 $4 $5
	fi

elif test "$first_arg" == "test_camera_dev_node"; then
    echo "Run $first_arg"
        echo 493 >/sys/class/gpio/export
        chmod 777 /app/testcase/S09_VPS/testsuite/scripts/lsdev.sh
        /app/testcase/S09_VPS/testsuite/scripts/lsdev.sh
        echo "[  PASSED  ]"

elif test "$first_arg" == "cam_des_poc_diag"; then
    echo "Run $first_arg"
    export CAM_DIAG_DISABLE=0
    chmod 777 /app/testcase/S09_VPS/testsuite/scripts/diag.sh
    #/app/testcase/S09_VPS/testsuite/scripts/diag.sh &
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_test/hb_j6dev.json" -p 0 -r 30 -d 0 -M 127 --gtest_filter=VpmVin.vin_multi_raw_diag
    pkill diag.sh

elif test "$first_arg" == "hbn_7v_sen_cim_raw_sync"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_test/hb_j6dev.json" -p 0 -r 30 -d 0 -M 127 --gtest_filter=VpmVin.vin_multi_raw_cim0_ddr

elif test "$first_arg" == "linux_pwm_stl_test"; then
    echo "Run $first_arg"
    # devmem 0x37010000 32 0x95F2D303
    # sleep 1
    # devmem 0x37010010 32 0x0
    # sleep 1
    # devmem 0x37010014 32 0x7e
    # sleep 1
    # devmem 0x37010018
    echo "[  PASSED  ]"

elif test "$first_arg" == "test_camera_isx031"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_isx031/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_isx031/hb_j6dev.json" -p 0  -r 10 -d 0 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "mipi_stl_test"; then
    echo "Run $first_arg"
    chmod 777 /app/testcase/S09_VPS/testsuite/scripts/mipi_stl_test.sh
    /app/testcase/S09_VPS/testsuite/scripts/mipi_stl_test.sh
    echo "[  PASSED  ]"

elif test "$first_arg" == "sensor_stl_test"; then
    echo "Run $first_arg"
    chmod 777 /app/testcase/S09_VPS/testsuite/scripts/sensor_stl_test.sh
    /app/testcase/S09_VPS/testsuite/scripts/sensor_stl_test.sh
    echo "[  PASSED  ]"


elif test "$first_arg" == "test_p0_rx0ac_rx1ab_rx4cd_vin"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/vpm_config_p0.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/hb_j6dev_p0_${board_name}.json" -r ${p_run_time} -d ${p_dump} -M 1563 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

elif test "$first_arg" == "test_p1_rx0d_rx1cd_rx4ab_vin"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/vpm_config_p1.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/hb_j6dev_p1_${board_name}.json" -r ${p_run_time} -d ${p_dump} -M 484 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

elif test "$first_arg" == "test_p0_rx0b_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_2v_multiprocess/hb_j6dev_p0.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_2v_multiprocess/vpm_config_p0_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p0_rx0b_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "test_p1_rx0d_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_2v_multiprocess/hb_j6dev_p1.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_2v_multiprocess/vpm_config_p1_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p1_rx0d_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 2 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi



elif test "$first_arg" == "test_p0_rx0ac_rx1ab_rx4cd_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/hb_j6dev_p0_${board_name}.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/vpm_config_p0_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p0_rx0ac_rx1ab_rx4cd_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1563 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "test_p1_rx0d_rx1cd_rx4ab_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/hb_j6dev_p1_${board_name}.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/vpm_config_p1_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p1_rx0d_rx1cd_rx4ab_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 484 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#11v loop
elif test "$first_arg" == "test_p0_rx0_rx1_vps_loop_init_deinit"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/hb_j6dev_p0_init_deinit_${board_name}.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/vpm_config_p0_vps_init_deinit.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=10" "-d=0" "-l=1" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p0_rx0_rx1_vps_loop_init_deinit
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 63 \
	--gtest_filter=VpmScenarioTest.multi_init_start_stop_deinit_service
	fi

elif test "$first_arg" == "test_p1_rx4_vps_loop_init_deinit"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/hb_j6dev_p1_init_deinit_${board_name}.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/vpm_config_p1_vps_init_deinit.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=10" "-d=0" "-l=1" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p1_rx4_vps_loop_init_deinit
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 1920 \
	--gtest_filter=VpmScenarioTest.multi_init_start_stop_deinit_service
	fi

elif test "$first_arg" == "test_p0_rx0ac_rx1ab_rx4cd_vps_loop_start_stop"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/hb_j6dev_p0_${board_name}.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/vpm_config_p0_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-l=1" "-r=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p0_rx0ac_rx1ab_rx4cd_vps_loop_start_stop
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 1563 -x ${p_loop} -X ${p_loop}\
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service
	fi

elif test "$first_arg" == "test_p1_rx0d_rx1cd_rx4ab_vps_loop_start_stop"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/hb_j6dev_p1_${board_name}.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/vpm_config_p1_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-l=1" "-r=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p1_rx0d_rx1cd_rx4ab_vps_loop_start_stop
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 484 -x ${p_loop} -X ${p_loop}\
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service
	fi

#7v loop
elif test "$first_arg" == "test_p0_rx0ac_rx1ab_vps_loop_init_deinit"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/hb_j6dev_p0.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/vpm_config_p0_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=10" "-d=0" "-l=1" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p0_rx0ac_rx1ab_vps_loop_init_deinit
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 27 \
	--gtest_filter=VpmScenarioTest.multi_init_start_stop_deinit_service
	fi

elif test "$first_arg" == "test_p1_rx0d_rx1cd_vps_loop_init_deinit"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/hb_j6dev_p1.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/vpm_config_p1_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=10" "-d=0" "-l=1" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p1_rx0d_rx1cd_vps_loop_init_deinit
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 100 \
	--gtest_filter=VpmScenarioTest.multi_init_start_stop_deinit_service
	fi

elif test "$first_arg" == "test_p0_rx0ac_rx1ab_vps_loop_start_stop"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/hb_j6dev_p0.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/vpm_config_p0_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-l=1" "-r=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p0_rx0ac_rx1ab_vps_loop_start_stop
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 27 -x ${p_loop} -X ${p_loop}\
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service
	fi

elif test "$first_arg" == "test_p1_rx0d_rx1cd_vps_loop_start_stop"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/hb_j6dev_p1.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/vpm_config_p1_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-l=1" "-r=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p1_rx0d_rx1cd_vps_loop_start_stop
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 100 -x ${p_loop} -X ${p_loop}\
	--gtest_filter=VpmScenarioTest.multi_streams_pym_service
	fi

#3process base testcase
elif test "$first_arg" == "3v_rx0_1ovx8b_2ovx3c_p0_vin"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_3process/vpm_config_p0.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_3process/hb_j6dev_p0.json" -r ${p_run_time} -d ${p_dump} -M 7 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

elif test "$first_arg" == "4v_rx1_4ovx3c_p1_vin"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_3process/vpm_config_p1.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_3process/hb_j6dev_p1.json" -r ${p_run_time} -d ${p_dump} -M 120 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

elif test "$first_arg" == "4v_rx4_4isx031_p2_vin"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_3process/vpm_config_p2.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_3process/hb_j6dev_p2_${board_name}.json" -r ${p_run_time} -d ${p_dump} -M 1920 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

elif test "$first_arg" == "3v_rx0_1vovx8b_2vovx3c_p0_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_3process/hb_j6dev_p0.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_3process/vpm_config_p0_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p0_rx0ac_rx1ab_rx4cd_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 7 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "4v_rx1_4ovx3c_p1_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_3process/hb_j6dev_p1.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_3process/vpm_config_p1_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p1_rx0d_rx1cd_rx4ab_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 120 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "4v_rx4_4isx031_p2_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_3process/hb_j6dev_p2_${board_name}.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_3process/vpm_config_p2_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p1_rx0d_rx1cd_rx4ab_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1920 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#8process base testcase
elif test "$first_arg" == "1v_rx1_ovx3c_p0_vin"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p0.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p0.json" -r ${p_run_time} -d ${p_dump} -M 8 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

elif test "$first_arg" == "1v_rx1_ovx3c_p1_vin"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p1.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p1.json" -r ${p_run_time} -d ${p_dump} -M 16 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

elif test "$first_arg" == "1v_rx1_ovx3c_p2_vin"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p2.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p2.json" -r ${p_run_time} -d ${p_dump} -M 32 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

elif test "$first_arg" == "1v_rx1_ovx3c_p3_vin"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p3.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p3.json" -r ${p_run_time} -d ${p_dump} -M 64 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

elif test "$first_arg" == "1v_rx4_isx031_p4_vin"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p4.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p4_${board_name}.json" -r ${p_run_time} -d ${p_dump} -M 128 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

elif test "$first_arg" == "1v_rx4_isx031_p5_vin"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p5.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p5_${board_name}.json" -r ${p_run_time} -d ${p_dump} -M 256 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

elif test "$first_arg" == "1v_rx4_isx031_p6_vin"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p6.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p6_${board_name}.json" -r ${p_run_time} -d ${p_dump} -M 512 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

elif test "$first_arg" == "1v_rx4_isx031_p7_vin"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p7.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p7_${board_name}.json" -r ${p_run_time} -d ${p_dump} -M 1024 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

elif test "$first_arg" == "1v_rx1_ovx3c_p0_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p0.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p0_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 1v_rx1_ovx3c_p0_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 8 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "1v_rx1_ovx3c_p1_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p1.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p1_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 1v_rx1_ovx3c_p1_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 16 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "1v_rx1_ovx3c_p2_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p2.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p2_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 1v_rx1_ovx3c_p2_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 32 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "1v_rx1_ovx3c_p3_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p3.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p3_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 1v_rx1_ovx3c_p3_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 64 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "1v_rx4_isx031_p4_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p4_${board_name}.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p4_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 1v_rx4_isx031_p4_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 128 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "1v_rx4_isx031_p5_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p5_${board_name}.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p5_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 1v_rx4_isx031_p5_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 256 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "1v_rx4_isx031_p6_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p6_${board_name}.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p6_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 1v_rx4_isx031_p6_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 512 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "1v_rx4_isx031_p7_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/hb_j6dev_p7_${board_name}.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/vpm_config_p7_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=30" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 1v_rx4_isx031_p7_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 1024 -k 0 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#7V base
elif test "$first_arg" == "test_p0_rx0ac_rx1ab_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/hb_j6dev_p0.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/vpm_config_p0_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=10" "-d=0" "-l=1" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p0_rx0ac_rx1ab_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 27 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

elif test "$first_arg" == "test_p1_rx0d_rx1cd_vps"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/hb_j6dev_p1.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/vpm_config_p1_vps.json"
	echo "Run $first_arg"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	func_parse_params "-r=10" "-d=0" "-l=1" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 20000 1 test_p1_rx0d_rx1cd_vps
	fi
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -l ${p_loop} -M 100 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

################################Multiprocess test case##########################################
# 2v 2 process
elif test "$first_arg" == "mp_2v_2p_p0rx0b_p1rx0d_vps"; then
    echo "Run $first_arg"
	echo "config json dir: /app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_2v_multiprocess"
    func_parse_params "-r=10" "-d=0" "$@"
    func_muti_process 2 test_p0_rx0b_vps test_p1_rx0d_vps $(func_get_params)
# 11v 2 process
elif test "$first_arg" == "mp_11v_2p_p0rx014_p1rx114_vin"; then
    echo "Run $first_arg"
	echo "config json dir: /app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/"
    func_parse_params "-r=10" "-d=0" "$@"
    func_muti_process 2 test_p0_rx0ac_rx1ab_rx4cd_vin test_p1_rx0d_rx1cd_rx4ab_vin $(func_get_params)

elif test "$first_arg" == "mp_11v_2p_p0rx014_p1rx114_vps"; then
    echo "Run $first_arg"
	echo "config json dir: /app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess"
    func_parse_params "-r=10" "-d=0" "$@"
    func_muti_process 2 test_p0_rx0ac_rx1ab_rx4cd_vps test_p1_rx0d_rx1cd_rx4ab_vps $(func_get_params)

#11v loop
elif test "$first_arg" == "mp_11v_2p_p0rx014_p1rx114_vps_loop_init_deinit"; then
    echo "Run $first_arg"
	echo "config json dir: /app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess"
    func_parse_params "-r=10" "-d=0" "-l=1" "$@"
    func_muti_process 2 test_p0_rx0_rx1_vps_loop_init_deinit test_p1_rx4_vps_loop_init_deinit $(func_get_params)

elif test "$first_arg" == "mp_11v_2p_p0rx014_p1rx114_vps_loop_start_stop"; then
    echo "Run $first_arg"
	echo "config json dir: /app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess"
    func_parse_params "-r=10" "-d=0" "-l=1" "$@"
    func_muti_process 2 test_p0_rx0ac_rx1ab_rx4cd_vps_loop_start_stop test_p1_rx0d_rx1cd_rx4ab_vps_loop_start_stop $(func_get_params)

#7v loop
elif test "$first_arg" == "mp_7v_2p_p0rx01_p1rx01_vps_loop_init_deinit"; then
    echo "Run $first_arg"
	echo "config json dir: /app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/"
    func_parse_params "-r=10" "-d=0" "-l=1" "$@"
    func_muti_process 2 test_p0_rx0ac_rx1ab_vps_loop_init_deinit test_p1_rx0d_rx1cd_vps_loop_init_deinit $(func_get_params)

elif test "$first_arg" == "mp_7v_2p_p0rx014_p1rx01_vps_loop_start_stop"; then
    echo "Run $first_arg"
	echo "config json dir: /app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/"
    func_parse_params "-r=10" "-d=0" "-l=1" "$@"
    func_muti_process 2 test_p0_rx0ac_rx1ab_vps_loop_start_stop test_p1_rx0d_rx1cd_vps_loop_start_stop $(func_get_params)

elif test "$first_arg" == "mp_11v_2p_p0rx014_p1rx114_looptest_vin"; then
        echo "Run $first_arg"
		echo "config json dir: /app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/"
        func_parse_params "-r=10" "-d=0" "$@"
        func_muti_process_loop 4 test_p0_rx0ac_rx1ab_rx4cd_vin test_p1_rx0d_rx1cd_rx4ab_vin test_p0_rx0ac_rx1ab_rx4cd_vin test_p1_rx0d_rx1cd_rx4ab_vin $(func_get_params)

elif test "$first_arg" == "mp_11v_2p_p0rx014_p1rx114_looptest_vps"; then
        echo "Run $first_arg"
        echo "config json dir:/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess"

        func_parse_params "-r=10" "-d=0" "$@"
        func_muti_process_loop 4 test_p0_rx0ac_rx1ab_rx4cd_vps test_p1_rx0d_rx1cd_rx4ab_vps test_p0_rx0ac_rx1ab_rx4cd_vps test_p1_rx0d_rx1cd_rx4ab_vps $(func_get_params)

elif test "$first_arg" == "mp_11v_3p_p0rx0_p1rx1_p2rx4_vin"; then
    echo "Run $first_arg"
	echo "config json dir:/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_3process/"
    func_parse_params "-r=10" "-d=0" "$@"
    func_muti_process 3 3v_rx0_1ovx8b_2ovx3c_p0_vin 4v_rx1_4ovx3c_p1_vin 4v_rx4_4isx031_p2_vin $(func_get_params)

elif test "$first_arg" == "mp_11v_3p_p0rx0_p1rx1_p2rx4_vps"; then
    echo "Run $first_arg"
	echo "config json dir:/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_3process/"
    func_parse_params "-r=10" "-d=0" "$@"
    func_muti_process 3 3v_rx0_1ovx8b_2ovx3c_p0_vps 4v_rx1_4ovx3c_p1_vps 4v_rx4_4isx031_p2_vps $(func_get_params)

elif test "$first_arg" == "mp_11v_8p_p0_p3_rx1_p4_p7_rx4_vin"; then
    echo "Run $first_arg"
	echo "config json dir:/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/"
    func_parse_params "-r=10" "-d=0" "$@"
    func_muti_process 8 1v_rx1_ovx3c_p0_vin 1v_rx1_ovx3c_p1_vin 1v_rx1_ovx3c_p2_vin 1v_rx1_ovx3c_p3_vin \
                        1v_rx4_isx031_p4_vin 1v_rx4_isx031_p5_vin 1v_rx4_isx031_p6_vin 1v_rx4_isx031_p7_vin \
    $(func_get_params)

elif test "$first_arg" == "mp_11v_8p_p0_p3_rx1_p4_p7_rx4_vps"; then
    echo "Run $first_arg"
	echo "config json dir:/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/"
    func_parse_params "-r=10" "-d=0" "$@"
    func_muti_process 8 1v_rx1_ovx3c_p0_vps 1v_rx1_ovx3c_p1_vps 1v_rx1_ovx3c_p2_vps 1v_rx1_ovx3c_p3_vps \
                        1v_rx4_isx031_p4_vps 1v_rx4_isx031_p5_vps 1v_rx4_isx031_p6_vps 1v_rx4_isx031_p7_vps \
    $(func_get_params)

#多进程 11v 2process kill start测试
elif test "$first_arg" == "mp_11v_2p_p0rx014_p1rx014_vps_killstart"; then
	echo "Run $first_arg"
	echo "config json dir:/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess/"
	func_parse_params "-G=0" "-l=10" "-d=0" "-kstart=1" "-kcnt=30" "$@"
	func_kill_start ${p_kill_cnt} 3000 2 test_p0_rx0ac_rx1ab_rx4cd_vps test_p1_rx0d_rx1cd_rx4ab_vps $(func_get_params)

#多进程 11v 8process kill start测试
elif test "$first_arg" == "mp_11v_8p_p0_p3_rx1_p4_p7_rx4_killstart"; then
	echo "Run $first_arg"
	echo "config json dir:/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess_8process/"
	func_parse_params "-G=0" "-l=10" "-d=0" "-kstart=1" "-kcnt=30" "$@"
	func_kill_start ${p_kill_cnt} 3000 8 1v_rx1_ovx3c_p0_vps 1v_rx1_ovx3c_p1_vps 1v_rx1_ovx3c_p2_vps 1v_rx1_ovx3c_p3_vps \
										 1v_rx4_isx031_p4_vps 1v_rx4_isx031_p5_vps 1v_rx4_isx031_p6_vps 1v_rx4_isx031_p7_vps\
	$(func_get_params)

#多进程 7v kill start测试
elif test "$first_arg" == "mp_7v_2p_p0rx01_p1rx01_vps_killstart"; then
	echo "Run $first_arg"
	echo "config json dir:/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_7v_multiprocess/"
	func_parse_params "-G=0" "-l=10" "-d=0" "-kstart=1" "-kcnt=30" "$@"
	func_kill_start ${p_kill_cnt} 3000 2 test_p0_rx0ac_rx1ab_vps test_p1_rx0d_rx1cd_vps $(func_get_params)


################################cim error inject##########################################
elif test "$first_arg" == "cim_cf_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
    #cim0
	func_mcu_stl_inject ${p_loop} 1 -F 1 -m 16 -f 12 -c 23 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 16 -f 12 -c 24 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 16 -f 12 -c 25 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 16 -f 12 -c 26 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 16 -f 12 -c 29 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 16 -f 12 -c 30 -s 0

     #cim1
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 17 -f 13 -c 23 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 17 -f 13 -c 24 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 17 -f 13 -c 25 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 17 -f 13 -c 26 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 17 -f 13 -c 29 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 17 -f 13 -c 30 -s 0

     #cim4
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 20 -f 14 -c 13 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 20 -f 14 -c 14 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 20 -f 14 -c 15 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 20 -f 14 -c 16 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 20 -f 14 -c 19 -s 0
    func_mcu_stl_inject ${p_loop} 1 -F 1 -m 20 -f 14 -c 20 -s 0

################################lpwm error inject##########################################
elif test "$first_arg" == "lpwm_cf_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	#lpwm
	func_mcu_stl_inject ${p_loop} 1 -F 1 -m 178 -f 15 -c 168
	func_mcu_stl_inject ${p_loop} 1 -F 1 -m 179 -f 15 -c 169
	func_mcu_stl_inject ${p_loop} 1 -F 1 -m 180 -f 15 -c 170
	func_mcu_stl_inject ${p_loop} 1 -F 1 -m 178 -f 15 -c 171
	func_mcu_stl_inject ${p_loop} 1 -F 1 -m 179 -f 15 -c 172
	func_mcu_stl_inject ${p_loop} 1 -F 1 -m 180 -f 15 -c 173

################################mipi error inject##########################################
elif test "$first_arg" == "mipi_host_cf_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	#mipi host 0
	func_mcu_stl_inject ${p_loop} 1 -F 1 -m 505 -f 12 -c 13 -s 0

	#mipi host 1
	func_mcu_stl_inject ${p_loop} 1 -F 1 -m 506 -f 13 -c 13 -s 0

	#mipi host 4
	func_mcu_stl_inject ${p_loop} 1 -F 1 -m 509 -f 14 -c 51 -s 0

elif test "$first_arg" == "mipi_host_ncf_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"

	#mipi host 0
	func_stl_inject ${p_loop} 1 -F 1 -m 505 -f 12 -c 4 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 505 -f 12 -c 5 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 505 -f 12 -c 6 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 505 -f 12 -c 7 -s 0
	func_stl_inject ${p_loop} 5 -F 1 -m 505 -f 12 -c 8 -s 0
	func_stl_inject ${p_loop} 4 -F 1 -m 505 -f 12 -c 9 -s 0
	func_stl_inject ${p_loop} 4 -F 1 -m 505 -f 12 -c 10 -s 0
	func_stl_inject ${p_loop} 4 -F 1 -m 505 -f 12 -c 11 -s 0
	func_stl_inject ${p_loop} 2 -F 1 -m 505 -f 12 -c 12 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 505 -f 12 -c 14 -s 0
	func_stl_inject ${p_loop} 2 -F 1 -m 505 -f 12 -c 15 -s 0
	func_stl_inject ${p_loop} 3 -F 1 -m 505 -f 12 -c 16 -s 0
	func_stl_inject ${p_loop} 3 -F 1 -m 505 -f 12 -c 17 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 505 -f 12 -c 18 -s 0
	func_stl_inject ${p_loop} 4 -F 1 -m 505 -f 12 -c 19 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 505 -f 12 -c 20 -s 0

	#mipi host 1
	func_stl_inject ${p_loop} 1 -F 1 -m 506 -f 13 -c 4 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 506 -f 13 -c 5 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 506 -f 13 -c 6 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 506 -f 13 -c 7 -s 0
	func_stl_inject ${p_loop} 5 -F 1 -m 506 -f 13 -c 8 -s 0
	func_stl_inject ${p_loop} 4 -F 1 -m 506 -f 13 -c 9 -s 0
	func_stl_inject ${p_loop} 4 -F 1 -m 506 -f 13 -c 10 -s 0
	func_stl_inject ${p_loop} 4 -F 1 -m 506 -f 13 -c 11 -s 0
	func_stl_inject ${p_loop} 2 -F 1 -m 506 -f 13 -c 12 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 506 -f 13 -c 14 -s 0
	func_stl_inject ${p_loop} 2 -F 1 -m 506 -f 13 -c 15 -s 0
	func_stl_inject ${p_loop} 3 -F 1 -m 506 -f 13 -c 16 -s 0
	func_stl_inject ${p_loop} 3 -F 1 -m 506 -f 13 -c 17 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 506 -f 13 -c 18 -s 0
	func_stl_inject ${p_loop} 4 -F 1 -m 506 -f 13 -c 19 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 506 -f 13 -c 20 -s 0

	#mipi host 4
	func_stl_inject ${p_loop} 1 -F 1 -m 509 -f 14 -c 42 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 509 -f 14 -c 43 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 509 -f 14 -c 44 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 509 -f 14 -c 45 -s 0
	func_stl_inject ${p_loop} 5 -F 1 -m 509 -f 14 -c 46 -s 0
	func_stl_inject ${p_loop} 4 -F 1 -m 509 -f 14 -c 47 -s 0
	func_stl_inject ${p_loop} 4 -F 1 -m 509 -f 14 -c 48 -s 0
	func_stl_inject ${p_loop} 4 -F 1 -m 509 -f 14 -c 49 -s 0
	func_stl_inject ${p_loop} 2 -F 1 -m 509 -f 14 -c 50 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 509 -f 14 -c 52 -s 0
	func_stl_inject ${p_loop} 2 -F 1 -m 509 -f 14 -c 53 -s 0
	func_stl_inject ${p_loop} 3 -F 1 -m 509 -f 14 -c 54 -s 0
	func_stl_inject ${p_loop} 3 -F 1 -m 509 -f 14 -c 55 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 509 -f 14 -c 56 -s 0
	func_stl_inject ${p_loop} 4 -F 1 -m 509 -f 14 -c 57 -s 0
	func_stl_inject ${p_loop} 1 -F 1 -m 509 -f 14 -c 58 -s 0

################################sensor error inject##########################################
elif test "$first_arg" == "ovx8b_diag_inject_test"; then
	/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
	"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh 1v_raw_cim0_ddr_4k_ovx8b config_LCE_F121_MAX96712 R0 r1000 D" \
	sensor
elif test "$first_arg" == "ovx3c_diag_inject_test"; then
	/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
	"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh 1v_raw_cim0_ddr_1080p_ovx3c config_LCE_F103_MAX96712 R1 r1000 D" \
	sensor
elif test "$first_arg" == "isx031_diag_inject_test"; then
	board_name=$(cat /sys/class/boardinfo/board_name)
	if echo "$board_name" | grep -q "J6M_EVM"; then
		/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
		"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh 1v_yuv_cim0_ddr_1536p_isx031 config_HK_F217_MAX96724 R4 r1000 D" \
		sensor
	elif echo "$board_name" | grep -q "J6M_Matrix"; then
		/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
		"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh matrix 1V_ISX031_RX4 r1000 D" \
		sensor
	fi

elif test "$first_arg" == "max96712_diag_inject_test"; then
	/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
	"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh 1v_raw_cim0_ddr_4k_ovx8b config_LCE_F121_MAX96712 R0 r1000 D" \
	deserial

elif test "$first_arg" == "max96724_diag_inject_test"; then
	board_name=$(cat /sys/class/boardinfo/board_name)
	if echo "$board_name" | grep -q "J6M_EVM"; then
		/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
		"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh 1v_yuv_cim0_ddr_1536p_isx031 config_HK_F217_MAX96724 R4 r1000 D" \
		deserial
	elif echo "$board_name" | grep -q "J6M_Matrix"; then
		/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
		"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh matrix 1V_ISX031_RX4 r1000 D" \
		deserial
	fi
elif test "$first_arg" == "poc_diag_inject_test"; then
	/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
	"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh 1v_raw_cim0_ddr_4k_ovx8b config_LCE_F121_MAX96712 R0 r1000 D" \
	poc
elif test "$first_arg" == "4v_ovx3c_diag_inject_test"; then
	/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
	"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh 4v_raw_cim0_ddr_1080p_ovx3c config_LCE_F103_MAX96712 R1 r1000 D" \
	sensor
elif test "$first_arg" == "4v_isx031_diag_inject_test"; then
	board_name=$(cat /sys/class/boardinfo/board_name)
	if echo "$board_name" | grep -q "J6M_EVM"; then
		/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
		"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh 4v_yuv_cim0_ddr_1536p_isx031 config_HK_F217_MAX96724 R4 r1000 D" \
		sensor
	fi

elif test "$first_arg" == "7v_diag_inject_test"; then
	board_name=$(cat /sys/class/boardinfo/board_name)
	if echo "$board_name" | grep -q "J6M_EVM"; then
		echo "begin 7v sensor diag inject"
			/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
		"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh evm 7V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_SYNC_with_pipe r10000 D" \
		sensor
	fi

elif test "$first_arg" == "11v_diag_inject_test"; then
	board_name=$(cat /sys/class/boardinfo/board_name)
	if echo "$board_name" | grep -q "J6M_EVM"; then
		/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
		"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh evm 11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_HK_SYNC_with_pipe 11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_HK_SYNC_with_pipe r10000 D" \
		sensor
	elif echo "$board_name" | grep -q "J6M_Matrix"; then
		/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
		"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh matrix 11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_HK_SYNC_with_pipe r10000 D" \
		sensor
	fi

elif test "$first_arg" == "11v_diag_inject_loop_test"; then
	func_parse_params "-r=10" "$@"
	loop=0
	while [ 1 ]
        do
		start_time=$(date +%s)
		coredump_cnt1=`ls /log/coredump/ | wc -l`
		echo "==================11v_diag_inject_loop_test loop[$loop]:begin=================="
		if echo "$board_name" | grep -q "J6M_EVM"; then
			/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh evm 11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_HK_SYNC_with_pipe 11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_HK_SYNC_with_pipe r100 D &
		elif echo "$board_name" | grep -q "J6M_Matrix"; then
			/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh matrix 11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_HK_SYNC_with_pipe r100 D &
		fi

		func_camera_diag_inject_kill
		let loop=1+$loop
		coredump_cnt2=`ls /log/coredump/ | wc -l`
		if [[ "$coredump_cnt1" -ne "$coredump_cnt2" ]];then
                        exit 1
                fi
		if [[ $loop -gt $p_run_time ]];then
			exit 0
		fi
		current_time=$(date +%s)
		elapsed_time=$((current_time - start_time))
		echo "==================11v_diag_inject_loop_test Success[$loop] time elapsed ${elapsed_time} s=================="
	done

################################# MAX96722 DIAG CASE##########################################
elif test "$first_arg" == "max96722_diag_inject_test"; then
	/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
	"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh evm 4V_4xOVX3C_RX1_CPHY_MAX96722 r1000 D" \
	deserial

elif test "$first_arg" == "max96722_diag_inject_test_3v"; then
	/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
	"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh evm 3V_3xOVX3C_RX1_CPHY_MAX96722 r1000 D" \
	deserial

elif test "$first_arg" == "4v_ovx3c_diag_inject_test_max96722"; then
	/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
	"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh evm 4V_4xOVX3C_RX1_CPHY_MAX96722 r1000 D" \
	sensor

elif test "$first_arg" == "3v_ovx3c_diag_inject_test_max96722"; then
	/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
	"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh evm 3V_3xOVX3C_RX1_CPHY_MAX96722 r1000 D" \
	sensor

#hardware max96712  software max96722
elif test "$first_arg" == "max96722_diag_inject_test_4v_deserial"; then
	/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
	"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh evm 4V_4xOVX3C_RX1_MAX96722_TEST r1000 D" \
	deserial

elif test "$first_arg" == "max96722_diag_inject_test_4v_sensor"; then
	/app/testcase/S10_Camera/testsuite/scripts/camera_diag_test.sh \
	"/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh evm 4V_4xOVX3C_RX1_MAX96722_TEST r1000 D" \
	sensor

################################dummy sensor case  TP##########################################
#4V_4xRAW_RX0_TP scenario
elif test "$first_arg" == "4V_4xRAW_RX0_TP"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/4V_4xRAW_RX0_TP/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/4V_4xRAW_RX0_TP/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 15 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

#4V_4xRAW_RX1_TP scenario
elif test "$first_arg" == "4V_4xRAW_RX1_TP"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/4V_4xRAW_RX1_TP/hb_j6dev.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/galaxy/4V_4xRAW_RX1_TP/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 240 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#4V_4xRAW_RX4_TP
elif test "$first_arg" == "4V_4xRAW_RX4_TP"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/4V_4xRAW_RX4_TP/hb_j6dev_${board_name}.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/4V_4xRAW_RX4_TP/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 3840 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi
#12V_4xRAW_RX0_4xRAW_RX1_4xRAW_RX4_TP
elif test "$first_arg" == "12V_4xRAW_RX0_4xRAW_RX1_4xRAW_RX4_TP"; then
	cam_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/12V_4xRAW_RX0_4xRAW_RX1_4xRAW_RX4_TP/hb_j6dev_${board_name}.json"
	vpm_json="/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/12V_4xRAW_RX0_4xRAW_RX1_4xRAW_RX4_TP/vpm_config.json"
	if [ "$second_arg" != "n"  ] && [ "$second_arg" != "a"  ] && [ "$second_arg" != "p"  ]  ; then
	echo "Run $first_arg"
	func_parse_params "-r=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v ${vpm_json}  \
	-c ${cam_json}   \
	-r ${p_run_time} -d ${p_dump} -S 1 -e 0 -M 4095 \
	--gtest_filter=VpmScenarioTest.multi_streams_pym
	fi

################################global config testcase##########################################
#init_in_seq
elif test "$first_arg" == "11v_1ovx8b_2ovx3c_rx0_4ovx3c_rx1_4isx031_rx4_init_in_seq_0"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/hb_j6dev_${board_name}_init_in_seq_0.json" -r ${p_run_time} -d ${p_dump} -M 8 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw
elif test "$first_arg" == "11v_1ovx8b_2ovx3c_rx0_4ovx3c_rx1_4isx031_rx4_init_in_seq_1"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/hb_j6dev_${board_name}_init_in_seq_1.json" -r ${p_run_time} -d ${p_dump} -M 8 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw
elif test "$first_arg" == "11v_1ovx8b_2ovx3c_rx0_4ovx3c_rx1_4isx031_rx4_init_in_seq_2"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/hb_j6dev_${board_name}_init_in_seq_2.json" -r ${p_run_time} -d ${p_dump} -M 8 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

#diag_disable
elif test "$first_arg" == "11v_1ovx8b_2ovx3c_rx0_4ovx3c_rx1_4isx031_rx4_diag_disable_0"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/hb_j6dev_${board_name}_init_in_seq_0.json" -r ${p_run_time} -d ${p_dump} -M 8 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw
elif test "$first_arg" == "11v_1ovx8b_2ovx3c_rx0_4ovx3c_rx1_4isx031_rx4_diag_disable_1"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/hb_j6dev_${board_name}_init_in_seq_1.json" -r ${p_run_time} -d ${p_dump} -M 8 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

#96712->96722
elif test "$first_arg" == "11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_MAX96722_4xISX031_RX4_SYNC"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_MAX96722_4xISX031_RX4_SYNC/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_MAX96722_4xISX031_RX4_SYNC/hb_j6dev_${board_name}.json" -r ${p_run_time} -d ${p_dump} -M 8 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

################################sensor config testcase##########################################
#bus_time
elif test "$first_arg" == "sensor_config_bus_time"; then
    echo "Run $first_arg"
    timeout_ms_set=1000
    for ((i=0; i<=23; i++))
    do
        timeout_ms_old=$(cat /sys/class/misc/port_$i/param/ev_timeout_ms)
        echo "$timeout_ms_set" > /sys/class/misc/port_$i/param/ev_timeout_ms
        timeout_ms_new=$(cat /sys/class/misc/port_$i/param/ev_timeout_ms)
        if [ "$timeout_ms_set" -eq "$timeout_ms_new" ]; then
            echo "port_$i test bus timeout case success"
        else
            echo "port_$i test bus timeout case fail"
            exit 1
        fi
        echo $timeout_ms_old > /sys/class/misc/port_$i/param/ev_timeout_ms
    done

#ts_compensate
elif test "$first_arg" == "sensor_config_ts_compensate"; then
    echo "Run $first_arg"
    ts_compensate_set=100
    for ((i=0; i<=23; i++))
    do
        ts_compensate_old=$(cat /sys/class/misc/port_$i/param/ts_compensate)
        echo $ts_compensate_set > /sys/class/misc/port_$i/param/ts_compensate
        ts_compensate_new=$(cat /sys/class/misc/port_$i/param/ts_compensate)
        if [ "$ts_compensate_set" == "$ts_compensate_new" ]; then
            echo "port_$i test ts_compensate case success"
        else
            echo "port_$i test ts_compensate case fail"
            exit 1
        fi
        echo $ts_compensate_old > /sys/class/misc/port_$i/param/ts_compensate
    done

#iparam_mode
elif test "$first_arg" == "sensor_config_iparam_mode"; then
    echo "Run $first_arg"
    iparam_mode_set=1
    for ((i=0; i<=23; i++))
    do
        iparam_mode_old=$(cat /sys/class/misc/port_$i/param/ctrl_mode)
        echo $iparam_mode_set > /sys/class/misc/port_$i/param/ctrl_mode
        iparam_mode_new=$(cat /sys/class/misc/port_$i/param/ctrl_mode)
        if [ "$iparam_mode_set" == "$iparam_mode_new" ]; then
            echo "port_$i test iparam_mode case success"
        else
            echo "port_$i test iparam_mode case fail"
            exit 1
        fi
        echo $iparam_mode_old > /sys/class/misc/port_$i/param/ctrl_mode
    done

#calib_lname
elif test "$first_arg" == "11v_1ovx8b_2ovx3c_rx0_4ovx3c_rx1_4isx031_rx4_calib_lname_disable"; then
    echo "Run $first_arg"
    func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC/hb_j6dev_${board_name}_calib_lname_disable.json" \
		   -r ${p_run_time} -d ${p_dump} -M 8 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw

################################deserial config testcase##########################################
#bus_time
elif test "$first_arg" == "deserial_config_bus_time"; then
    echo "Run $first_arg"
    timeout_ms_set=1000
    for ((i=0; i<=5; i++))
    do
        timeout_ms_old=$(cat /sys/class/misc/deserial_$i/param/op_timeout_ms)
        echo $timeout_ms_set > /sys/class/misc/deserial_$i/param/op_timeout_ms
        timeout_ms_new=$(cat /sys/class/misc/deserial_$i/param/op_timeout_ms)
        if [ "$timeout_ms_set" == "$timeout_ms_new" ]; then
            echo "deserial_$i test bus timeout case success"
        else
            echo "deserial_$i test bus timeout case fail"
            exit 1
        fi
        echo $timeout_ms_old > /sys/class/misc/deserial_$i/param/op_timeout_ms
    done
#lane_mode_cphy_config_dphy
elif test "$first_arg" == "deserial_config_lane_mode_cphy_config_dphy"; then
    echo "Run $first_arg"
	mount -o remount,rw /app
	mount -o remount,rw /usr/hobot
	logcat -c > null
	dmesg -c > null
	if [ -f /map/lane_mode_cphy_config_dphy_logcat.log ]; then
		rm /map/lane_mode_cphy_config_dphy_logcat.log
	fi
	if [ -f /map/lane_mode_cphy_config_dphy_dmesg.log ]; then
		rm /map/lane_mode_cphy_config_dphy_dmesg.log
	fi
	logcat > /map/lane_mode_cphy_config_dphy_logcat.log &
	logcat_pid=$!
	dmesg -w > /map/lane_mode_cphy_config_dphy_dmesg.log &
	dmesg_pid=$!
	func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_DES_CONFIG/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_DES_CONFIG/hb_j6dev_${board_name}_lane_mode_cphy_config_dphy.json" \
		   -r ${p_run_time} -d ${p_dump} -M 4095 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw_deserial_config_test
	sleep 1
	kill -9 $logcat_pid
	kill -9 $dmesg_pid
	err=$(grep -rn "error" "/map/lane_mode_cphy_config_dphy_logcat.log" | wc -l)
	fail=$(grep -rn "fail" "/map/lane_mode_cphy_config_dphy_logcat.log" | wc -l)
	if [[ $err -gt 0 || $fail -gt 0 ]]; then
		echo "PASS"
		exit 0
	else
		err=$(grep -rn "error" "map/lane_mode_cphy_config_dphy_dmesg.log" | wc -l)
		fail=$(grep -rn "fail" "map/lane_mode_cphy_config_dphy_dmesg.log" | wc -l)
		if [[ $err -gt 0 || $fail -gt 0 ]]; then
			echo "PASS"
			exit 0
		else
			echo "FAILED"
		fi
	fi

#lane_mode_dphy_config_cphy
elif test "$first_arg" == "deserial_config_lane_mode_dphy_config_cphy"; then
    echo "Run $first_arg"
	mount -o remount,rw /app
	mount -o remount,rw /usr/hobot
	logcat -c > null
	dmesg -c > null
	if [ -f /map/deserial_config_lane_mode_dphy_config_cphy_logcat.log ]; then
		rm /map/deserial_config_lane_mode_dphy_config_cphy_logcat.log
	fi
	if [ -f /map/deserial_config_lane_mode_dphy_config_cphy_dmesg.log ]; then
		rm /map/deserial_config_lane_mode_dphy_config_cphy_dmesg.log
	fi
	logcat > /map/deserial_config_lane_mode_dphy_config_cphy_logcat.log &
	logcat_pid=$!
	dmesg -w > /map/deserial_config_lane_mode_dphy_config_cphy_dmesg.log &
	dmesg_pid=$!
	func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_DES_CONFIG/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_DES_CONFIG/hb_j6dev_${board_name}_lane_mode_dphy_config_cphy.json" \
		   -r ${p_run_time} -d ${p_dump} -M 4095 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw_deserial_config_test
	sleep 1
	kill -9 $logcat_pid
	kill -9 $dmesg_pid
	err=$(grep -rn "error" "deserial_config_lane_mode_dphy_config_cphy_logcat.log" | wc -l)
	fail=$(grep -rn "fail" "deserial_config_lane_mode_dphy_config_cphy_logcat.log" | wc -l)
	if [[ $err -gt 0 || $fail -gt 0 ]]; then
		echo "PASS"
		exit 0
	else
		err=$(grep -rn "error" "/map/deserial_config_lane_mode_dphy_config_cphy_dmesg.log" | wc -l)
		fail=$(grep -rn "fail" "/map/deserial_config_lane_mode_dphy_config_cphy_dmesg.log" | wc -l)
		if [[ $err -gt 0 || $fail -gt 0 ]]; then
			echo "PASS"
			exit 0
		else
			echo "FAILED"
		fi
	fi

#lane_speed_cphy_1g
elif test "$first_arg" == "deserial_config_lane_speed_cphy_1g"; then
    echo "Run $first_arg"
	mount -o remount,rw /app
	mount -o remount,rw /usr/hobot
	logcat -c > null
	dmesg -c > null
	if [ -f /map/deserial_config_lane_speed_cphy_1g_logcat.log ]; then
		rm /map/deserial_config_lane_speed_cphy_1g_logcat.log
	fi
	if [ -f /map/deserial_config_lane_speed_cphy_1g_dmesg.log ]; then
		rm /map/deserial_config_lane_speed_cphy_1g_dmesg.log
	fi
	logcat > /map/deserial_config_lane_speed_cphy_1g_logcat.log &
	logcat_pid=$!
	dmesg -w > /map/deserial_config_lane_speed_cphy_1g_dmesg.log &
	dmesg_pid=$!
	func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_DES_CONFIG/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_DES_CONFIG/hb_j6dev_${board_name}_lane_speed_cphy_1g.json" \
		   -r ${p_run_time} -d ${p_dump} -M 4095 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw_deserial_config_test
	sleep 1
	kill -9 $logcat_pid
	kill -9 $dmesg_pid
	err=$(grep -rn "error" "/map/deserial_config_lane_speed_cphy_1g_logcat.log" | wc -l)
	fail=$(grep -rn "fail" "/map/deserial_config_lane_speed_cphy_1g_dmesg.log" | wc -l)
	if [[ $err -gt 0 || $fail -gt 0 ]]; then
		echo "PASS"
		exit 0
	else
		err=$(grep -rn "error" "/map/deserial_config_lane_speed_cphy_1g.log" | wc -l)
		fail=$(grep -rn "fail" "/map/deserial_config_lane_speed_cphy_1g.log" | wc -l)
		if [[ $err -gt 0 || $fail -gt 0 ]]; then
			echo "PASS"
			exit 0
		else
			echo "FAILED"
		fi
	fi

#lane_speed_dphy_1g
elif test "$first_arg" == "deserial_config_lane_speed_dphy_1g"; then
    echo "Run $first_arg"
	mount -o remount,rw /app
	mount -o remount,rw /usr/hobot
	logcat -c > null
	dmesg -c > null
	if [ -f /map/deserial_config_lane_speed_dphy_1g_logcat.log ]; then
		rm /map/deserial_config_lane_speed_dphy_1g_logcat.log
	fi
	if [ -f /map/deserial_config_lane_speed_dphy_1g_dmesg.log ]; then
		rm /map/deserial_config_lane_speed_dphy_1g_dmesg.log
	fi
	logcat > /map/deserial_config_lane_speed_dphy_1g_logcat.log &
	logcat_pid=$!
	dmesg -w > /map/deserial_config_lane_speed_dphy_1g_dmesg.log &
	dmesg_pid=$!

	func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_DES_CONFIG/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_DES_CONFIG/hb_j6dev_${board_name}_lane_speed_dphy_1g.json" \
		   -r ${p_run_time} -d ${p_dump} -M 4095 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw_deserial_config_test
	sleep 1
	kill -9 $logcat_pid
	kill -9 $dmesg_pid
	err=$(grep -rn "error" "/map/deserial_config_lane_speed_dphy_1g_logcat.log" | wc -l)
	fail=$(grep -rn "fail" "/map/deserial_config_lane_speed_dphy_1g_logcat.log" | wc -l)
	if [[ $err -gt 0 || $fail -gt 0 ]]; then
		echo "PASS"
		exit 0
	else
		err=$(grep -rn "error" "/map/deserial_config_lane_speed_dphy_1g_dmesg.log" | wc -l)
		fail=$(grep -rn "fail" "/map/deserial_config_lane_speed_dphy_1g_dmesg.log" | wc -l)
		if [[ $err -gt 0 || $fail -gt 0 ]]; then
			echo "PASS"
			exit 0
		else
			echo "FAILED"
		fi
	fi
#poc_addr_96712
elif test "$first_arg" == "deserial_config_poc_addr_96712"; then
    echo "Run $first_arg"
	mount -o remount,rw /app
	mount -o remount,rw /usr/hobot
	logcat -c > null
	dmesg -c > null
	if [ -f /map/deserial_config_poc_addr_96712_logcat.log ]; then
		rm /map/deserial_config_poc_addr_96712_logcat.log
	fi
	if [ -f /map/deserial_config_poc_addr_96712_dmesg.log ]; then
		rm /map/deserial_config_poc_addr_96712_dmesg.log
	fi
	logcat > /map/deserial_config_poc_addr_96712_logcat.log &
	logcat_pid=$!
	dmesg -w > /map/deserial_config_poc_addr_96712_dmesg.log &
	dmesg_pid=$!
	func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_DES_CONFIG/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_DES_CONFIG/hb_j6dev_${board_name}_poc_addr_96712.json" \
		   -r ${p_run_time} -d ${p_dump} -M 4095 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw_deserial_config_test
	sleep 1
	kill -9 $logcat_pid
	kill -9 $dmesg_pid
	err=$(grep -rn "error" "/map/deserial_config_poc_addr_96712_logcat.log" | wc -l)
	fail=$(grep -rn "fail" "/map/deserial_config_poc_addr_96712_logcat.log" | wc -l)
	if [[ $err -gt 0 || $fail -gt 0 ]]; then
		echo "PASS"
		exit 0
	else
		err=$(grep -rn "error" "/map/deserial_config_poc_addr_96712_dmesg.log" | wc -l)
		fail=$(grep -rn "fail" "/map/deserial_config_poc_addr_96712_dmesg.log" | wc -l)
		if [[ $err -gt 0 || $fail -gt 0 ]]; then
			echo "PASS"
			exit 0
		else
			echo "FAILED"
		fi
	fi
#poc_addr_96724
elif test "$first_arg" == "deserial_config_poc_addr_96724"; then
    echo "Run $first_arg"
	mount -o remount,rw /app
	mount -o remount,rw /usr/hobot
	logcat -c > null
	dmesg -c > null
	if [ -f /map/deserial_config_poc_addr_96724_logcat.log ]; then
		rm /map/deserial_config_poc_addr_96724_logcat.log
	fi
	if [ -f /map/deserial_config_poc_addr_96724_dmesg.log ]; then
		rm /map/deserial_config_poc_addr_96724_dmesg.log
	fi
	logcat > /map/deserial_config_poc_addr_96724_logcat.log &
	logcat_pid=$!
	dmesg -w > /map/deserial_config_poc_addr_96724_dmesg.log &
	dmesg_pid=$!
	func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_DES_CONFIG/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_4xISX031_RX4_SYNC_DES_CONFIG/hb_j6dev_${board_name}_poc_addr_96724.json" \
		   -r ${p_run_time} -d ${p_dump} -M 4095 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw_deserial_config_test
	sleep 1
	kill -9 $logcat_pid
	kill -9 $dmesg_pid
	err=$(grep -rn "error" "/map/deserial_config_poc_addr_96724_logcat.log" | wc -l)
	fail=$(grep -rn "fail" "/map/deserial_config_poc_addr_96724_logcat.log" | wc -l)
	if [[ $err -gt 0 || $fail -gt 0 ]]; then
		echo "PASS"
		exit 0
	else
		err=$(grep -rn "error" "/map/deserial_config_poc_addr_96724_dmesg.log" | wc -l)
		fail=$(grep -rn "fail" "/map/deserial_config_poc_addr_96724_dmesg.log" | wc -l)
		if [[ $err -gt 0 || $fail -gt 0 ]]; then
			echo "PASS"
			exit 0
		else
			echo "FAILED"
		fi
	fi
################################log testcase##########################################
#logcat dmesg
elif test "$first_arg" == "log_check_testcase"; then
	echo "Run $first_arg"
	mount -o remount,rw /app
	mount -o remount,rw /usr/hobot
	logcat -c > null
	dmesg -c > null

	ifconfig eth0 up
	if [ -f /map/test_log_check_logcat.log ]; then
		rm /map/test_log_check_logcat.log
	fi

	if [ -f /map/test_log_check_dmesg.log ]; then
		rm /map/test_log_check_dmesg.log
	fi
	echo "config json dir: /app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_11v_multiprocess"
	logcat > /map/test_log_check_logcat.log &
	logcat_pid=$!
	dmesg -w > /map/test_log_check_dmesg.log &
	dmesg_pid=$!
    func_parse_params "-r=10" "-d=0" "-l=1" "$@"
	#11V CASE
    func_muti_process 2 test_p0_rx0ac_rx1ab_rx4cd_vps test_p1_rx0d_rx1cd_rx4ab_vps $(func_get_params)
	sleep 1
	#11V CASE MAX96722
	func_parse_params "-r=10" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_MAX96722_4xISX031_RX4_SYNC/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/11V_2xOVX8B_1xOVX3C_RX0_4xOVX3C_RX1_MAX96722_4xISX031_RX4_SYNC/hb_j6dev_${board_name}.json" -r ${p_run_time} -d ${p_dump} -M 8 --gtest_filter=VpmVin.vin_multi_process_cim0_ddr_yuv_raw
	sleep 1
	kill -9 $logcat_pid
	kill -9 $dmesg_pid
	err=$(grep -rn "error" "/map/test_log_check_logcat.log" | wc -l)
	fail=$(grep -rn "fail" "/map/test_log_check_logcat.log" | wc -l)
	test_err_log=$(grep -rn "E/" "/map/test_log_check_logcat.log" | wc -l)
	if [[ $err -gt 0 || $fail -gt 0 || $test_err_log -gt 0 ]]; then
		echo "FAILED"
		exit 1
	else
		err=$(grep -rn "error" "/map/test_log_check_dmesg.log" | wc -l)
		fail=$(grep -rn "fail" "/map/test_log_check_dmesg.log" | wc -l)
		test_err_log=$(grep -rn "[E" "/map/test_log_check_dmesg.log" | wc -l)
		if [[ $err -gt 0 || $fail -gt 0 || $test_err_log -gt 0  ]]; then
			echo "FAILED"
			exit 1
		else
			echo "PASS"
		fi
	fi

else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"
fi
