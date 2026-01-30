#!/bin/sh

TESTCASE_RES=/app/sample/S83_Sample/S83E04_Module/codec_sample/res
TESTCASE_DIR=/app/sample/S83_Sample/S83E04_Module/codec_sample/bin

cp ${TESTCASE_RES}/*   /ota/

cd /ota/

if grep -q "J6B" /sys/class/boardinfo/board_name; then
echo "J6B skip jpeg prepare"

else
${TESTCASE_DIR}/codec_sample -m 1 -c 3 -w 1920 -h 1088 -i /ota/input_1920x1088_nv12.jpg

mv output_1920x1088_nv12_0.yuv  input_1920x1088_nv12.yuv

fi


${TESTCASE_DIR}/codec_sample -m 1 -i /ota/input_3840x2160_nv12.h264

mv output_3840x2160_nv12_0.yuv input_3840x2160_nv12.yuv

${TESTCASE_DIR}/codec_sample -m 1 -c 1 -w 1920 -h 1080 -i /ota/input_1920x1080_nv12.h265

mv output_1920x1080_nv12_0.yuv  input_1920x1080_nv12.yuv



if grep -q "J6B" /sys/class/boardinfo/board_name; then
	
${TESTCASE_DIR}/codec_sample -m 1 -c 1 -w 1920 -h 1088 -p 16 -i /ota/input_1920x1088_y10c8.h265

mv output_1920x1088_nv12_y10c8_0.yuv input_1920x1088_nv12_y10c8.yuv

fi

