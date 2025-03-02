#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
shift 1	#pop出第一个参数

############################################################## VAPI sticth case ####################################################################
if test "$first_arg" == "4v_cpe4_ddr_stitch_apa"; then
	echo "Run $first_arg"
	#set default parameter & update parameter
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 4v_cpe4_ddr_stitch_apa
	fi
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_apa/stitch_config.json" -r ${p_run_time} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmSthTest.vpf_sth_vapi_test

#	--gtest_output=xml:${OUTPUT_DIR_PREFIX}output/vps_$1_test_result.xml
elif test "$first_arg" == "4v_cpe4_ddr_stitch_muti_thread_test"; then
	func_parse_params "-l=10" "-d=0" "$@"
	threads_cfg=(
		"/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_4k/stitch_config.json;"
		"/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_1080p/stitch_config.json;"
		"/app/testcase/S09_VPS/testsuite/cfg/2v_cpe4_ddr_stitch_4k/stitch_config.json;"
		"/app/testcase/S09_VPS/testsuite/cfg/3v_cpe4_ddr_stitch_1080p/stitch_config.json"
	)
	for element in "${threads_cfg[@]}"
	do
		threads_cfg_str+="$element"
	done
	echo ${threads_cfg_str}
	${COMMON_DIR}vpm_gtest -r ${p_run_time} -l ${p_loop} -d ${p_dump} -m ${p_md5_check} -s ${threads_cfg_str} --gtest_filter=VpmSthTest.vpf_sth_vapi_muti_thread_test

elif test "$first_arg" == "2v_cpe4_ddr_stitch_minsize"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe4_ddr_stitch_minsize/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "10v_cpe4_ddr_stitch_minsize"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 5 2v_cpe4_ddr_stitch_minsize 2v_cpe4_ddr_stitch_minsize 2v_cpe4_ddr_stitch_minsize 2v_cpe4_ddr_stitch_minsize 2v_cpe4_ddr_stitch_minsize $(func_get_params)

elif test "$first_arg" == "2v_cpe4_ddr_stitch_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe4_ddr_stitch_480p/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "2v_cpe4_ddr_stitch_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe4_ddr_stitch_720p/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "2v_cpe4_ddr_stitch_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe4_ddr_stitch_1080p/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "2v_cpe4_ddr_stitch_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe4_ddr_stitch_4k/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "3v_cpe4_ddr_stitch_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/3v_cpe4_ddr_stitch_480p/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "3v_cpe4_ddr_stitch_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/3v_cpe4_ddr_stitch_720p/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "3v_cpe4_ddr_stitch_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/3v_cpe4_ddr_stitch_1080p/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "3v_cpe4_ddr_stitch_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/3v_cpe4_ddr_stitch_4k/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "4v_cpe4_ddr_stitch_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_480p/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "4v_cpe4_ddr_stitch_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_720p/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "4v_cpe4_ddr_stitch_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_1080p/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "4v_cpe4_ddr_stitch_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_4k/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "4v_cpe4_ddr_stitch_4k_md5"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_4k/stitch_config.json" -K "08cf66f9b330c9ccca0423227b3fcc1d" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "4v_cpe4_ddr_stitch_4k_bmode0"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_4k_bmode0/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "4v_cpe4_ddr_stitch_4k_bmode1"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_4k_bmode1/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "4v_cpe4_ddr_stitch_4k_bmode2"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_4k_bmode2/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "4v_cpe4_ddr_stitch_4k_bmode3"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_4k_bmode3/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test

elif test "$first_arg" == "4v_cpe4_ddr_stitch_4k_bmode5"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_4k_bmode5/stitch_config.json" -l ${p_loop} -r ${p_run_time} -d ${p_dump}  --gtest_filter=VpmSthTest.vpf_sth_vapi_test


elif test "$first_arg" == "4v_cpe4_ddr_gdc_stitch_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_gdc_stitch_4k/vpm_config.json" -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_gdc_stitch_4k/stitch_config.json" \
	-d ${p_dump} -r ${p_run_time}  -M 15 -G 0  --gtest_filter=VpmStitchTest.gdc_stitch_4in1_process

elif test "$first_arg" == "4v_cpe4_ddr_gdc_stitch_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_gdc_stitch_1080p/vpm_config.json" -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_gdc_stitch_1080p/stitch_config.json" \
	-d ${p_dump} -r ${p_run_time}  -M 15 -G 0  --gtest_filter=VpmStitchTest.gdc_stitch_4in1_process

elif test "$first_arg" == "4v_cpe4_ddr_gdc_stitch_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_gdc_stitch_720p/vpm_config.json" -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_gdc_stitch_720p/stitch_config.json" \
	-d ${p_dump} -r ${p_run_time}  -M 15 -G 0  --gtest_filter=VpmStitchTest.gdc_stitch_4in1_process



#########################多进程测试
elif test "$first_arg" == "mp_8v_cpe4_ddr_stitch_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 2 4v_cpe4_ddr_stitch_480p 4v_cpe4_ddr_stitch_480p $(func_get_params)

elif test "$first_arg" == "mp_8v_cpe4_ddr_stitch_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 2 4v_cpe4_ddr_stitch_720p 4v_cpe4_ddr_stitch_720p $(func_get_params)

elif test "$first_arg" == "mp_8v_cpe4_ddr_stitch_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 2 4v_cpe4_ddr_stitch_1080p 4v_cpe4_ddr_stitch_1080p $(func_get_params)

elif test "$first_arg" == "mp_8v_cpe4_ddr_stitch_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 2 4v_cpe4_ddr_stitch_4k 4v_cpe4_ddr_stitch_4k $(func_get_params)

elif test "$first_arg" == "mp_8v_cpe4_ddr_stitch_apa"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 2 4v_cpe4_ddr_stitch_apa 4v_cpe4_ddr_stitch_apa $(func_get_params)

elif test "$first_arg" == "mp_12v_cpe4_ddr_stitch_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 3 4v_cpe4_ddr_stitch_480p 4v_cpe4_ddr_stitch_480p 4v_cpe4_ddr_stitch_480p $(func_get_params)

elif test "$first_arg" == "mp_12v_cpe4_ddr_stitch_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 3 4v_cpe4_ddr_stitch_720p 4v_cpe4_ddr_stitch_720p 4v_cpe4_ddr_stitch_720p $(func_get_params)

elif test "$first_arg" == "mp_12v_cpe4_ddr_stitch_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 3 4v_cpe4_ddr_stitch_1080p 4v_cpe4_ddr_stitch_1080p 4v_cpe4_ddr_stitch_1080p $(func_get_params)

elif test "$first_arg" == "mp_12v_cpe4_ddr_stitch_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 3 4v_cpe4_ddr_stitch_4k 4v_cpe4_ddr_stitch_4k 4v_cpe4_ddr_stitch_4k $(func_get_params)

elif test "$first_arg" == "mp_12v_cpe4_ddr_stitch_apa"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 3 4v_cpe4_ddr_stitch_apa 4v_cpe4_ddr_stitch_apa 4v_cpe4_ddr_stitch_apa $(func_get_params)

elif test "$first_arg" == "mp_16v_cpe4_ddr_stitch_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 4 4v_cpe4_ddr_stitch_480p 4v_cpe4_ddr_stitch_480p 4v_cpe4_ddr_stitch_480p 4v_cpe4_ddr_stitch_480p $(func_get_params)

elif test "$first_arg" == "mp_16v_cpe4_ddr_stitch_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 4 4v_cpe4_ddr_stitch_720p 4v_cpe4_ddr_stitch_720p 4v_cpe4_ddr_stitch_720p 4v_cpe4_ddr_stitch_720p $(func_get_params)

elif test "$first_arg" == "mp_16v_cpe4_ddr_stitch_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 4 4v_cpe4_ddr_stitch_1080p 4v_cpe4_ddr_stitch_1080p 4v_cpe4_ddr_stitch_1080p 4v_cpe4_ddr_stitch_1080p $(func_get_params)

elif test "$first_arg" == "mp_16v_cpe4_ddr_stitch_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 4 4v_cpe4_ddr_stitch_4k 4v_cpe4_ddr_stitch_4k 4v_cpe4_ddr_stitch_4k 4v_cpe4_ddr_stitch_4k $(func_get_params)

elif test "$first_arg" == "mp_16v_cpe4_ddr_stitch_apa"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 4 4v_cpe4_ddr_stitch_apa 4v_cpe4_ddr_stitch_apa 4v_cpe4_ddr_stitch_apa 4v_cpe4_ddr_stitch_apa $(func_get_params)

elif test "$first_arg" == "mp_16v_cpe4_ddr_stitch_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 4 4v_cpe4_ddr_stitch_480p 4v_cpe4_ddr_stitch_720p 4v_cpe4_ddr_stitch_1080p 4v_cpe4_ddr_stitch_4k $(func_get_params)



#固定增加一个kill start测试用例
elif test "$first_arg" == "mp_16v_cpe4_ddr_stitch_apa_killstart"; then #多进程 kill start测试
	echo "Run $first_arg"
	func_parse_params "-G=0" "-l=10" "-d=0" "-kstart=1" "-kcnt=30" "$@"
	func_kill_start ${p_kill_cnt} 3000 4 4v_cpe4_ddr_stitch_apa 4v_cpe4_ddr_stitch_apa 4v_cpe4_ddr_stitch_apa 4v_cpe4_ddr_stitch_apa $(func_get_params)

elif test "$first_arg" == "mp_16v_cpe4_ddr_stitch_mixsize_killstart"; then #多进程 kill start测试
	echo "Run $first_arg"
	func_parse_params "-G=0" "-l=10" "-d=0" "-kstart=1" "-kcnt=30" "$@"
	func_kill_start ${p_kill_cnt} 3000 4 4v_cpe4_ddr_stitch_480p 4v_cpe4_ddr_stitch_720p 4v_cpe4_ddr_stitch_1080p 4v_cpe4_ddr_stitch_4k $(func_get_params)


############################################################## 使用内部输出 buffer case ####################################################################
elif test "$first_arg" == "4v_cpe4_ddr_stitch_apa_interbuf"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 4v_cpe4_ddr_stitch_apa_interbuf
	fi
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_apa/stitch_config.json" -r ${p_run_time} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmSthTest.vpf_sth_vapi_test_with_internal_obuf


elif test "$first_arg" == "2v_cpe4_ddr_stitch_1080p_interbuf"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 2v_cpe4_ddr_stitch_1080p_interbuf
	fi
	${COMMON_DIR}vpm_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe4_ddr_stitch_1080p/stitch_config.json" -r ${p_run_time} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmSthTest.vpf_sth_vapi_test_with_internal_obuf


############################################################## HBN API sticth case ####################################################################
elif test "$first_arg" == "hbn_4v_cpe4_ddr_stitch_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 hbn_4v_cpe4_ddr_stitch_480p
	else
		${COMMON_DIR}vpm_gtest -v  "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_stitch_480p/vpm_config.json" -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_480p/stitch_config.json" -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} --gtest_filter=VpmSthTest.vpf_sth_hbn_test
	fi

elif test "$first_arg" == "hbn_4v_cpe4_ddr_stitch_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v  "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_stitch_720p/vpm_config.json" -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_stitch_720p/stitch_config.json" -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} --gtest_filter=VpmSthTest.vpf_sth_hbn_test

elif test "$first_arg" == "hbn_4v_cpe4_ddr_stitch_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v  "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_stitch_1080p/vpm_config.json" -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_stitch_1080p/stitch_config.json" -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} --gtest_filter=VpmSthTest.vpf_sth_hbn_test

elif test "$first_arg" == "hbn_4v_cpe4_ddr_stitch_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v  "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_stitch_4k/vpm_config.json" -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_stitch_4k/stitch_config.json" -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} --gtest_filter=VpmSthTest.vpf_sth_hbn_test

elif test "$first_arg" == "hbn_4v_cpe4_ddr_stitch_apa"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -v  "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_stitch_apa/vpm_config.json" -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_stitch_apa/stitch_config.json" -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} --gtest_filter=VpmSthTest.vpf_sth_hbn_test


elif test "$first_arg" == "hbn_4v_cpe4_ddr_gdc_bind_stitch_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 hbn_4v_cpe4_ddr_gdc_bind_stitch_720p
	else
		${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_720p/vpm_config.json" -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" --gtest_filter=VpmSthTest.vpf_gdc_bind_sth_test
	fi
elif test "$first_arg" == "hbn_4v_cpe4_ddr_gdc_bind_stitch_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 hbn_4v_cpe4_ddr_gdc_bind_stitch_1080p
	else
		${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" --gtest_filter=VpmSthTest.vpf_gdc_bind_sth_test
	fi

elif test "$first_arg" == "hbn_4v_cpe4_ddr_gdc_bind_stitch_4k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 hbn_4v_cpe4_ddr_gdc_bind_stitch_4k
	else
		${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_4k/vpm_config.json" -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" --gtest_filter=VpmSthTest.vpf_gdc_bind_sth_test
	fi

elif test "$first_arg" == "hbn_4v_cpe4_ddr_gdc_bind_stitch_720p_abnormal"; then		#测试flow模式下的异常场景
	echo "Run $first_arg"
	export ENV_STITCH_ABNORMAL_TEST=1
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 hbn_4v_cpe4_ddr_gdc_bind_stitch_720p
	else
		${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_720p/vpm_config.json" -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" --gtest_filter=VpmSthTest.vpf_gdc_bind_sth_test
	fi
elif test "$first_arg" == "hbn_4v_cpe4_ddr_gdc_bind_stitch_1080p_abnormal"; then		#测试flow模式下的异常场景
	echo "Run $first_arg"
	export ENV_STITCH_ABNORMAL_TEST=1
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 hbn_4v_cpe4_ddr_gdc_bind_stitch_1080p
	else
		${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" --gtest_filter=VpmSthTest.vpf_gdc_bind_sth_test
	fi

elif test "$first_arg" == "hbn_4v_cpe4_ddr_gdc_bind_stitch_4k_abnormal"; then		#测试flow模式下的异常场景
	echo "Run $first_arg"
	export ENV_STITCH_ABNORMAL_TEST=1
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 hbn_4v_cpe4_ddr_gdc_bind_stitch_4k
	else
		${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_4k/vpm_config.json" -l ${p_loop} -d ${p_dump} -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" --gtest_filter=VpmSthTest.vpf_gdc_bind_sth_test
	fi

elif test "$first_arg" == "hbn_4v_cpe4_ddr_gdc_bind_stitch_apa"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	if [[ $p_kill_start -ne 0 ]]; then
		func_kill_start ${p_kill_cnt} 3000 1 hbn_4v_cpe4_ddr_gdc_bind_stitch_apa
	else
		${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_apa/vpm_config.json" -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_apa/stitch_config.json" -l ${p_loop} -d ${p_dump} --gtest_filter=VpmSthTest.vpf_gdc_bind_sth_apa
	fi

elif test "$first_arg" == "hbn_mp_16v_cpe4_ddr_stitch_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 4 hbn_4v_cpe4_ddr_stitch_480p hbn_4v_cpe4_ddr_stitch_720p hbn_4v_cpe4_ddr_stitch_1080p hbn_4v_cpe4_ddr_stitch_4k $(func_get_params)

elif test "$first_arg" == "hbn_mp_16v_cpe4_ddr_gdc_bind_stitch_mixsize"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	func_muti_process 4 hbn_4v_cpe4_ddr_gdc_bind_stitch_apa hbn_4v_cpe4_ddr_gdc_bind_stitch_720p hbn_4v_cpe4_ddr_gdc_bind_stitch_1080p hbn_4v_cpe4_ddr_gdc_bind_stitch_4k $(func_get_params)


############################################################## API接口测试 ##############################################################
elif test "$first_arg" == "api_test_hb_videostitch_init"; then 
	echo "Run $first_arg"
	func_parse_params "-l=10" "$@"
	${COMMON_DIR}vpm_api_gtest -l ${p_loop} --gtest_filter=VpmSthApiTest.api_test_hb_videostitch_init

elif test "$first_arg" == "api_test_hb_videostitch_deinit"; then 
	echo "Run $first_arg"
	func_parse_params "-l=10" "$@"
	${COMMON_DIR}vpm_api_gtest -l ${p_loop} --gtest_filter=VpmSthApiTest.api_test_hb_videostitch_deinit

elif test "$first_arg" == "api_test_hb_videostitch_calc_outbuf_size"; then 
	echo "Run $first_arg"
	func_parse_params "-l=10" "$@"
	${COMMON_DIR}vpm_api_gtest -l ${p_loop} --gtest_filter=VpmSthApiTest.api_test_hb_videostitch_calc_outbuf_size
elif test "$first_arg" == "api_test_hb_videostitch_cgp_size"; then 
	echo "Run $first_arg"
	func_parse_params "-l=10" "$@"
	${COMMON_DIR}vpm_api_gtest -l ${p_loop} --gtest_filter=VpmSthApiTest.api_test_hb_videostitch_cgp_size
elif test "$first_arg" == "api_test_hb_videostitch_set_cfg"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "$@"
	${COMMON_DIR}vpm_api_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_4k/stitch_config.json" -l ${p_loop} --gtest_filter=VpmSthApiTest.api_test_hb_videostitch_set_cfg
elif test "$first_arg" == "api_test_hb_videostitch_blending_process"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "$@"
	${COMMON_DIR}vpm_api_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_4k/stitch_config.json" -l ${p_loop} --gtest_filter=VpmSthApiTest.api_test_hb_videostitch_blending_process

elif test "$first_arg" == "api_test_hb_videostitch_releaseframe"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "$@"
	${COMMON_DIR}vpm_api_gtest -s "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_4k/stitch_config.json" -l ${p_loop} --gtest_filter=VpmSthApiTest.api_test_hb_videostitch_releaseframe



elif test "$first_arg" == "hbn_4v_sen_cim_raw_isp0_pym0_stitch_bind_1080p_ovx3c"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_stitch_bind_1080p_ovx3c/vpm_config.json" \
	   -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_stitch_bind_1080p_ovx3c/stitch_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_stitch_bind_1080p_ovx3c/hb_j6dev.json" -p 0  -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth

elif test "$first_arg" == "hbn_4v_sen_cim_raw_isp0_pym0_gdc_stitch_bind_ovx3c"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_gdc_stitch_bind_ovx3c/vpm_config.json" \
	   -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_gdc_stitch_bind_ovx3c/stitch_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_raw_isp0_pym0_gdc_stitch_bind_ovx3c/hb_j6dev.json" -p 0  -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth

elif test "$first_arg" == "hbn_4v_sen_cim_yuv_pym0_stitch_bind_1080p_isx031"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_yuv_pym0_stitch_bind_1080p_isx031/vpm_config.json" \
	    -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_yuv_pym0_stitch_bind_1080p_isx031/stitch_config.json" \
		-c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_yuv_pym0_stitch_bind_1080p_isx031/hb_j6dev.json" -p 0  -r ${p_run_time} -d ${p_dump}  -X ${p_vio_start_stop}\
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth

elif test "$first_arg" == "hbn_4v_sen_cim_yuv_pym0_gdc_stitch_bind_isx031"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_yuv_pym0_gdc_stitch_bind_isx031/vpm_config.json" \
	   -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_yuv_pym0_gdc_stitch_bind_isx031/stitch_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_yuv_pym0_gdc_stitch_bind_isx031/hb_j6dev.json" -p 0  -r ${p_run_time} -d ${p_dump}  -X ${p_vio_start_stop}\
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth

elif test "$first_arg" == "hbn_2v_sen_cim_yuv_pym0_stitch_bind_1080p_isx031"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_yuv_pym0_stitch_bind_1080p_isx031/vpm_config.json" \
	   -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_yuv_pym0_stitch_bind_1080p_isx031/stitch_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_yuv_pym0_stitch_bind_1080p_isx031/hb_j6dev.json" -p 0  -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth

elif test "$first_arg" == "hbn_4v_tp_cim_raw_isp0_pym0_stitch_bind"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_tp_cim_raw_isp0_pym0_stitch_bind/vpm_config.json" \
	   -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_tp_cim_raw_isp0_pym0_stitch_bind/stitch_config.json"  -p 0 -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth

elif test "$first_arg" == "hbn_4v_tp_cim_raw_isp0_pym0_gdc_stitch_bind"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_tp_cim_raw_isp0_pym0_gdc_stitch_bind/vpm_config.json" \
       -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_tp_cim_raw_isp0_pym0_gdc_stitch_bind/stitch_config.json" -p 0  -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth

elif test "$first_arg" == "hbn_2v_tp_cim_raw_isp0_pym0_stitch_bind"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_tp_cim_raw_isp0_pym0_stitch_bind/vpm_config.json" \
	   -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_tp_cim_raw_isp0_pym0_stitch_bind/stitch_config.json" -p 0  -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth


elif test "$first_arg" == "hbn_2v_tp_cim_raw_isp0_pym0_gdc_stitch_bind"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_tp_cim_raw_isp0_pym0_gdc_stitch_bind/vpm_config.json" \
	   -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_tp_cim_raw_isp0_pym0_gdc_stitch_bind/stitch_config.json" -p 0  -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth

elif test "$first_arg" == "hbn_4v_sen_cim_yuv_pym0_gdc_stitch_idu_bind_isx031"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_yuv_pym0_gdc_stitch_idu_bind_isx031/vpm_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_yuv_pym0_gdc_stitch_idu_bind_isx031/hb_j6dev.json" \
	   -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_sen_cim_yuv_pym0_gdc_stitch_idu_bind_isx031/stitch_config.json" -p 0  -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth

elif test "$first_arg" == "hbn_2v_tp_cim_raw_isp0_pym0_gdc_stitch_idu_bind"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_tp_cim_raw_isp0_pym0_gdc_stitch_idu_bind/vpm_config.json" \
	   -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_tp_cim_raw_isp0_pym0_gdc_stitch_idu_bind/stitch_config.json" -p 0  -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth

elif test "$first_arg" == "hbn_2v_tp_cim_raw_isp0_pym0_stitch_idu_bind"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_tp_cim_raw_isp0_pym0_stitch_idu_bind/vpm_config.json" \
	   -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_tp_cim_raw_isp0_pym0_stitch_idu_bind/stitch_config.json" -p 0  -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth

elif test "$first_arg" == "hbn_4v_tp_cim_raw_isp0_pym0_gdc_stitch_idu_bind"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_tp_cim_raw_isp0_pym0_gdc_stitch_idu_bind/vpm_config.json" \
	   -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_tp_cim_raw_isp0_pym0_gdc_stitch_idu_bind/stitch_config.json" -p 0  -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth

elif test "$first_arg" == "hbn_4v_tp_cim_raw_isp0_pym0_stitch_idu_bind"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_tp_cim_raw_isp0_pym0_stitch_idu_bind/vpm_config.json" \
	   -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_tp_cim_raw_isp0_pym0_stitch_idu_bind/stitch_config.json" -p 0  -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth

elif test "$first_arg" == "hbn_2v_sen_cim_yuv_pym0_stitch_idu_bind_isx031"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
       ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_yuv_pym0_stitch_idu_bind_isx031/vpm_config.json" \
	   -s "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_yuv_pym0_stitch_idu_bind_isx031/stitch_config.json" \
	   -c "/app/testcase/S09_VPS/testsuite/cfg/hbn_2v_sen_cim_yuv_pym0_stitch_idu_bind_isx031/hb_j6dev.json" -p 0  -r ${p_run_time} -d ${p_dump} \
	--gtest_filter=VpmSthTest.vpf_scenario_bind_sth
elif test "$first_arg" == "vpm_sth_suspend_test"; then
	echo "Run $first_arg"
	${COMMON_DIR}vpm_gtest  -l 10 --gtest_filter=VpmSthSuspendTest.vpm_sth_suspend_test



#   STL TEST CASE
elif test "$first_arg" == "stitch_sram_mission_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 3 -s 0
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 3 -s 1
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 3 -s 2
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 3 -s 3
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 3 -s 4
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 3 -s 5

elif test "$first_arg" == "stitch_sram_latent_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 4 -s 0
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 4 -s 1
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 4 -s 2
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 4 -s 3
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 4 -s 4
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 4 -s 5
elif test "$first_arg" == "stitch_dual_core_comparision_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 5 -s 0
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 5 -s 1
elif test "$first_arg" == "stitch_wdma_crc_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 6 -s 0
elif test "$first_arg" == "stitch_rdma_crc_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	func_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 8 -s 0
elif test "$first_arg" == "stitch_parity_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	func_mcu_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 7 -s 0
	func_mcu_stl_inject ${p_loop} 1 -m 303 -f 14 -F 1 -c 7 -s 1


#  HL API  TEST CASE
elif test "$first_arg" == "4v_cpe4_ddr_stitch_ex_graphic_buf"; then
	echo "Run $first_arg"
	#set default parameter & update parameter
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -r ${p_run_time} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmSthTest.sth_ex_graphic_buf_api_process

elif test "$first_arg" == "4v_cpe4_ddr_stitch_ex_common_buf"; then
	echo "Run $first_arg"
	#set default parameter & update parameter
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -r ${p_run_time} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmSthTest.sth_ex_common_buf_api_process

elif test "$first_arg" == "4v_cpe4_ddr_stitch_ex_buf_muti_thread_test"; then
	echo "Run $first_arg"
	#set default parameter & update parameter
	func_parse_params "-l=1" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest -r ${p_run_time} -l ${p_loop} -d ${p_dump} --gtest_filter=VpmSthTest.sth_ex_buf_muti_thread_test

elif test "$first_arg" == "mp_16v_cpe4_ddr_stitch_ex_killstart"; then #多进程 kill start测试
	echo "Run $first_arg"
	func_parse_params "-G=0" "-l=10" "-d=0" "-kstart=1" "-kcnt=30" "$@"
	func_kill_start ${p_kill_cnt} 3000 4 4v_cpe4_ddr_stitch_ex_graphic_buf 4v_cpe4_ddr_stitch_ex_common_buf 4v_cpe4_ddr_stitch_ex_common_buf 4v_cpe4_ddr_stitch_ex_buf_muti_thread_test $(func_get_params)

elif test "$first_arg" == "mp_20v_cpe4_ddr_stitch_vapi_mix_ex_killstart"; then #多进程 kill start测试
	echo "Run $first_arg"
	func_parse_params "-G=0" "-l=10" "-d=0" "-kstart=1" "-kcnt=30" "$@"
	func_kill_start ${p_kill_cnt} 3000 5 4v_cpe4_ddr_stitch_ex_graphic_buf 4v_cpe4_ddr_stitch_ex_common_buf 4v_cpe4_ddr_stitch_480p 4v_cpe4_ddr_stitch_720p 4v_cpe4_ddr_stitch_1080p $(func_get_params)

############################################################## HL API接口测试 ##############################################################
elif test "$first_arg" == "api_test_sthInit"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "$@"
	${COMMON_DIR}vpm_api_gtest -l ${p_loop} --gtest_filter=VpmSthApiTest.api_test_sthInit
elif test "$first_arg" == "api_test_sthDeinit"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "$@"
	${COMMON_DIR}vpm_api_gtest -l ${p_loop} --gtest_filter=VpmSthApiTest.api_test_sthDeinit
elif test "$first_arg" == "api_test_sthProcessImage"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "$@"
	${COMMON_DIR}vpm_api_gtest -l ${p_loop} --gtest_filter=VpmSthApiTest.api_test_sthProcessImage


else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"

fi
