#!/bin/bash

index=$1
sample=$2
num=$(date +%s%N)
random_wait_time=$((num % 3 + 1))

echo_eval()
{
    local s=">> $* |`date +%F_%T`"
    echo $s | tee /dev/kmsg | tee > /dev/ttyS0
    $*
}

# make sure hbvdspTest is not running
echo_eval killall hbvdspTest
echo_eval /app/testcase/S05_VDSP/bin/hbvdspTest --gtest_filter=VdspAcoreLibTest.test_exit$index --dsp_id=0 --dsp_pathname=/app/testcase/S05_VDSP/testsuite/$sample "${@:3}" &
echo_eval sleep $random_wait_time
echo_eval killall hbvdspTest
echo_eval sleep 5
echo_eval /app/testcase/S05_VDSP/bin/hbvdspTest --gtest_filter=VdspAcoreLibTest.test_hb_vdsp_sample_yuv_flip --dsp_id=0 --dsp_pathname=/app/testcase/S05_VDSP/testsuite/$sample "${@:3}"
