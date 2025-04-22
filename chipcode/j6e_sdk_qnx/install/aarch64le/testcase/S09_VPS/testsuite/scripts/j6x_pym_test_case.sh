#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
shift 1	#pop出第一个参数
#gdc case
if test "$first_arg" == "ddr_pym0_1080p_j6_vapi"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p/vpm_config.json"  -e 0 -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmPymTest.j6_pym_feedback_test

elif test "$first_arg" == "1v_cpe0_ddr_pym0_1080p_no_cached"; then
        echo "Run $first_arg"
        func_parse_params "-r=30" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_1080p_nocache/vpm_config.json"  -M 1 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "1v_cpe0_ddr_pym0_1080p_ex_buf"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_pym0_1080p_ex_buf/vpm_config.json"  -M 1 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmPymTest.pym_ex_graphic_api_process

elif test "$first_arg" == "1v_cpe0_ddr_pym0_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_pym0_1080p/vpm_config.json"  -M 1 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "1v_cpe0_ddr_pym0_4k"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_pym0_4k/vpm_config.json"  -M 1 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "1v_cpe0_ddr_pym0_4k_fullsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_pym0_4k_fullsize/vpm_config.json"  -M 1 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "1v_cpe0_ddr_pym0_720p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_720p_pipe2/vpm_config.json"  -M 4 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/720p.yuv" \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "3v_cpe0_ddr_pym0_1080p_720p_4k"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/3v_cpe0_ddr_pym0_1080p_720p_4k/vpm_config.json"  -M 7 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  \
        --gtest_filter=VpmPymTest.multi_pym_mix_feedback

elif test "$first_arg" == "1v_cpe1_ddr_pym1_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_ddr_pym1_1080p/vpm_config.json"  -M 1 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "1v_cpe1_ddr_pym1_4k"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_ddr_pym1_4k/vpm_config.json"  -M 1 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "1v_cpe1_ddr_pym1_4k_fullsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_ddr_pym1_4k_fullsize/vpm_config.json"  -M 1 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "1v_cpe4_ddr_pym4_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe4_ddr_pym4_1080p/vpm_config.json"  -M 1 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "1v_cpe4_ddr_pym4_4k"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe4_ddr_pym4_4k/vpm_config.json"  -M 1 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "1v_cpe4_ddr_pym4_4k_fullsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe4_ddr_pym4_4k_fullsize/vpm_config.json"  -M 1 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "2v_cpe0_ddr_pym0_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe0_ddr_pym0_1080p/vpm_config.json"  -M 3 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "2v_cpe0_ddr_pym0_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe0_ddr_pym0_mixsize/vpm_config.json"  -M 3 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "4v_cpe0_ddr_pym0_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_ddr_pym0_1080p/vpm_config.json"  -M 15 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "4v_cpe0_ddr_pym0_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_ddr_pym0_mixsize/vpm_config.json"  -M 15 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "4v_cpe0_ddr_pym0_4k_fullsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_ddr_pym0_4k_fullsize/vpm_config.json"  -M 1 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "8v_cpe0_ddr_pym0_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8v_cpe0_ddr_pym0_1080p/vpm_config.json"  -M 255 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "8v_cpe0_ddr_pym0_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8v_cpe0_ddr_pym0_mixsize/vpm_config.json"  -M 255 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "2v_cpe1_ddr_pym1_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe1_ddr_pym1_1080p/vpm_config.json"  -M 3 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "2v_cpe1_ddr_pym1_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe1_ddr_pym1_mixsize/vpm_config.json"  -M 3 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "4v_cpe1_ddr_pym1_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_ddr_pym1_1080p/vpm_config.json"  -M 15 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "4v_cpe1_ddr_pym1_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_ddr_pym1_mixsize/vpm_config.json"  -M 15 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "4v_cpe1_ddr_pym1_4k_fullsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_ddr_pym1_4k_fullsize/vpm_config.json"  -M 1 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "8v_cpe1_ddr_pym1_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8v_cpe1_ddr_pym1_1080p/vpm_config.json"  -M 255 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "8v_cpe1_ddr_pym1_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8v_cpe1_ddr_pym1_mixsize/vpm_config.json"  -M 255 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "2v_cpe4_ddr_pym4_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe4_ddr_pym4_1080p/vpm_config.json"  -M 3 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "2v_cpe4_ddr_pym4_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/2v_cpe4_ddr_pym4_mixsize/vpm_config.json"  -M 3 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "4v_cpe4_ddr_pym4_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_pym4_1080p/vpm_config.json"  -M 15 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "4v_cpe4_ddr_pym4_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_pym4_mixsize/vpm_config.json"  -M 15 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "4v_cpe4_ddr_pym4_4k_fullsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_pym4_4k_fullsize/vpm_config.json"  -M 1 -r ${p_run_time} -l ${p_loop} -d ${p_dump} \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "8v_cpe4_ddr_pym4_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8v_cpe4_ddr_pym4_1080p/vpm_config.json"  -M 255 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "8v_cpe4_ddr_pym4_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8v_cpe4_ddr_pym4_mixsize/vpm_config.json"  -M 255 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "8v_cpe014_ddr_pym014_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8v_cpe014_ddr_pym014_1080p/vpm_config.json"  -M 15 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "8v_cpe014_ddr_pym014_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/8v_cpe014_ddr_pym014_mixsize/vpm_config.json"  -M 15 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "16v_cpe014_ddr_pym014_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/16v_cpe014_ddr_pym014_1080p/vpm_config.json"  -M 65535 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "16v_cpe014_ddr_pym014_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-r=1" "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/16v_cpe014_ddr_pym014_mixsize/vpm_config.json"  -M 65535 -r ${p_run_time} -l ${p_loop} -d ${p_dump}  \
        --gtest_filter=VpmPymTest.multi_pym_feedback

elif test "$first_arg" == "1v_cpe0_ddr_isp0_otf_pym0_4k_frameid_carry"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_isp0_otf_pym0_4k_frameid_carry/vpm_config.json" -r 10 -l ${p_loop} -d ${p_dump} -M 1 -X ${p_vio_start_stop}  -f "/app/testcase/S09_VPS/testsuite/res/4k.raw" \
        --gtest_filter=VpmScenarioTest.multi_streams_pym

elif test "$first_arg" == "hbn_1v_cpe0_ddr_isp0_otf_pym0_4k"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_isp0_otf_pym0_4k/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -f "/app/testcase/S09_VPS/testsuite/res/4k.raw" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe0_ddr_isp0_otf_pym0_tdmf_4k"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_isp0_otf_pym0_tdmf_4k/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -f "/app/testcase/S09_VPS/testsuite/res/4k.raw" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe0_ddr_isp0_otf_pym0_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_isp0_otf_pym0_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -f "/app/testcase/S09_VPS/testsuite/res/1080p.raw" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe1_ddr_isp1_otf_pym1_4k"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_ddr_isp1_otf_pym1_4k/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -f "/app/testcase/S09_VPS/testsuite/res/4k.raw" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe1_ddr_isp1_otf_pym1_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_ddr_isp1_otf_pym1_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -f "/app/testcase/S09_VPS/testsuite/res/1080p.raw" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_4v_cpe0_ddr_isp0_otf_pym0_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe0_ddr_isp0_otf_pym0_mixsize/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop} \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_12v_cpe0_ddr_isp0_otf_pym0_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/12v_cpe0_ddr_isp0_otf_pym0_mixsize/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop} \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_4v_cpe1_ddr_isp1_otf_pym1_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/4v_cpe1_ddr_isp1_otf_pym1_mixsize/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop} \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_12v_cpe1_ddr_isp1_otf_pym1_mixsize"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/12v_cpe1_ddr_isp1_otf_pym1_mixsize/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop} \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe0_ddr_pym0_minsize"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_pym0_minsize/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe0_ddr_pym0_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_pym0_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe0_tp_pym0_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_tp_pym0_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe0_ddr_pym0_4k"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_pym0_4k/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe0_ddr_pym0_maxsize"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_pym0_maxsize/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe0_ddr_pym0_4k_fullsize"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_pym0_4k_fullsize/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe1_ddr_pym1_minsize"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_ddr_pym1_minsize/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe1_ddr_pym1_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_ddr_pym1_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe1_ddr_pym1_4k"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_ddr_pym1_4k/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe1_ddr_pym1_maxsize"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe1_ddr_pym1_maxsize/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe4_ddr_pym4_minsize"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe4_ddr_pym4_minsize/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe4_ddr_pym4_1080p"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe4_ddr_pym4_1080p/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe4_ddr_pym4_4k"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe4_ddr_pym4_4k/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe4_ddr_pym4_maxsize"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe4_ddr_pym4_maxsize/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe0_cim_otf_isp0_otf_pym0_passthrough"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "-r=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe0_cim_otf_isp0_otf_pym0_passthrough/vpm_config.json" -l ${p_loop} -d ${p_dump} -r ${p_run_time} -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe0_cim0_ddr_pym0_4k_yuv"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "-r=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe0_cim0_ddr_pym0_4k_yuv/vpm_config.json" -l ${p_loop} -d ${p_dump} -r ${p_run_time} -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe0_cim0_otf_pym0_bind_4k_yuv"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "-r=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe0_cim0_otf_pym0_bind_4k_yuv/vpm_config.json" -l ${p_loop} -d ${p_dump} -r ${p_run_time} -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe1_cim1_otf_pym1_bind_4k_yuv"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "-r=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe1_cim1_otf_pym1_bind_4k_yuv/vpm_config.json" -l ${p_loop} -d ${p_dump} -r ${p_run_time} -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe1_cim1_ddr_ynr1_pym1_1080p_mode_err"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe1_cim1_ddr_ynr1_pym1_1080p_mode_err/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -f "/app/testcase/S09_VPS/testsuite/res/4k.raw" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe1_cim1_ddr_ynr1_pym1_1080p_mode1_err"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe1_cim1_ddr_ynr1_pym1_1080p_mode1_err/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -f "/app/testcase/S09_VPS/testsuite/res/4k.raw" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe1_cim1_ddr_ynr1_pym1_1080p_yuv"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe1_cim1_ddr_ynr1_pym1_1080p_yuv/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -f "/app/testcase/S09_VPS/testsuite/res/4k.raw" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe0_cim0_otf_pym1_bind_err"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "-r=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe0_cim0_otf_pym1_bind_err/vpm_config.json" -l ${p_loop} -d ${p_dump} -r ${p_run_time} -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe0_ddr_isp0_otf_pym0_tdmf_mode_err"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_isp0_otf_pym0_tdmf_mode_err/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -f "/app/testcase/S09_VPS/testsuite/res/4k.raw" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe0_ddr_isp0_otf_pym0_tdmf_slot_err"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_isp0_otf_pym0_tdmf_slot_err/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -f "/app/testcase/S09_VPS/testsuite/res/4k.raw" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe0_ddr_pym0_mode_err"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "-r=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_pym0_mode_err/vpm_config.json" -l ${p_loop} -d ${p_dump} -r ${p_run_time} -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe0_cim0_ddr_pym0_bind_fmt_err"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "-r=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe0_cim0_ddr_pym0_bind_fmt_err/vpm_config.json" -l ${p_loop} -d ${p_dump} -r ${p_run_time} -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe0_cim0_ddr_pym0_bind_mode_err"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "-r=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe0_cim0_ddr_pym0_bind_mode_err/vpm_config.json" -l ${p_loop} -d ${p_dump} -r ${p_run_time} -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe0_cim0_ddr_pym0_bind_mode1_err"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "-r=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe0_cim0_ddr_pym0_bind_mode1_err/vpm_config.json" -l ${p_loop} -d ${p_dump} -r ${p_run_time} -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe0_cim0_ddr_pym0_bind_size_err"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "-r=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe0_cim0_ddr_pym0_bind_size_err/vpm_config.json" -l ${p_loop} -d ${p_dump} -r ${p_run_time} -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe0_cim0_ddr_pym0_bind_height_err"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "-r=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe0_cim0_ddr_pym0_bind_height_err/vpm_config.json" -l ${p_loop} -d ${p_dump} -r ${p_run_time} -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe4_cim4_ddr_pym4_yuv"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "-r=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe4_cim4_ddr_pym4_yuv/vpm_config.json" -l ${p_loop} -d ${p_dump} -r ${p_run_time} -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_tp_cpe4_cim4_ddr_pym4_gdc_yuv"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "-r=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_tp_cpe4_cim4_ddr_pym4_gdc_yuv/vpm_config.json" -l ${p_loop} -d ${p_dump} -r ${p_run_time} -X ${p_vio_start_stop}  -U "/app/testcase/S09_VPS/testsuite/res/2160p_0_affine.json" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k_pingpong"; then
        echo "Run $first_arg"
        func_parse_params "-l=0" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k_pingpong/vpm_config.json" -r 10 -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k_preint"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k_preint/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k_threshold"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1V_cpe0_tp_cim0_otf_isp0_pym0_mode0_4k_threshold/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4k.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_1v_cpe0_ddr_pym0_1080p_ex_grap_buf"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_pym0_1080p_ex_buf/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmPymTest.vpf_pym_ex_buf

elif test "$first_arg" == "hbn_1v_cpe0_ddr_pym0_1080p_ex_com_buf"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/1v_cpe0_ddr_pym0_1080p_ex_buf/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmPymTest.vpf_pym_ex_com_buf

elif test "$first_arg" == "pym_unbind_test"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -w "/app/testcase/S09_VPS/testsuite/res/4k.yuv" --gtest_filter=VpmPymTest.pym_unbind_test

elif test "$first_arg" == "pym_ex_common_api_process_4k"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest  -l  ${p_loop} -M 15 -w "/app/testcase/S09_VPS/testsuite/res/4k.yuv"\
        --gtest_filter=VpmPymTest.pym_ex_common_api_process

elif test "$first_arg" == "pym_ex_graphic_api_process_4k"; then
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest  -l  ${p_loop} -w "/app/testcase/S09_VPS/testsuite/res/4k.yuv" -M 15\
        --gtest_filter=VpmPymTest.pym_ex_graphic_api_process
# multi process
elif test "$first_arg" == "hbn_2v_cpe0_ddr_pym0_mixsize"; then      #多进程测试，该case同时支持kill start
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        func_muti_process 2 hbn_1v_cpe0_ddr_pym0_1080p hbn_1v_cpe0_ddr_pym0_4k $(func_get_params)

elif test "$first_arg" == "hbn_2v_cpe0_ddr_pym0_1080p"; then      #多进程测试，该case同时支持kill start
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        func_muti_process 2 hbn_1v_cpe0_ddr_pym0_1080p hbn_1v_cpe0_ddr_pym0_1080p $(func_get_params)

elif test "$first_arg" == "hbn_4v_cpe0_ddr_pym0_1080p"; then      #多进程测试，该case同时支持kill start
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        func_muti_process 4 hbn_1v_cpe0_ddr_pym0_1080p hbn_1v_cpe0_ddr_pym0_1080p hbn_1v_cpe0_ddr_pym0_1080p hbn_1v_cpe0_ddr_pym0_1080p $(func_get_params)

elif test "$first_arg" == "hbn_4v_cpe0_ddr_pym0_mixsize"; then      #多进程测试，该case同时支持kill start
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        func_muti_process 4 hbn_1v_cpe0_ddr_pym0_minsize hbn_1v_cpe0_ddr_pym0_1080p hbn_1v_cpe0_ddr_pym0_4k hbn_1v_cpe0_ddr_pym0_maxsize $(func_get_params)

elif test "$first_arg" == "hbn_16v_cpe0_ddr_pym0_mixsize_rstart"; then      #多进程测试，该case同时支持kill start
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "-vio_rstart=10" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/16v_cpe0_ddr_pym0_mixsize/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_16v_cpe1_ddr_pym1_mixsize"; then      #多进程测试，该case同时支持kill start
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/16v_cpe1_ddr_pym1_mixsize/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_16v_cpe4_ddr_pym4_mixsize"; then      #多进程测试，该case同时支持kill start
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/16v_cpe4_ddr_pym4_mixsize/vpm_config.json" -l ${p_loop} -d ${p_dump}  -X ${p_vio_start_stop}  -z "/app/testcase/S09_VPS/testsuite/res/4096x4096.yuv" \
        --gtest_filter=VpfTest.vpf_multi_streams

elif test "$first_arg" == "hbn_8v_cpe014_ddr_pym014_mixsize"; then      #多进程测试，该case同时支持kill start
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        func_muti_process 8 hbn_1v_cpe0_ddr_pym0_1080p hbn_1v_cpe0_ddr_pym0_1080p hbn_1v_cpe0_ddr_pym0_4k \
        hbn_1v_cpe1_ddr_pym1_1080p hbn_1v_cpe1_ddr_pym1_1080p hbn_1v_cpe1_ddr_pym1_4k \
        hbn_1v_cpe4_ddr_pym4_1080p hbn_1v_cpe4_ddr_pym4_4k $(func_get_params)

elif test "$first_arg" == "hbn_ddr_pym0_muti"; then      #多进程测试，该case同时支持kill start
        echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        func_muti_process 8 hbn_1v_cpe0_ddr_pym0_1080p hbn_1v_cpe0_ddr_pym0_4k hbn_1v_cpe0_ddr_pym0_minsize  hbn_1v_cpe0_ddr_pym0_1080p hbn_1v_cpe0_ddr_pym0_4k hbn_1v_cpe0_ddr_pym0_minsize hbn_1v_cpe0_ddr_pym0_4k hbn_1v_cpe0_ddr_pym0_4k $(func_get_params)

elif test "$first_arg" == "hbn_ddr_pym0_muti_kstart"; then #多进程 kill start测试
        echo "Run $first_arg"
        func_parse_params "-G=0" "-l=20" "-d=0" "-kstart=1" "-kcnt=5" "$@"
        func_kill_start ${p_kill_cnt} 5000 8 hbn_1v_cpe0_ddr_pym0_1080p hbn_1v_cpe0_ddr_pym0_4k hbn_1v_cpe0_ddr_pym0_minsize  hbn_1v_cpe0_ddr_pym0_1080p hbn_1v_cpe0_ddr_pym0_4k hbn_1v_cpe0_ddr_pym0_minsize hbn_1v_cpe0_ddr_pym0_4k hbn_1v_cpe0_ddr_pym0_4k $(func_get_params)

elif test "$first_arg" == "hbn_ddr_pym0_minsize_muti_kstart"; then #多进程 kill start测试
        echo "Run $first_arg"
        func_parse_params "-G=0" "-l=20" "-d=0" "-kstart=1" "-kcnt=5" "$@"
        func_kill_start ${p_kill_cnt} 5000 8 hbn_1v_cpe0_ddr_pym0_minsize hbn_1v_cpe0_ddr_pym0_minsize hbn_1v_cpe0_ddr_pym0_minsize  \
        hbn_1v_cpe0_ddr_pym0_minsize hbn_1v_cpe0_ddr_pym0_minsize hbn_1v_cpe0_ddr_pym0_minsize hbn_1v_cpe0_ddr_pym0_minsize hbn_1v_cpe0_ddr_pym0_minsize $(func_get_params)

#   PYM STL TEST CASE
elif test "$first_arg" == "pym_parity_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
        #pym0
        func_mcu_stl_inject ${p_loop} 2 -F 1 -m 224 -f 12 -c 108 -s 22
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 108 -s 1
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 108 -s 2
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 108 -s 3
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 108 -s 4
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 108 -s 5
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 108 -s 6
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 108 -s 7
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 108 -s 8
        #pym1
        func_mcu_stl_inject ${p_loop} 2 -F 1 -m 225 -f 13 -c 108 -s 22
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 225 -f 13 -c 108 -s 1
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 225 -f 13 -c 108 -s 2
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 225 -f 13 -c 108 -s 3
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 225 -f 13 -c 108 -s 4
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 225 -f 13 -c 108 -s 5
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 225 -f 13 -c 108 -s 6
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 225 -f 13 -c 108 -s 7
        func_mcu_stl_inject ${p_loop} 1 -F 1 -m 225 -f 13 -c 108 -s 8
        #pym4
        func_mcu_stl_inject ${p_loop} 2 -F 1 -m 228 -f 14 -c 93 -s 22


elif test "$first_arg" == "pym_dual_lockstep_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 109 -s 0

elif test "$first_arg" == "pym_sram_ecc_latent_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 97 -s 15
        func_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 98 -s 13
        func_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 99 -s 8
        func_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 100 -s 0

elif test "$first_arg" == "pym_sram_ecc_mission_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 101 -s 4
        func_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 102 -s 2
        func_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 103 -s 19
        func_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 104 -s 11

elif test "$first_arg" == "pym_dma_crc_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 105 -s 27

elif test "$first_arg" == "pym_frame_crc_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 106 -s 25

elif test "$first_arg" == "pym_internal_reg_parity_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 107 -s 23

elif test "$first_arg" == "pym_int_misinfo_error_inject"; then
	echo "Run $first_arg"
	func_parse_params "-l=1" "$@"
	# func_stl_inject ${p_loop} 1 -m $module_id -f $fchm_id -F 1 -c $err_code -s $source_id
	func_stl_inject ${p_loop} 1 -F 1 -m 224 -f 12 -c 105 -s 27

else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"
fi
