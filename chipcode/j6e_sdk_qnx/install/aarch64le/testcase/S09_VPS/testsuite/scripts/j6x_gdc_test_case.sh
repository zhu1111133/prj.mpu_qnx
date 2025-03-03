#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
shift 1	#pop出第一个参数
#gdc case
if test "$first_arg" == "ddr_gdc0_1080p_j6_vapi"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback 

#vapi case

elif test "$first_arg" == "1v_ddr_gdc0_4k_rotate_0"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_4k_rotate_90/vpm_config.json" -G 90 -l ${p_loop} -d ${p_dump}\
    -U "/app/testcase/S09_VPS/testsuite/res/2160p_0_affine.json"	-w "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_4k_rotate_90"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_4k_rotate_90/vpm_config.json" -G 90 -l ${p_loop} -d ${p_dump}\
    -U "/app/testcase/S09_VPS/testsuite/res/2160p_90_affine.json"	-w "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback


elif test "$first_arg" == "1v_ddr_gdc0_1080p_rotate_0"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json" -m 1 -G 0 -l ${p_loop} -d ${p_dump}\
    -U "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json"	-w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_1080p_rotate_90"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p_rotate_90/vpm_config.json" -G 90 -l ${p_loop} -d ${p_dump}\
    -U "/app/testcase/S09_VPS/testsuite/res/1080p_90_affine.json"	-w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_1080p_rotate_180"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json" -G 180 -l ${p_loop} -d ${p_dump}\
    -U "/app/testcase/S09_VPS/testsuite/res/1080p_180_affine.json"	-w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_1080p_rotate_270"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p_rotate_90/vpm_config.json" -G 270 -l ${p_loop} -d ${p_dump}\
    -U "/app/testcase/S09_VPS/testsuite/res/1080p_270_affine.json"	-w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_720pto1080p"; then
	export GDC_BIN_IGNORE_ERROR_CHECK=1
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_720pto1080p/vpm_config.json"  -G 0 -l ${p_loop} -d ${p_dump}\
    -U "/app/testcase/S09_VPS/testsuite/res/720pto1080p_0_affine.json"	-w "/app/testcase/S09_VPS/testsuite/res/720p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_1920x1376_cylinder_custom0"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1920x1376/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} -U "/app/testcase/S09_VPS/testsuite/res/gdc_layout_cylinder_1080p.json" -w "/app/testcase/S09_VPS/testsuite/res/1920x1376.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_720p_custom0"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_720p_custom/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} -U "/app/testcase/S09_VPS/testsuite/res/camera_0_layout.json" -w "/app/testcase/S09_VPS/testsuite/res/720p_fisheye_0.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_test_custom0"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_test_custom/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} \
	-U "/app/testcase/S09_VPS/testsuite/res/camera_test_layout.json" -w "/app/testcase/S09_VPS/testsuite/res/720p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback


elif test "$first_arg" == "1v_ddr_gdc0_96x96_custom0"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_96x96_custom0/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} \
	-U "/app/testcase/S09_VPS/testsuite/res/camera_test_layout_96x96.json" -w "/app/testcase/S09_VPS/testsuite/res/720p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_720p_custom1"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_720p_custom/vpm_config.json" -G 180 -l ${p_loop} -d ${p_dump} -U "/app/testcase/S09_VPS/testsuite/res/camera_1_layout.json" -w "/app/testcase/S09_VPS/testsuite/res/720p_fisheye_1.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_720p_custom2"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_720p_custom/vpm_config.json" -G 90 -l ${p_loop} -d ${p_dump}  -U "/app/testcase/S09_VPS/testsuite/res/camera_2_layout.json" -w "/app/testcase/S09_VPS/testsuite/res/720p_fisheye_2.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback 

elif test "$first_arg" == "1v_ddr_gdc0_720p_custom3"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_720p_custom/vpm_config.json" -G 270 -l ${p_loop} -d ${p_dump} -U "/app/testcase/S09_VPS/testsuite/res/camera_3_layout.json" -w "/app/testcase/S09_VPS/testsuite/res/720p_fisheye_3.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_720p_custom_differ_size"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_720p_custom/vpm_config.json" -l ${p_loop} -d ${p_dump} --gtest_filter=VpmGdcTest.gdc_feedback_differ_size	

elif test "$first_arg" == "1v_ddr_gdc0_720p_custom_differ_size_service"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_720p_custom/vpm_config.json" -l ${p_loop} -d ${p_dump} --gtest_filter=VpmGdcTest.gdc_feedback_differ_size_service	
	
elif test "$first_arg" == "1v_ddr_gdc0_1080p_nocache"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p_nocache/vpm_config.json" -m 1 -G 0 -l ${p_loop} -d ${p_dump}\
    -U "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json"	-w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback_nocache

elif test "$first_arg" == "1v_ddr_gdc0_1080p_advance"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_process_adv
	
elif test "$first_arg" == "1v_ddr_gdc0_1080p_rotate_90_advance"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_1080p_rotate_90_advance/vpm_config.json"  \
	-U "/app/testcase/S09_VPS/testsuite/res/1080p_90_affine.json" -G 90 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv"  \
	--gtest_filter=VpmGdcTest.gdc_process_adv	
	
elif test "$first_arg" == "1v_ddr_gdc0_1080p_advance_user"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p_adv_user/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_process_adv_user

elif test "$first_arg" == "1v_cpe4_ddr_gdc0_advance_user_differ_size"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p_adv_user/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} \
	--gtest_filter=VpmGdcTest.gdc_process_adv_user_switch

elif test "$first_arg" == "1v_cpe4_ddr_gdc0_advance_user_com_buf"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p_adv_user/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} \
	--gtest_filter=VpmGdcTest.gdc_process_adv_user_common_buf

elif test "$first_arg" == "1v_cpe4_ddr_gdc0_advance_user_com_buf_two_plane"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p_adv_user/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} \
	--gtest_filter=VpmGdcTest.gdc_process_common_buf_two_plane_not_conti

elif test "$first_arg" == "1v_pipe1_ddr_gdc0_1080p_adv"; then
	echo "Run $first_arg"
	func_parse_params "-l=600" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_pipe1_ddr_gdc0_1080p_adv_service/vpm_config.json" -p 1 -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_process_adv

elif test "$first_arg" == "1v_pipe0_ddr_gdc0_1080p_adv"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_pipe0_ddr_gdc0_1080p_adv_service/vpm_config.json" -p 0 -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_process_adv

	
elif test "$first_arg" == "1v_pipe0_ddr_gdc0_1080p_adv_service"; then
	echo "Run $first_arg"
	echo 1  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_pipe0_ddr_gdc0_1080p_adv_service/vpm_config.json" -p 0 -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_process_adv
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	
elif test "$first_arg" == "1v_pipe1_ddr_gdc0_1080p_adv_service"; then
	echo "Run $first_arg"
	echo 1  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_pipe1_ddr_gdc0_1080p_adv_service/vpm_config.json" -p 1 -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_process_adv
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	
elif test "$first_arg" == "mp_2v_pipe01_ddr_gdc0_1080p_advance"; then
	echo "Run $first_arg"
	echo 1  > /sys/module/hobot_vio_common/parameters/vio_mp_en
	
	func_parse_params "-l=300" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_pipe0_ddr_gdc0_1080p_adv_service/vpm_config.json" -p 0 -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_process_adv &

	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_pipe1_ddr_gdc0_1080p_adv_service/vpm_config.json" -p 1 -G 0 -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpmGdcTest.gdc_process_adv
	
	echo 0  > /sys/module/hobot_vio_common/parameters/vio_mp_en

elif test "$first_arg" == "4v_ddr_gdc0_720p_custom"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_ddr_gdc0_720p_custom/vpm_config.json" -l ${p_loop} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmGdcTest.gdc_feedback_differ_pipe_custom
	
elif test "$first_arg" == "4v_ddr_gdc0_differ_size"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_ddr_gdc0_differ_size/vpm_config.json" -l ${p_loop} -d ${p_dump}  -M 15 \
	--gtest_filter=VpmGdcTest.gdc_feedback_differ_pipe_differ_size
elif test "$first_arg" == "gdc_ex_graphic_api_process_rotation180"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc_4k/vpm_config.json" -G 180 -l  ${p_loop}\
		-U "/app/testcase/S09_VPS/testsuite/res/2160p_0_affine.json" -w "/app/testcase/S09_VPS/testsuite/res/4k.yuv"\
        --gtest_filter=VpmGdcTest.gdc_ex_graphic_api_process
elif test "$first_arg" == "gdc_ex_common_api_process_rotation180"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc_4k/vpm_config.json" -G 180 -l  ${p_loop} \
		-U "/app/testcase/S09_VPS/testsuite/res/2160p_0_affine.json" -w "/app/testcase/S09_VPS/testsuite/res/4k.yuv"\
        --gtest_filter=VpmGdcTest.gdc_ex_common_api_process
#vpf case
elif test "$first_arg" == "hbn_ddr_gdc_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080p/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} -U "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json" -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe4_ddr_gdc0_m2m_pym4_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe4_ddr_gdc0_m2m_pym4_4k/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop}  \
	--gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "2v_cpe4_ddr_gdc0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe4_ddr_gdc0_1080p/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} -U "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json" -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
	--gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "2v_cpe4_ddr_gdc0_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe4_ddr_gdc0_mixsize/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} \
	--gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "4v_cpe4_ddr_pym4_gdc0_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_pym4_gdc0_mixsize/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} \
	--gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_ddr_gdc_1080x1920_r90"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc0_1080x1920_r90/vpm_config.json" -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} -U "/app/testcase/S09_VPS/testsuite/res/1080x1920_90_affine.json" -w "/app/testcase/S09_VPS/testsuite/res/1088x1920.yuv" \
	--gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_ddr_gdc_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_gdc_4k/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} -U "/app/testcase/S09_VPS/testsuite/res/2160p_0_affine.json" -w "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
	--gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_ddr_gdc_multi"; then #multi-process case
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	func_muti_process 6 hbn_ddr_gdc_4k hbn_ddr_gdc_4k hbn_ddr_gdc_4k hbn_ddr_gdc_1080p hbn_ddr_gdc_1080p hbn_ddr_gdc_1080p $(func_get_params)

elif test "$first_arg" == "8v_hbn_ddr_gdc_multi_killstart"; then #multi-process kill start case
	echo "Run $first_arg"
	func_parse_params "-G=0" "-l=30" "-d=0" "-kstart=1" "-kcnt=5" "$@"
	func_kill_start ${p_kill_cnt} 3000 8 hbn_ddr_gdc_4k hbn_ddr_gdc_4k hbn_ddr_gdc_1080p hbn_ddr_gdc_4k hbn_ddr_gdc_1080p hbn_ddr_gdc_4k hbn_ddr_gdc_1080p hbn_ddr_gdc_1080p $(func_get_params)

#   GDC STL TEST CASE
elif test "$first_arg" == "gdc_parity_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -F 1 -m 624 -f 14 -c 9 -s 25

elif test "$first_arg" == "gdc_dual_lockstep_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -F 1 -m 624 -f 14 -c 9 -s 26

elif test "$first_arg" == "gdc_sram_ecc_latent_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -F 1 -m 624 -f 14 -c 10 -s 0

elif test "$first_arg" == "gdc_sram_ecc_mission_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -F 1 -m 624 -f 14 -c 9 -s 19

elif test "$first_arg" == "gdc_int_misinfo_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -F 1 -m 624 -f 14 -c 9 -s 10

########## gdc perf test
elif test "$first_arg" == "1v_ddr_gdc0_1920x1536_to_1920x1536_custom"; then
	echo "Run $first_arg"
	export GDC_BIN_IGNORE_ERROR_CHECK=1
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_1920x1536_to_1920x1536_custom/vpm_config.json" -p 2 -M 4 -G 0 \
	-l ${p_loop} -d ${p_dump} -U "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_1920x1536_to_1920x1536_custom/gdc_layout.json" \
	-w "/app/testcase/S09_VPS/testsuite/res/1920_1536_nv12.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_1920x1200_to_1024x512_custom"; then
	echo "Run $first_arg"
	export GDC_BIN_IGNORE_ERROR_CHECK=1
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_1920x1200_to_1024x512_custom/vpm_config.json" -G 0 \
	-l ${p_loop} -d ${p_dump} -U "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_1920x1200_to_1024x512_custom/gdc_layout.json" \
	-w "/app/testcase/S09_VPS/testsuite/res/1920_1200_nv12.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_1920x1200_to_512x256_custom"; then
	echo "Run $first_arg"
	export GDC_BIN_IGNORE_ERROR_CHECK=1
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_1920x1200_to_512x256_custom/vpm_config.json" -G 0 \
	-l ${p_loop} -d ${p_dump} -U "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_1920x1200_to_512x256_custom/gdc_layout.json" \
	-w "/app/testcase/S09_VPS/testsuite/res/1920_1200_nv12.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_1920x1200_to_1920x1080_custom"; then
	echo "Run $first_arg"
	export GDC_BIN_IGNORE_ERROR_CHECK=1
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_1920x1200_to_1920x1080_custom/vpm_config.json" -G 0 \
	-l ${p_loop} -d ${p_dump} -U "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_1920x1200_to_1920x1080_custom/gdc_layout.json" \
	-w "/app/testcase/S09_VPS/testsuite/res/1920_1200_nv12.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_3840x2160_to_1920x1080_custom"; then
	echo "Run $first_arg"
	export GDC_BIN_IGNORE_ERROR_CHECK=1
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_3840x2160_to_1920x1080_custom/vpm_config.json" -G 0 \
	-l ${p_loop} -d ${p_dump} -U "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_3840x2160_to_1920x1080_custom/gdc_layout.json" \
	-w "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback

elif test "$first_arg" == "1v_ddr_gdc0_3840x2160_to_1024x512_custom"; then
	echo "Run $first_arg"
	export GDC_BIN_IGNORE_ERROR_CHECK=1
	func_parse_params "-l=30" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_3840x2160_to_1024x512_custom/vpm_config.json" -p 1 -M 2 -G 0 \
	-l ${p_loop} -d ${p_dump} -U "/app/testcase/S09_VPS/testsuite/cfg/1v_ddr_gdc0_3840x2160_to_1024x512_custom/gdc_layout.json" \
	-w "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
	--gtest_filter=VpmGdcTest.gdc_feedback
elif test "$first_arg" == "3v_ddr_gdc_custom_multi"; then #multi-process case
	echo "Run $first_arg"
	func_parse_params "-l=30" "-d=0" "$@"
	func_muti_process 3 1v_ddr_gdc0_3840x2160_to_1920x1080_custom 1v_ddr_gdc0_3840x2160_to_1024x512_custom 1v_ddr_gdc0_1920x1536_to_1920x1536_custom $(func_get_params)

else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"
fi
