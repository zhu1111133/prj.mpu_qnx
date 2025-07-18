#!/bin/bash

out_put_file=$1

set -x

dsp_bench_func() {
    echo "-----------------------dsp bench begin-----------------------" >> $out_put_file
    mount -uw /app
    if [ ! -f "/app/testcase/S05_VDSP/bin/hbvdspTest" ]; then
        dsp_bin="$(pwd)/bin/hbvdspTest"
        q8sample="$(pwd)/bin/q8sample"
        mkdir -p /app/testcase/S05_VDSP/
        cp -r testsuite /app/testcase/S05_VDSP/
    else
        q8sample="$(pwd)/bin/q8sample"
        dsp_bin=/app/testcase/S05_VDSP/bin/hbvdspTest
    fi

    rm -rf /log/dsp0/message
    dsp_state_path=/sys/class/remoteproc/remoteproc1/state
    state=$(cat $dsp_state_path)
    if [ "$state" != "offline"  ] ; then
        echo stop > $dsp_state_path
    fi
    
    ${dsp_bin} --gtest_filter=vdspPerformanceTest.test_hb_vdsp_mem_performance --dsp_id=0 --dsp_pathname=$q8sample
    echo "mem core bandwidth test begin" >> $out_put_file
    cat /log/dsp0/message  | grep "speed" >> $out_put_file
    echo "mem core bandwidth test end" >> $out_put_file
    rm -rf /log/dsp0/message

    echo "idma bandwidth test begin" >> $out_put_file
    ${dsp_bin} --gtest_filter=vdspPerformanceTest.test_hb_vdsp_idma_performance --dsp_id=0 --dsp_pathname=$q8sample
    cat /log/dsp0/message | grep -E "hb_idma_test_performance|speed" >> $out_put_file
    echo "idma bandwidth test end" >> $out_put_file

    ${dsp_bin} --gtest_filter=LibIpcfHalFunctionTest.test_perf_cpu2vdsp_bandwidth --data_length=1024 --test_time=20 --dsp_id=0 --dsp_pathname=$q8sample > dsp_band.log 2>&1
    bandwidth=`cat dsp_band.log  | grep "bandwidth\[" | awk -F ":" '{print $3}'`
    band_result="1K bandwidth is: $bandwidth"
    echo $band_result >> $out_put_file

    ${dsp_bin} --gtest_filter=LibIpcfHalFunctionTest.test_perf_cpu2vdsp_bandwidth --data_length=2048 --test_time=20 --dsp_id=0 --dsp_pathname=$q8sample > dsp_band.log 2>&1
    bandwidth=`cat dsp_band.log  | grep "bandwidth\[" | awk -F ":" '{print $3}'`
    band_result="2K bandwidth is: $bandwidth"
    echo $band_result >> $out_put_file

    ${dsp_bin} --gtest_filter=LibIpcfHalFunctionTest.test_perf_cpu2vdsp_bandwidth --data_length=4096 --test_time=20 --dsp_id=0 --dsp_pathname=$q8sample > dsp_band.log 2>&1
    bandwidth=`cat dsp_band.log  | grep "bandwidth\[" | awk -F ":" '{print $3}'`
    band_result="4K bandwidth is: $bandwidth"
    echo $band_result >> $out_put_file
    rm dsp_band.log

    echo "-----------------------dsp bench end-----------------------" >> $out_put_file
    echo "" >> $out_put_file
}
dsp_bench_func
