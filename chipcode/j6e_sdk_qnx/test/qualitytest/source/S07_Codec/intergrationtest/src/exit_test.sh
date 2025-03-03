#!/bin/bash

cmd=$1
killall multimedia_test

for i in {1..1000};do
    if [[ $1 == "h264enc" ]];then
        echo "h264enc exit_test start"
        /app/testcase/S07_Codec/bin/multimedia_test --gtest_filter=MediaCodecTest.test_stability_multi_encoding_case --test_rcmode=0 --test_bufmode=1 --pic_width=3840 --pic_height=2160 --test_time=1000 --test_thread=4 --test_codec=1 &
    elif [[ $1 == "h264dec" ]];then
        echo "h264dec exit_test start"
        /app/testcase/S07_Codec/bin/multimedia_test --gtest_filter=MediaCodecTest.test_stability_multi_decoding_case --test_rcmode=0 --test_bufmode=1 --pic_width=3840 --pic_height=2160 --test_time=1000 --test_thread=4 --test_codec=1 &
    elif [[ $1 == "h265enc" ]];then
        echo "h265enc exit_test start"
        /app/testcase/S07_Codec/bin/multimedia_test --gtest_filter=MediaCodecTest.test_stability_multi_encoding_case --test_rcmode=5 --test_bufmode=1 --pic_width=3840 --pic_height=2160 --test_time=1000 --test_thread=4 &
    elif [[ $1 == "h265dec" ]];then
        echo "h265dec exit_test start"
        /app/testcase/S07_Codec/bin/multimedia_test --gtest_filter=MediaCodecTest.test_stability_multi_decoding_case --test_rcmode=5 --test_bufmode=1 --pic_width=3840 --pic_height=2160 --test_time=1000 --test_thread=4 &
    elif [[ $1 == "jpegenc" ]];then
        echo "jpegenc exit_test start"
        /app/testcase/S07_Codec/bin/multimedia_test --gtest_filter=MediaCodecJpegTest.test_poll_encoding_case_multi_thread --pic_width=1920 --pic_height=1088 --test_codec=8 --test_time=1000 --test_pf=1 --test_md5=0 --test_thread=4 --test_pixfmt=1 &
    elif [[ $1 == "jpegdec" ]];then
        echo "jpegdec exit_test start"
        /app/testcase/S07_Codec/bin/multimedia_test --gtest_filter=MediaCodecJpegTest.test_poll_decoding_case_multi_thread --pic_width=1920 --pic_height=1088 --test_codec=8 --test_time=1000 --test_pf=1 --test_md5=0 --test_thread=4 --test_pixfmt=1 &
    else
        echo "invlid cmd!"
        exit 0
    fi
    random_delay=$((1 + $RANDOM % 10))
    echo "delay ${random_delay}s"
    sleep $random_delay
    killall multimedia_test
    sleep 2
done
