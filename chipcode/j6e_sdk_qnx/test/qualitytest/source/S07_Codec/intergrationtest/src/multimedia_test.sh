#!/bin/sh
export LD_LIBRARY_PATH=/usr/hobot/lib/sensor:/usr/hobot/lib:/usr/lib/aarch64-linux-gnu:$LD_LIBRARY_PATH
echo 4 4 1 6 >/proc/sys/kernel/printk

COMMON_DIR=/app/testcase/S07_Codec/testsuite/
BIN_DIR=/app/testcase/S07_Codec/bin/
OUTPUT_DIR_PREFIX=/userdata/libmm/

mkdir -p "${OUTPUT_DIR_PREFIX}/output/"

if [ "$2" = "imx327" ];then
echo 1 >/sys/class/vps/mipi_host0/param/stop_check_instart
echo 1 >/sys/class/vps/mipi_host1/param/stop_check_instart
# !!! Disable the camera sensor mipi
sed -i '25s/1/0/' /etc/cam/hb_mipi_imx327_raw12_25fps_1097P.json
fi

if [ "$1" = "H264Enc" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecTest.test_encoding_case_h264_640x480_420p\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "H264Dec" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecTest.test_decoding_case_h264_640x480_420p\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "H265Enc" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecTest.test_encoding_case_h265_640x480_420p\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "H265Dec" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecTest.test_decoding_case_h265_640x480_420p\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "H265CW" ];then
echo "Run $1"
${BIN_DIR}multimedia_test --gtest_filter=MediaCodecTest.test_stability_multi_encoding_case \
 --input_dir=${COMMON_DIR} --output_dir=${OUTPUT_DIR_PREFIX} \
 --test_rcmode=5 --test_bufmode=1 --pic_width=640 --pic_height=480 --test_time=50000000 --test_thread=1

elif [ "$1" = "H2645MultiEnc" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecTest.test_encoding_case_multi_2_h264_2_h265\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "H2645MultiDec" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecTest.test_decoding_case_multi_2_h264_2_h265\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "H2645MultiEncDec" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecTest.test_encoding_decoding_case_multi_2_h264\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "VIO_VENC_MX_EMMC" ] && [ "$2" = "imx327" ];then
echo "Run $1 $2"
${BIN_DIR}multimedia_test  --gtest_filter=SmokeTest.test_VIO_VENC_MX_EMMC \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 --test_time=10 \
 --test_camera=1 \
 > log.txt
elif [ "$1" = "VIO_VENC_VDEC_DISPLAY" ] && [ "$2" = "imx327" ] && [ "$3" = "rotate90" ];then
echo "Run $1 $2 $3"
${BIN_DIR}multimedia_test  --gtest_filter=SmokeTest.test_VIO_VENC_VDEC_DISPLAY \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 --test_time=10 \
 --test_camera=1 \
 --test_rotate=90 \
 > log.txt
elif [ "$1" = "VIO_VENC_VDEC_DISPLAY" ] && [ "$2" = "imx327" ];then
echo "Run $1 $2"
${BIN_DIR}multimedia_test  --gtest_filter=SmokeTest.test_VIO_VENC_VDEC_DISPLAY \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 --test_time=10 \
 --test_camera=1 \
 > log.txt
elif [ "$1" = "VIO_VENC_MX_EMMC" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=SmokeTest.test_VIO_VENC_MX_EMMC \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 --test_time=10 \
 --test_camera=0 \
 > log.txt
elif [ "$1" = "VIO_VENC_VDEC_DISPLAY" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=SmokeTest.test_VIO_VENC_VDEC_DISPLAY \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 --test_time=10 \
 --test_camera=0 \
 > log.txt
elif [ "$1" = "JPGEnc" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecJpegTest.test_encoding_case_jpeg_nv12 \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 --pic_width=1920 \
 --pic_height=1088 \
 --test_time=10 \
 --test_camera=0
elif [ "$1" = "JPGDec" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecJpegTest.test_decoding_case_jpeg_yuv422p_to_nv12 \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 --pic_width=1920 \
 --pic_height=1088 \
 --test_time=10 \
 --test_camera=0
elif [ "$1" = "JPGMultiEnc" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecJpegTest.test_encoding_case_multi_thread \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 --pic_width=1920 \
 --pic_height=1088 \
 --test_thread=4 \
 --test_time=10 \
 --test_camera=0
elif [ "$1" = "JPGMultiDec" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecJpegTest.test_decoding_case_multi_thread \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 --pic_width=1920 \
 --pic_height=1088 \
 --test_thread=4 \
 --test_time=10 \
 --test_camera=0
elif [ "$1" = "VIO_JENC_EMMC" ] && [ "$2" = "imx327" ];then
echo "Run $1 $2"
${BIN_DIR}multimedia_test  --gtest_filter=SmokeTest.test_VIO_JENC_EMMC \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 --test_time=10 \
 --test_camera=1
elif [ "$1" = "VIO_JENC_JDEC_DISPLAY" ] && [ "$2" = "imx327" ] && [ "$3" = "rotate90" ];then
echo "Run $1 $2 $3"
${BIN_DIR}multimedia_test  --gtest_filter=SmokeTest.test_VIO_JENC_JDEC_DISPLAY \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 --test_time=10 \
 --test_camera=1 \
 --test_rotate=90
elif [ "$1" = "VIO_JENC_JDEC_DISPLAY" ] && [ "$2" = "imx327" ];then
echo "Run $1 $2"
${BIN_DIR}multimedia_test  --gtest_filter=SmokeTest.test_VIO_JENC_JDEC_DISPLAY \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 --test_time=10 \
 --test_camera=1
elif [ "$1" = "VIO_JENC_EMMC" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=SmokeTest.test_VIO_JENC_EMMC \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 --test_time=10 \
 --test_camera=0
elif [ "$1" = "VIO_JENC_JDEC_DISPLAY" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=SmokeTest.test_VIO_JENC_JDEC_DISPLAY \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 --test_time=10 \
 --test_camera=0
else
echo "Run All"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecTest.test_encoding_case_h264_640x480_420p\
:MediaCodecTest.test_encoding_case_h265_640x480_420p\
:MediaCodecTest.test_decoding_case_h264_640x480_420p\
:MediaCodecTest.test_decoding_case_h265_640x480_420p\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX} \
 > log.txt
fi

RunRet=$?

exit ${RunRet}
