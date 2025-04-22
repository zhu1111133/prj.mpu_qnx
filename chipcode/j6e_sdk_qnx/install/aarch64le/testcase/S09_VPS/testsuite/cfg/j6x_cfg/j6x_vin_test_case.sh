#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
shift 1	#pop出第一个参数
#vin node case

if test "$first_arg" == "1v_cpe0_sen_cim_ddr_raw_1080p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_1080p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_1080p/hb_j6dev.json" -p 0  -r 10 -d 1 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "1v_cpe0_sen_cim_ddr_raw_1280p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_1280p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_1280p/hb_j6dev.json" -p 0  -r 10 -d 1 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "1v_cpe0_sen_cim_ddr_raw_4k_dummy"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_4k_dummy/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_4k_dummy/hb_j6dev.json" -p 0  -r 10 -d 1 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "1v_cpe0_sen_cim_ddr_raw_4k_dummy_error"; then
    echo "Run $first_arg"
    export LD_LIBRARY_PATH=/app/testcase/S09_VPS/testsuite/res:$LD_LIBRARY_PATH
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_4k_dummy/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_raw_4k_dummy/hb_j6dev.json" -p 0  -r 10 -d 1 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "1v_cpe0_sen_cim_ddr_yuv_1536p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_yuv_1536p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_yuv_1536p/hb_j6dev.json" -p 0  -r 10 -d 1 --gtest_filter=VpmVin.vin_1v_yuv_cim0_ddr

elif test "$first_arg" == "1v_cpe0_sen_cim_ddr_raw_4k"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_4k/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_sen_cim_raw_4k/hb_j6dev.json" -p 0  -r 10 -d 1 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "1v_cpe1_sen_0820_cim1_ddr_set_fps"; then
	export CAM_CONFIG_SELECT=config_SENSING_F120_MAX9296
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_sen_0820_cim1_ddr_set_fps/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_sen_0820_cim1_ddr_set_fps/hb_j6dev.json" -p 0  -r 20 -d 0 -h 1 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_tp_cpe1_cim1_ddr"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe1_cim1_ddr/vpm_config.json" \
	   -p 0  -r 10 -d 1 -h 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "4v_tp_cpe1_cim1_ddr"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_tp_cpe1_cim1_ddr/vpm_config.json" \
	   -p 0  -r 20 -d 1 -h 0 -M 15 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "1v_tp_cpe1_cim1_yuv_ddr"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe1_cim1_yuv_ddr/vpm_config.json" \
	   -t 25 -p 0  -r 10 -d 1 -h 0 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "4v_tp_cpe1_cim1_ddr_multi_size"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_tp_cpe1_cim1_ddr_multi_size/vpm_config.json" \
	   -p 0  -r 20 -d 1 -h 0 -M 15 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "2v_cpe0_sen_cim_ddr_raw_4k"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_raw_4k/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_raw_4k/hb_j6dev.json" -p 0  -r 10 -d 1 -M 3 --gtest_filter=VpmVin.vin_2v_raw_cim0_ddr

elif test "$first_arg" == "2v_cpe0_sen_cim_ddr_raw_1080p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_raw_1080p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_raw_1080p/hb_j6dev.json" -p 0  -r 10 -d 1 -M 3 --gtest_filter=VpmVin.vin_2v_raw_cim0_ddr

elif test "$first_arg" == "2v_cpe0_sen_cim_ddr_raw_4k_1080p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_raw_4k_1080p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_raw_4k_1080p/hb_j6dev.json" -p 0  -r 10 -d 1 -M 3 --gtest_filter=VpmVin.vin_2v_raw_cim0_ddr

elif test "$first_arg" == "2v_cpe0_sen_cim_ddr_yuv_1536p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_yuv_1536p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_yuv_1536p/hb_j6dev.json" -p 0  -r 10 -d 1 -M 3 --gtest_filter=VpmVin.vin_2v_yuv_cim0_ddr

elif test "$first_arg" == "2v_cpe0_sen_cim_ddr_raw_4k_yuv_1536p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_raw_4k_yuv_1536p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_raw_4k_yuv_1536p/hb_j6dev.json" -p 0  -r 10 -d 1 -M 3 --gtest_filter=VpmVin.vin_2v_raw_yuv_cim0_ddr

elif test "$first_arg" == "2v_cpe0_sen_cim_ddr_raw_1080p_yuv_1536p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_raw_1080p_yuv_1536p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_raw_1080p_yuv_1536p/hb_j6dev.json" -p 0  -r 10 -d 1 -M 3 --gtest_filter=VpmVin.vin_2v_raw_yuv_cim0_ddr

elif test "$first_arg" == "2v_2rx_cpe0_sen_cim_ddr_raw_4k_1080p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_2rx_sen_cim_raw_4k_1080p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_2rx_sen_cim_raw_4k_1080p/hb_j6dev.json" -p 0  -r 10 -d 1 -M 3 --gtest_filter=VpmVin.vin_2v_raw_cim0_ddr

elif test "$first_arg" == "2v_2rx_cpe0_sen_cim_ddr_raw_4k_yuv_1536p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_2rx_sen_cim_raw_1080p_yuv_1536p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_2rx_sen_cim_raw_4k_yuv_1536p/hb_j6dev.json" -p 0  -r 10 -d 1 -M 3 --gtest_filter=VpmVin.vin_2v_raw_yuv_cim0_ddr

elif test "$first_arg" == "test_max_dphy_speed"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_3v_sen_cim_raw_max_dphy_speed/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_3v_sen_cim_raw_max_dphy_speed/hb_j6dev.json" -p 0  -r 10 -d 1 -M 7 --gtest_filter=VpmVin.vin_multi_raw_cim0_ddr

elif test "$first_arg" == "4v_cpe0_sen_cim_ddr_raw_1080p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_1080p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_1080p/hb_j6dev.json" -p 0  -r 10 -d 1 -M 15 --gtest_filter=VpmVin.vin_multi_raw_cim0_ddr

elif test "$first_arg" == "4v_2rx_cpe0_sen_cim_ddr_raw_1080p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_2rx_sen_cim_raw_1080p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_2rx_sen_cim_raw_1080p/hb_j6dev.json" -p 0  -r 10 -d 1 -M 15 --gtest_filter=VpmVin.vin_multi_raw_cim0_ddr

elif test "$first_arg" == "4v_cpe0_sen_cim_ddr_yuv_1536p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_yuv_1536p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_yuv_1536p/hb_j6dev.json" -p 0  -r 10 -d 1 -M 15 --gtest_filter=VpmVin.vin_multi_yuv_cim0_ddr

elif test "$first_arg" == "4v_2rx_cpe0_sen_cim_ddr_yuv_1536p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_2rx_sen_cim_yuv_1536p/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_2rx_sen_cim_yuv_1536p/hb_j6dev.json" -p 0  -r 10 -d 1 -M 15 --gtest_filter=VpmVin.vin_multi_yuv_cim0_ddr

elif test "$first_arg" == "4v_cpe1_sen_x3c_cim1_ddr"; then
	# export CAM_CONFIG_SELECT=config_SENSING_F216_MAX96712
	# 96724
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_sen_x3c_cim1_ddr/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_sen_x3c_cim1_ddr/hb_j6dev.json" -p 0  -r 60 -d 1 -M 15 --gtest_filter=VpmVin.vin_multi_cim_ddr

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
	   -c "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_sen_x3c_cim1_ddr/hb_j6dev.json" -p 0  -r 20 -d 1 -M 1 --gtest_filter=VpmVin.vin_multi_cim_ddr

elif test "$first_arg" == "sync_4v_cpe0_sen_cim_ddr_raw_1080p"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sync_4v_sen_cim_raw_4k/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sync_4v_sen_cim_raw_4k/hb_j6dev.json" -r 10 -d 0 -M 15 --gtest_filter=VpmVin.vin_sync_raw_cim0_ddr

elif test "$first_arg" == "7v_2rx_raw_sync"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_7v_sen_raw_2rx_sync/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_7v_sen_raw_2rx_sync/hb_j6dev.json" -r 10 -d 0 -M 127 --gtest_filter=VpmVin.vin_multi_sync_raw_cim0_ddr

elif test "$first_arg" == "imx728_raw_4k_test"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_imx728/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_imx728/hb_j6dev.json" -p 0 -r 10 -d 1 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "ovx5b_yuv_1944p_test"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_ovx5b/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_ovx5b/hb_j6dev.json" -p 0 -r 10 -d 1 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "ovx8b_raw_4k_test"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_ovx8b/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_ovx8b/hb_j6dev.json" -p 0 -r 10 -d 1 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "ovx8b_raw_1080p_crop_test"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_ovx8b_crop/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_ovx8b_crop/hb_j6dev.json" -p 0 -r 10 -d 1 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "ovx3c_raw_1080p_sync_long_time_test"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_ovx3c_sync_long_time/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_cim_ovx3c_sync_long_time/hb_j6dev.json" -p 0 -r 86400 -d 1 --gtest_filter=VpmVin.vin_multi_sync_raw_cim0_ddr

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

elif test "$first_arg" == "test_hbn_camera_destory_after_attach_des"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_destory_after_attach_des

elif test "$first_arg" == "test_hbn_camera_destory_after_attach_vin"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_dummy_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_dummy_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_destory_after_attach_vin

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
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_parse_emb

elif test "$first_arg" == "test_hbn_camera_read_register"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_read_register

elif test "$first_arg" == "test_hbn_camera_change_fps"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_sensor_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_camera_change_fps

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

elif test "$first_arg" == "test_hbn_deserial_destory_after_attach_vin"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_deserial_destory_after_attach_vin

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

elif test "$first_arg" == "test_hbn_txser_destory_after_attach_vin"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_api_test/hb_j6dev.json" --gtest_filter=VpmVin.test_hbn_txser_destory_after_attach_vin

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
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_hot_plug/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_hot_plug/hb_j6dev.json" -p 0 -d 1 -r 10 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "test_camera_linear_ae_control"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_linear_ae_control/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_linear_ae_control/hb_j6dev.json" -p 0 -d 1 -r 10 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "test_camera_vcon_change_attr"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_vcon_change_attr/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_vcon_change_attr/hb_j6dev.json" -p 0 -d 1 -r 10 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "test_camera_ov2311"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_camera_ov2311/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_camera_ov2311/hb_j6dev.json" -p 0 -d 1 -r 60 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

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
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_sen_ovx8b_binning/hb_j6dev.json" -p 0 -d 1 -r 20 -M 3 --gtest_filter=VpmVin.vin_1v_raw_cim0_ddr

elif test "$first_arg" == "hbn_2v_time_compensate"; then
    echo "Run $first_arg"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_time_compensate/vpm_config.json" \
           -c "/app/testcase/S09_VPS/testsuite/cfg/j6x_cfg/hbn_2v_time_compensate/hb_j6dev.json" -p 0 -d 1 -r 10 -M 3 --gtest_filter=VpmVin.camera_2v_time_compensate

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

elif test "$first_arg" == "test_camera_dev_node "; then
    echo "Run $first_arg"
	sh $PWD/lsdev.sh


else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"
fi
