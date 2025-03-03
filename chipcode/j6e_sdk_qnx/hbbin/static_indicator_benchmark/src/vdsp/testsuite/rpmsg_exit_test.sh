#!/bin/sh

index=$1
sample=$2
killall hbvdspTest
num=$(date +%s%N)
random_wait_time=$(((num % 10 + 1) * 5))

echo "sleep time $i(s) = $random_wait_time"
echo "/app/testcase/S05_VDSP/bin/hbvdspTest --gtest_filter=VdspAcoreRpmsgTest.test_exit$index --dsp_id=0 --dsp_pathname=/app/testcase/S05_VDSP/testsuite/$sample &"
/app/testcase/S05_VDSP/bin/hbvdspTest --gtest_filter=VdspAcoreRpmsgTest.test_exit$index --dsp_id=0 --dsp_pathname=/app/testcase/S05_VDSP/testsuite/$sample &
sleep $random_wait_time
echo "killall hbvdspTest"
killall hbvdspTest
sleep 5
/app/testcase/S05_VDSP/bin/hbvdspTest --gtest_filter=VdspAcoreRpmsgTest.test_api_series_normal --dsp_id=0 --dsp_pathname=/app/testcase/S05_VDSP/testsuite/$sample