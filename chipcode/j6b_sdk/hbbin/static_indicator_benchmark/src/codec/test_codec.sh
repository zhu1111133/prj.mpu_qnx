#!/bin/bash
out_put_file=$1

set -x

codec_bench_func() {
    echo "-----------------------codec bench begin-----------------------" >> $out_put_file
    echo 1 > /sys/module/hobot_jpu/parameters/jpu_pf_bw_debug
    echo 1 > /sys/module/hobot_vpu/parameters/vpu_pf_bw_debug
    export MM_TEST_RES_PATH=/userdata/res/ MM_TEST_OUT_PATH=/userdata/out/
    mkdir -p /userdata/res/jpeg /userdata/res/video /userdata/out
    cp res/video/* /userdata/res/video/
    cp res/jpeg/*  /userdata/res/jpeg/
    if [ ! -f "/app/testcase/S07_Codec/bin/multimedia_test" ]; then
        cd bin
    else
        mount -uw /app
        cd /app/testcase/S07_Codec/bin/
    fi

    echo "----video test begin----" >> $out_put_file
    rm report/pf/*
    ./multimedia_test --gtest_filter=MediaCodecTest.test_stability_multi_encoding_case --test_codec=1 --test_rcmode=0 --test_bufmode=1 --test_md5=0 --pic_width=4096 --pic_height=2160 --test_thread=1 --test_time=10
    video_encode_fps=`cat report/pf/*.txt | grep "AVG fps" | awk {'print $15'}`
    video_encode_result="H264 video 4096x2160 encoding fps: $video_encode_fps"
    echo $video_encode_result >> $out_put_file
    find report/pf/ -type f -exec sh -c 'tail -n +$((10+1)) "$1" | awk "{sum += \$7} END {if (NR > 0) printf \"%.2f\n\", sum / NR}"' _ {} \; > cycle.log
    video_encode_cycle=`cat cycle.log`
    video_encode_avg_cycle="H264 video 4096x2160 encoding agv cycle: $video_encode_cycle"
    echo $video_encode_avg_cycle >> $out_put_file
    
    rm report/pf/*
    ./multimedia_test --gtest_filter=MediaCodecTest.test_stability_multi_decoding_case --test_codec=1 --test_rcmode=0 --test_bufmode=1 --pic_width=4096 --pic_height=2160 --test_thread=1 --test_time=10
    video_decode_fps=`cat report/pf/*.txt | grep "AVG fps" | awk {'print $15'}`
    video_decode_result="H264 video 4096x2160 decoding fps: $video_decode_fps"
    echo $video_decode_result >> $out_put_file
    find report/pf/ -type f -exec sh -c 'tail -n +$((10+1)) "$1" | awk "{sum += \$7} END {if (NR > 0) printf \"%.2f\n\", sum / NR}"' _ {} \; > cycle.log
    video_decode_cycle=`cat cycle.log`
    video_decode_avg_cycle="H264 video 4096x2160 decoding agv cycle: $video_decode_cycle"
    echo $video_decode_avg_cycle >> $out_put_file
    rm report/pf/*


    rm report/pf/*
    ./multimedia_test --gtest_filter=MediaCodecTest.test_stability_multi_encoding_case --test_rcmode=5 --test_bufmode=1 --test_md5=0 --pic_width=4096 --pic_height=2160 --test_thread=1 --test_time=10
    video_265encode_fps=`cat report/pf/*.txt | grep "AVG fps" | awk {'print $15'}`
    video_265encode_result="H265 video 4096x2160 encoding fps: $video_265encode_fps"
    echo $video_265encode_result >> $out_put_file
    find report/pf/ -type f -exec sh -c 'tail -n +$((10+1)) "$1" | awk "{sum += \$7} END {if (NR > 0) printf \"%.2f\n\", sum / NR}"' _ {} \; > cycle.log
    video_265encode_cycle=`cat cycle.log`
    video_265encode_avg_cycle="H265 video 4096x2160 encoding agv cycle: $video_265encode_cycle"
    echo $video_265encode_avg_cycle >> $out_put_file
    
    rm report/pf/*
    ./multimedia_test --gtest_filter=MediaCodecTest.test_stability_multi_decoding_case --test_rcmode=5 --test_bufmode=1 --pic_width=4096 --pic_height=2160 --test_thread=1 --test_time=10
    video_265decode_fps=`cat report/pf/*.txt | grep "AVG fps" | awk {'print $15'}`
    video_265decode_result="H265 video 4096x2160 decoding fps: $video_265decode_fps"
    echo $video_265decode_result >> $out_put_file
    find report/pf/ -type f -exec sh -c 'tail -n +$((10+1)) "$1" | awk "{sum += \$7} END {if (NR > 0) printf \"%.2f\n\", sum / NR}"' _ {} \; > cycle.log
    video_265decode_cycle=`cat cycle.log`
    video_265decode_avg_cycle="H265 video 4096x2160 decoding agv cycle: $video_265decode_cycle"
    echo $video_265decode_avg_cycle >> $out_put_file
    rm report/pf/*
    echo "----video test end----" >> $out_put_file

    echo "----jpeg test begin----" >> $out_put_file
    ./multimedia_test --gtest_filter=MediaCodecJpegTest.test_poll_encoding_case_multi_thread --pic_width=4096 --pic_height=2160 --test_codec=8 --test_time=10 --test_pf=1 --test_md5=0 --test_pixfmt=1 --test_bufmode=1 --test_thread=1
    jpeg_encode_fps=`cat report/pf/*.txt | grep "AVG fps" | awk {'print $15'}`
    jpeg_encode_result="jpeg 4096x2160 encoding fps: $jpeg_encode_fps"
    echo $jpeg_encode_result >> $out_put_file
    find report/pf/ -type f -exec sh -c 'tail -n +$((10+1)) "$1" | awk "{sum += \$7} END {if (NR > 0) printf \"%.2f\n\", sum / NR}"' _ {} \; > cycle.log
    jpeg_encode_cycle=`cat cycle.log`
    jpeg_encode_avg_cycle="jpeg 4096x2160 encoding agv cycle: $jpeg_encode_cycle"
    echo $jpeg_encode_avg_cycle >> $out_put_file
    rm report/pf/*

    find report/pf/ -type f -exec sh -c 'tail -n +$((10+1)) "$1" | awk "{sum += \$7} END {if (NR > 0) printf \"%.2f\n\", sum / NR}"' _ {} \; > cycle.log
    ./multimedia_test --gtest_filter=MediaCodecJpegTest.test_poll_decoding_case_multi_thread --pic_width=4096 --pic_height=2160 --test_codec=8 --test_time=10 --test_pf=1 --test_md5=0 --test_pixfmt=1 --test_bufmode=1 --test_thread=1
    jpeg_decode_fps=`cat report/pf/*.txt | grep "AVG fps" | awk {'print $15'}`
    jpeg_decode_result="jpeg 4096x2160 decoding fps: $jpeg_decode_fps"
    echo $jpeg_decode_result >> $out_put_file
    find report/pf/ -type f -exec sh -c 'tail -n +$((10+1)) "$1" | awk "{sum += \$7} END {if (NR > 0) printf \"%.2f\n\", sum / NR}"' _ {} \; > cycle.log
    jpeg_decode_cycle=`cat cycle.log`
    jpeg_decode_avg_cycle="jpeg 4096x2160 encoding agv cycle: $jpeg_decode_cycle"
    echo $jpeg_decode_avg_cycle >> $out_put_file
    echo "----jpeg test end----" >> $out_put_file
    rm cycle.log
    echo 0 > /sys/module/hobot_jpu/parameters/jpu_pf_bw_debug
    echo 0 > /sys/module/hobot_vpu/parameters/vpu_pf_bw_debug
    echo "-----------------------codec bench end-----------------------" >> $out_put_file
    echo "" >> $out_put_file
}
codec_bench_func
