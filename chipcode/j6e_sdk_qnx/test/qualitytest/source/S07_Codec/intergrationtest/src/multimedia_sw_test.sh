#!/bin/sh

#echo 4 4 1 6 >/proc/sys/kernel/printk
#export LOGLEVEL=14

COMMON_DIR=/app/testcase/S07_Codec/testsuite/
BIN_DIR=/app/testcase/S07_Codec/bin/
OUTPUT_DIR_PREFIX=/userdata/libmm/
TMP_LD_LIBRARY_PATH=$LD_LIBRARY_PATH
export LD_LIBRARY_PATH=/app/bin/libmm/lib/:$LD_LIBRARY_PATH

mkdir -p "${OUTPUT_DIR_PREFIX}/output/"

if [ "$1" = "AudioEncFlac" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_encoding_case_flac_16k_2c\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioEncAlaw" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_encoding_case_alaw_2c\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioEncMulaw" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_encoding_case_mulaw_2c\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioEncG726" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_encoding_case_g726_32br\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioEncADPCM" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_encoding_case_adpcm_2c\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioEncAAC_Main" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_encoding_case_aac_main_48k_2c\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioEncAAC_SSR" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_encoding_case_aac_ssr_64k_2c\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioEncAAC_LTP" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_encoding_case_aac_ltp_64k_2c\
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioEncAAC_LC" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_encoding_case_aac_lc_64k_2c \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioEncAAC_HE" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_encoding_case_aac_he_64k_2c \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioEncAAC_HEV2" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_encoding_case_aac_heV2_64k \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioDecFlac" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_decoding_case_flac \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioDecAlaw" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_decoding_case_alaw_2c \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioDecMulaw" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_decoding_case_mulaw_2c \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioDecG726" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_decoding_case_g726_32br \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioDecADPCM" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_decoding_case_adpcm_2c \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioDecAAC" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_decoding_case_aac \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioMultiEnc" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_encoding_case_multi_flac_adpcm \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioMultiDec" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_decoding_case_multi_adpcm_g726 \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "AudioMultiEncDec" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaCodecAudioTest.test_encoding_decoding_case_multiProcess_flac_adpcm \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "MuxAAC" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaMuxerTest.test_hb_mm_mx_write_audio_stream_aac \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "MuxFlac" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaMuxerTest.test_hb_mm_mx_write_audio_stream_flac \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "MuxVideo" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaMuxerTest.test_hb_mm_mx_write_video_stream \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "MuxAV" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaMuxerTest.test_hb_mm_mx_write_video_audio_stream \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "MuxProbe" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaMuxerTest.test_hb_mm_mx_probe_stream \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
elif [ "$1" = "MuxRepair" ];then
echo "Run $1"
${BIN_DIR}multimedia_test  --gtest_filter=MediaMuxerTest.test_hb_mm_mx_repair_stream \
 --gtest_output=xml:${OUTPUT_DIR_PREFIX}output/multimedia_$1_test_result.xml \
 --input_dir=${COMMON_DIR} \
 --output_dir=${OUTPUT_DIR_PREFIX}
else
echo "Run nothing"
fi

RunRet=$?

export LD_LIBRARY_PATH=$TMP_LD_LIBRARY_PATH

exit ${RunRet}

