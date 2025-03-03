#!/bin/bash
source /app/testcase/S09_VPS/testsuite/scripts/j6x_vio_test_case.sh --notrun

CUR_TEST_SHELL=$(readlink -f $0)
first_arg=$1 #获取第一个参数
shift 1	#pop出第一个参数
#gdc case
# if test "$first_arg" == "codec"; then
#         echo "Run $first_arg"
#         func_parse_params "-l=30" "-d=0" "$@"
#         ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/ddr_codec_1080p/vpm_config.json" -G 0 -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} -U "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json" -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
#         --gtest_filter=VpmGdcTest.vpf_codec_test

if test "$first_arg" == "bind"; then
	echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/codec_node/gdc_venc_config.json" -G 0 -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} -U "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json" -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmGdcTest.vpf_gdc_bind_codec_test

elif test "$first_arg" == "vdec_bind"; then
	echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/codec_node/vdec_gdc_config.json" -G 0 -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} -U "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json" -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmGdcTest.vpf_codec_bind_gdc_test

elif test "$first_arg" == "vdec_gdc_venc"; then
	echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/codec_node/vdec_gdc_venc_config.json" -G 0 -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} -U "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json" -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmGdcTest.vpf_codec_bind_gdc_bind_codec_test

elif test "$first_arg" == "vdec_venc"; then
	echo "Run $first_arg"
        func_parse_params "-l=30" "-d=0" "$@"
        ${COMMON_DIR}vpm_gtest -v "/app/testcase/S09_VPS/testsuite/cfg/codec_node/vdec_venc_config.json" -G 0 -l ${p_loop} -d ${p_dump} -X ${p_vio_start_stop} -U "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json" -w "/app/testcase/S09_VPS/testsuite/res/1080p.yuv" \
        --gtest_filter=VpmGdcTest.vpf_vdec_bind_venc_test

else
	advanced_features $CUR_TEST_SHELL $first_arg "$@"
fi
