#!/bin/bash
#Copyright: Horizon Robotic
#Function: This scripts is used to run gdc_correctness_judgment_sample

export LD_LIBRARY_PATH=/app/sample/S83_Sample/S83E04_Module/gdc_correctness_judgment_sample/lib/:$LD_LIBRARY_PATH

function usage() {
	cat << EOF
Usage: $0 [CASE_NAME].

Supported case:
 - GDC_OPENCV_GENERATE_CONFIG
 - GDC_FEEDBACK_COMPARE_WITH_OPENCV
 - GDC_FEEDBACK_COMPARE_WITH_OPENCV_ADV
EOF
}

RED='\033[1;31m'
GREEN='\033[0;32m'
YELOW='\033[33m'
RESET='\033[0m'

if [ $# -ne 1 ]; then usage; exit 127; fi
if [ x"$1" == x'-h' ]; then usage; exit 0; fi

rm -rf ./*.yuv
rm -rf ./*.jpg
TEST_BIN_DIR=/app/sample/S83_Sample/S83E04_Module/gdc_correctness_judgment_sample

case $1 in
    GDC_OPENCV_GENERATE_CONFIG)
        CFG_DIR=${TEST_BIN_DIR}/res/
        ${TEST_BIN_DIR}/gdc_opencv -m 0 -l ${CFG_DIR}/calib_near.yml -c ${CFG_DIR}/custom_config_0_0.txt -y ${CFG_DIR}/1920x1080.yuv -I 1920x1080 ; exit $?;;
    GDC_FEEDBACK_COMPARE_WITH_OPENCV)
        CFG_DIR=${TEST_BIN_DIR}/res/
        echo -e "\n${GREEN}*******************Execute GDC_FEEDBACK********************${RESET}";
        ${TEST_BIN_DIR}/gdc_feedback -v ${CFG_DIR}/vpm_config.json -g ${CFG_DIR}/layout.json -y ${CFG_DIR}/1920x1080.yuv -I 1920x1080 -s 1 || { echo "Error in gdc_correctness_judgment"; exit 1; }
        echo -e "\n${GREEN}********GDC_FEEDBACK done, then execute GDC_OPENCV*********${RESET}";
        ${TEST_BIN_DIR}/gdc_opencv -m 1 -c ${CFG_DIR}/custom_config_0_0.txt -y ${CFG_DIR}/1920x1080.yuv -I 1920x1080
        exit $?;;
    GDC_FEEDBACK_COMPARE_WITH_OPENCV_ADV)
        CFG_DIR=${TEST_BIN_DIR}/res/
        echo -e "\n${GREEN}*******************Execute GDC_FEEDBACK********************${RESET}";
        ${TEST_BIN_DIR}/gdc_feedback -v ${CFG_DIR}/vpm_config_960x540.json -g ${CFG_DIR}/layout_960x540.json -y ${CFG_DIR}/1920x1080.yuv -I 1920x1080 -s 1 || { echo "Error in gdc_correctness_judgment"; exit 1; }
        echo -e "\n${GREEN}********GDC_FEEDBACK done, then execute GDC_OPENCV*********${RESET}";
        ${TEST_BIN_DIR}/gdc_opencv -m 2 -c ${CFG_DIR}/custom_config_0_0.txt -y ${CFG_DIR}/1920x1080.yuv -I 1920x1080 -O 960x540
        exit $?;;
    *)
        usage; exit 127 ;;
esac