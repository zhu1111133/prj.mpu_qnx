#!/bin/bash
###
 # @file: scripts/j6x_ynr_test_case.sh
 # 
 # NO{S090E01C01I}
 # ASIL{B}
 # Copyright (c) 2023 by horizon, All Rights Reserved. 
### 
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
shift 1	#pop出第一个参数

#ynr case
if test "$first_arg" == "nv_cpe1_ddr_ynr1_all"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/userdata/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_multi_test

elif test "$first_arg" == "1v_cpe1_tp_cim1_ynr1_o0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_tp_cim1_ynr1_o0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr

elif test "$first_arg" == "1v_cpe1_tp_isp1_ynr1_o0_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_tp_isp1_ynr1_o0_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_isp_bind_ynr

elif test "$first_arg" == "1v_cpe1_tp_cim1_isp1_ynr1_o0_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_tp_cim1_isp1_ynr1_o0_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr

elif test "$first_arg" == "1V_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "1V_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "1V_cpe1_tp_cim1_ynr1_o0_pym1_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_tp_cim1_ynr1_o0_pym1_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr_pym/1v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr_pym/1v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr_pym/1v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr_pym/4v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr_pym/4v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr_pym/4v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr_pym/4v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr_pym/8v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr_pym/8v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr_pym/8v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr_pym/8v_cpe1_tp_cim1_ynr1_o0_pym1_mode0_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_isp1_bypass_all_ynr1_o0_pym1_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/4v_cpe1_tp_cim1_isp1_bypass_all_ynr1_o0_pym1_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_isp1_bypass_2_ynr1_o0_pym1_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/4v_cpe1_tp_cim1_isp1_bypass_2_ynr1_o0_pym1_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode0_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/4v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/8v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym
elif test "$first_arg" == "1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode2_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode2_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode2_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode2_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode2_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode2_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode2_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode2_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_isp1_ynr1_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/1v_cpe1_ddr_isp1_ynr1_mode0_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_isp_bind_ynr

elif test "$first_arg" == "1v_cpe1_ddr_isp1_ynr1_mode0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/1v_cpe1_ddr_isp1_ynr1_mode0_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_isp_bind_ynr

elif test "$first_arg" == "1v_cpe1_ddr_isp1_ynr1_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/1v_cpe1_ddr_isp1_ynr1_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_isp_bind_ynr

elif test "$first_arg" == "1v_cpe1_ddr_isp1_ynr1_mode0_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/1v_cpe1_ddr_isp1_ynr1_mode0_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_isp_bind_ynr

elif test "$first_arg" == "4v_cpe1_ddr_isp1_ynr1_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/4v_cpe1_ddr_isp1_ynr1_mode0_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_isp_bind_ynr

elif test "$first_arg" == "4v_cpe1_ddr_isp1_ynr1_mode0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/4v_cpe1_ddr_isp1_ynr1_mode0_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_isp_bind_ynr

elif test "$first_arg" == "4v_cpe1_ddr_isp1_ynr1_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/4v_cpe1_ddr_isp1_ynr1_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_isp_bind_ynr

elif test "$first_arg" == "4v_cpe1_ddr_isp1_ynr1_mode0_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/4v_cpe1_ddr_isp1_ynr1_mode0_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_isp_bind_ynr

elif test "$first_arg" == "8v_cpe1_ddr_isp1_ynr1_mode0_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/8v_cpe1_ddr_isp1_ynr1_mode0_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_isp_bind_ynr

elif test "$first_arg" == "8v_cpe1_ddr_isp1_ynr1_mode0_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/8v_cpe1_ddr_isp1_ynr1_mode0_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_isp_bind_ynr

elif test "$first_arg" == "8v_cpe1_ddr_isp1_ynr1_mode0_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/8v_cpe1_ddr_isp1_ynr1_mode0_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_isp_bind_ynr

elif test "$first_arg" == "8v_cpe1_ddr_isp1_ynr1_mode0_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/8v_cpe1_ddr_isp1_ynr1_mode0_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_isp_bind_ynr

elif test "$first_arg" == "4v_cpe1_ddr_isp1_ynr1_mode0_multi_480p_720p_1080p_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_isp_ynr/4v_cpe1_ddr_isp1_ynr1_mode0_multi_480p_720p_1080p_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_isp_bind_ynr

elif test "$first_arg" == "1v_cpe1_tp_cim1_ynr1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr/1v_cpe1_tp_cim1_ynr1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr

elif test "$first_arg" == "1v_cpe1_tp_cim1_ynr1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr/1v_cpe1_tp_cim1_ynr1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr

elif test "$first_arg" == "1v_cpe1_tp_cim1_ynr1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr/1v_cpe1_tp_cim1_ynr1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr

elif test "$first_arg" == "1v_cpe1_tp_cim1_ynr1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr/1v_cpe1_tp_cim1_ynr1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr

elif test "$first_arg" == "4v_cpe1_tp_cim1_ynr1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr/4v_cpe1_tp_cim1_ynr1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr

elif test "$first_arg" == "4v_cpe1_tp_cim1_ynr1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr/4v_cpe1_tp_cim1_ynr1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr

elif test "$first_arg" == "4v_cpe1_tp_cim1_ynr1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr/4v_cpe1_tp_cim1_ynr1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr

elif test "$first_arg" == "4v_cpe1_tp_cim1_ynr1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr/4v_cpe1_tp_cim1_ynr1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr

elif test "$first_arg" == "8v_cpe1_tp_cim1_ynr1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr/8v_cpe1_tp_cim1_ynr1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr

elif test "$first_arg" == "8v_cpe1_tp_cim1_ynr1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr/8v_cpe1_tp_cim1_ynr1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr

elif test "$first_arg" == "8v_cpe1_tp_cim1_ynr1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr/8v_cpe1_tp_cim1_ynr1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr

elif test "$first_arg" == "8v_cpe1_tp_cim1_ynr1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr/8v_cpe1_tp_cim1_ynr1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr

elif test "$first_arg" == "4v_cpe1_tp_cim1_ynr1_multi_480p_720p_1080p_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_ynr/4v_cpe1_tp_cim1_ynr1_multi_480p_720p_1080p_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_ynr

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o0_pym1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/1v_cpe1_ddr_ynr1_o0_pym1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o0_pym1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/1v_cpe1_ddr_ynr1_o0_pym1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o0_pym1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/1v_cpe1_ddr_ynr1_o0_pym1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o0_pym1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/1v_cpe1_ddr_ynr1_o0_pym1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o0_pym1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/4v_cpe1_ddr_ynr1_o0_pym1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o0_pym1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/4v_cpe1_ddr_ynr1_o0_pym1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o0_pym1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/4v_cpe1_ddr_ynr1_o0_pym1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o0_pym1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/4v_cpe1_ddr_ynr1_o0_pym1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o0_pym1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/8v_cpe1_ddr_ynr1_o0_pym1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o0_pym1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/8v_cpe1_ddr_ynr1_o0_pym1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o0_pym1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/8v_cpe1_ddr_ynr1_o0_pym1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o0_pym1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/8v_cpe1_ddr_ynr1_o0_pym1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o0_pym1_multi_480p_720p_1080p_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/4v_cpe1_ddr_ynr1_o0_pym1_multi_480p_720p_1080p_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "12v_cpe1_ddr_ynr1_o0_pym1_multi_480p_720p_1080p_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/12v_cpe1_ddr_ynr1_o0_pym1_multi_480p_720p_1080p_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o0_pym1_1080p_2d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/1v_cpe1_ddr_ynr1_o0_pym1_1080p_2d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o0_pym1_1080p_2d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/4v_cpe1_ddr_ynr1_o0_pym1_1080p_2d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o0_pym1_1080p_2d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/8v_cpe1_ddr_ynr1_o0_pym1_1080p_2d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o0_pym1_1080p_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/1v_cpe1_ddr_ynr1_o0_pym1_1080p_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o0_pym1_1080p_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/4v_cpe1_ddr_ynr1_o0_pym1_1080p_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o0_pym1_1080p_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/8v_cpe1_ddr_ynr1_o0_pym1_1080p_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o0_pym1_1080p_2d_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/1v_cpe1_ddr_ynr1_o0_pym1_1080p_2d_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o0_pym1_1080p_2d_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/4v_cpe1_ddr_ynr1_o0_pym1_1080p_2d_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o0_pym1_1080p_2d_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/8v_cpe1_ddr_ynr1_o0_pym1_1080p_2d_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o0_pym1_1080p_bypass_2d_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/1v_cpe1_ddr_ynr1_o0_pym1_1080p_bypass_2d_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o0_pym1_1080p_bypass_2d_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/4v_cpe1_ddr_ynr1_o0_pym1_1080p_bypass_2d_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o0_pym1_1080p_bypass_2d_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/8v_cpe1_ddr_ynr1_o0_pym1_1080p_bypass_2d_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o1_pym1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/1v_cpe1_ddr_ynr1_o1_pym1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o1_pym1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/1v_cpe1_ddr_ynr1_o1_pym1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o1_pym1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/1v_cpe1_ddr_ynr1_o1_pym1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o1_pym1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/1v_cpe1_ddr_ynr1_o1_pym1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o1_pym1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/4v_cpe1_ddr_ynr1_o1_pym1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o1_pym1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/4v_cpe1_ddr_ynr1_o1_pym1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o1_pym1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/4v_cpe1_ddr_ynr1_o1_pym1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o1_pym1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/4v_cpe1_ddr_ynr1_o1_pym1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o1_pym1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/8v_cpe1_ddr_ynr1_o1_pym1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o1_pym1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/8v_cpe1_ddr_ynr1_o1_pym1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o1_pym1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/8v_cpe1_ddr_ynr1_o1_pym1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o1_pym1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/8v_cpe1_ddr_ynr1_o1_pym1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o1_pym1_multi_480p_720p_1080p_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/4v_cpe1_ddr_ynr1_o1_pym1_multi_480p_720p_1080p_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o1_pym1_1080p_2d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/1v_cpe1_ddr_ynr1_o1_pym1_1080p_2d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o1_pym1_1080p_2d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/4v_cpe1_ddr_ynr1_o1_pym1_1080p_2d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o1_pym1_1080p_2d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/8v_cpe1_ddr_ynr1_o1_pym1_1080p_2d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o1_pym1_1080p_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/1v_cpe1_ddr_ynr1_o1_pym1_1080p_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o1_pym1_1080p_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/4v_cpe1_ddr_ynr1_o1_pym1_1080p_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o1_pym1_1080p_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/8v_cpe1_ddr_ynr1_o1_pym1_1080p_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o1_pym1_1080p_2d_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/1v_cpe1_ddr_ynr1_o1_pym1_1080p_2d_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o1_pym1_1080p_2d_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/4v_cpe1_ddr_ynr1_o1_pym1_1080p_2d_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o1_pym1_1080p_2d_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/8v_cpe1_ddr_ynr1_o1_pym1_1080p_2d_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_o1_pym1_1080p_bypass_2d_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/1v_cpe1_ddr_ynr1_o1_pym1_1080p_bypass_2d_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_o1_pym1_1080p_bypass_2d_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/4v_cpe1_ddr_ynr1_o1_pym1_1080p_bypass_2d_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_o1_pym1_1080p_bypass_2d_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr_pym/BandwidthOptimizationMode/8v_cpe1_ddr_ynr1_o1_pym1_1080p_bypass_2d_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_bind_pym

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_multi_test

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_multi_test

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_multi_test

elif test "$first_arg" == "1v_cpe1_ddr_ynr1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/1v_cpe1_ddr_ynr1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_multi_test

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/4v_cpe1_ddr_ynr1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_multi_test

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/4v_cpe1_ddr_ynr1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_multi_test

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/4v_cpe1_ddr_ynr1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_multi_test

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/4v_cpe1_ddr_ynr1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_multi_test

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_480p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/8v_cpe1_ddr_ynr1_480p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_multi_test

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_720p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/8v_cpe1_ddr_ynr1_720p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_multi_test

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_1080p"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/8v_cpe1_ddr_ynr1_1080p/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_multi_test

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/8v_cpe1_ddr_ynr1_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_multi_test

elif test "$first_arg" == "4v_cpe1_ddr_ynr1_multi_480p_720p_1080p_2k"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/4v_cpe1_ddr_ynr1_multi_480p_720p_1080p_2k/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_multi_test

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_1080p_denoise_2d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/8v_cpe1_ddr_ynr1_1080p_denoise_2d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_input_output_md5_check

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_1080p_denoise_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/8v_cpe1_ddr_ynr1_1080p_denoise_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_input_output_md5_check

elif test "$first_arg" == "8v_cpe1_ddr_ynr1_1080p_denoise_2d_3d"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_ynr/8v_cpe1_ddr_ynr1_1080p_denoise_2d_3d/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_ynr_input_output_md5_check

#   YNR TEST CASE
elif test "$first_arg" == "ynr_reg_parity_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_mcu_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 81 -s 0

elif test "$first_arg" == "ynr_size_error_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 82 -s 0
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 82 -s 1
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 82 -s 2
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 82 -s 3

elif test "$first_arg" == "ynr_time_out_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 83 -s 0

elif test "$first_arg" == "ynr_fifo_dma_transfer_count_error_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 84 -s 0

elif test "$first_arg" == "ynr_fifo_dma_mux_error_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 85 -s 0

elif test "$first_arg" == "ynr_fifo_dma_dual_check_error_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 86 -s 0

elif test "$first_arg" == "ynr_fifo_dma_parity_check_error_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 87 -s 0

elif test "$first_arg" == "ynr_core_dual_lock_step_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 88 -s 0

elif test "$first_arg" == "ynr_afifo_axiclk_domain_dual_lock_step_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 89 -s 0
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 89 -s 1
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 89 -s 2
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 89 -s 3
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 89 -s 4
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 89 -s 5
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 89 -s 6
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 89 -s 7

elif test "$first_arg" == "ynr_afifo_pixclk_domain_dual_lock_step_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 90 -s 0
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 90 -s 1
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 90 -s 2
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 90 -s 3
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 90 -s 4
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 90 -s 5
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 90 -s 6
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 90 -s 7

elif test "$first_arg" == "ynr_afifo_parity_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 91 -s 0
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 91 -s 1
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 91 -s 2
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 91 -s 3
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 91 -s 4
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 91 -s 5
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 91 -s 6
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 91 -s 7

elif test "$first_arg" == "ynr_frame_crc_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 92 -s 0
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 92 -s 1
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 92 -s 2
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 92 -s 3

elif test "$first_arg" == "ynr_fifo_dma_mission_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 93 -s 0
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 93 -s 1
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 93 -s 2
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 93 -s 3
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 93 -s 4
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 93 -s 5
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 93 -s 6
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 93 -s 7
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 93 -s 8
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 93 -s 9
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 93 -s 10

elif test "$first_arg" == "ynr_2d_sram_line_crc_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 94 -s 0
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 94 -s 1
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 94 -s 2

elif test "$first_arg" == "ynr_3d_sram_edc_mission_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 95 -s 0
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 95 -s 1
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 95 -s 2
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 95 -s 3
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 95 -s 4
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 95 -s 5
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 95 -s 6
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 95 -s 7
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 95 -s 8
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 95 -s 9
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 95 -s 10
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 95 -s 11
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 95 -s 12
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 95 -s 13

elif test "$first_arg" == "ynr_3d_sram_edc_1bit_mission_check"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 96 -s 0
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 96 -s 1
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 96 -s 2
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 96 -s 3
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 96 -s 4
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 96 -s 5
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 96 -s 6
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 96 -s 7
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 96 -s 8
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 96 -s 9
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 96 -s 10
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 96 -s 11
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 96 -s 12
	func_stl_inject ${p_loop} 1 -m 328 -f 13 -F 1 -c 96 -s 13

#ynr kill case
elif test "$first_arg" == "nv_cpe1_ddr_ynr1_all_kstart"; then
	echo "Run $first_arg"
	func_parse_params "-G=0" "-l=10" "-d=0" "-kstart=1" "-kcnt=30" "$@"
	func_kill_start ${p_kill_cnt} 3000 3 nv_cpe1_ddr_ynr1_all nv_cpe1_ddr_ynr1_all nv_cpe1_ddr_ynr1_all $(func_get_params)

elif test "$first_arg" == "1V_cpe1_x3c_cim1_isp1_ynr1_pym1_passthru"; then
	echo "Run $first_arg"
	func_parse_params "-G=0" "-l=10" "-d=0" "-kstart=1" "-kcnt=30" "$@"
	${COMMON_DIR}vpm_gtest -v /app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_x3c_cim1_isp1_ynr1_pym1_passthru/vpm_config.json \
	-c /app/testcase/S09_VPS/testsuite/cfg/1V_cpe1_x3c_cim1_isp1_ynr1_pym1_passthru/hb_j6dev.json  -r ${p_run_time} -d ${p_dump}  -M 1  -S 1 -e 0 --gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode2_720p_debug"; then
	echo "Run $first_arg"
	func_parse_params "-l=10" "-d=0" "$@"
	${COMMON_DIR}vpm_gtest  -v "/app/testcase/S09_VPS/testsuite/cfg/cim_isp_ynr_pym/1v_cpe1_tp_cim1_isp1_ynr1_o0_pym1_mode2_720p_debug/vpm_config.json" -p 0  -l ${p_loop} -d ${p_dump} --gtest_filter=VpmYnr.vpf_cim_bind_isp_bind_ynr_bind_pym_debug


else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"
fi
