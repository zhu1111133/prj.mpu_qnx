#!/bin/bash
out_put_file=$1

set -x

mcu_parse() {
    filename="result.log"
    min_ts_min=999999999
    max_ts_max=0
    avg_ts_total=0
    count=0

    while IFS= read -r line; do
        min_ts=$(echo "$line" | awk -F'[\\[\\]]' '{print $2}')
        max_ts=$(echo "$line" | awk -F'[\\[\\]]' '{print $4}')
        avg_ts=$(echo "$line" | awk -F'[\\[\\]]' '{print $6}')
        if [ "$min_ts" -lt "$min_ts_min" ]; then
            min_ts_min=$min_ts
        fi
        if [ "$max_ts" -gt "$max_ts_max" ]; then
            max_ts_max=$max_ts
        fi
        avg_ts_total=$((avg_ts_total + avg_ts))
        count=$((count + 1))
    done < "$filename"
    if [ $count -ne 0 ]; then
        avg_ts_avg=$((avg_ts_total / count))
    else
        avg_ts_avg=0
    fi
    echo "$1 min_ts value: $min_ts_min" >> $out_put_file
    echo "$1 max_ts value: $max_ts_max" >> $out_put_file
    echo "$1 avg_ts value: $avg_ts_avg" >> $out_put_file
}

mcu_bench_func() {
    echo "-----------------------mcu bench begin-----------------------" >> $out_put_file
    if [ ! -f "/app/testcase/S17_SOC_System/S17E09_IPC/libipcfhal_test/bin/libipcfhal_case" ]; then
        mount -uw /app
        mkdir -p /app/testcase/S17_SOC_System/S17E09_IPC/libipcfhal_test/testsuite
        cp ipcf_config.json /app/testcase/S17_SOC_System/S17E09_IPC/libipcfhal_test/testsuite/
	    ./ipc/libipcfhal_test/bin/libipcfhal_case --gtest_filter=IPCFHALTest.test_perf_cpu2mcu_1kb --runtime 1000 --length 4096 > mcu.log 2>&1
        cat mcu.log | grep avg_ts | awk '{print $6 $7 $8}' > result.log
        mcu_parse 4k

        ./ipc/libipcfhal_test/bin/libipcfhal_case --gtest_filter=IPCFHALTest.test_perf_cpu2mcu_1kb --runtime 1000 --length 2048 > mcu.log 2>&1
        cat mcu.log | grep avg_ts | awk '{print $6 $7 $8}' > result.log
        mcu_parse 2k

        ./ipc/libipcfhal_test/bin/libipcfhal_case --gtest_filter=IPCFHALTest.test_perf_cpu2mcu_1kb --runtime 1000 --length 1024 > mcu.log 2>&1
        cat mcu.log | grep avg_ts | awk '{print $6 $7 $8}' > result.log
        mcu_parse 1k
        rm result.log mcu.log
    else
        /app/testcase/S17_SOC_System/S17E09_IPC/libipcfhal_test/bin/libipcfhal_case --gtest_filter=IPCFHALTest.test_perf_cpu2mcu_1kb --runtime 1000 --length 4096 > mcu.log 2>&1
        cat mcu.log | grep avg_ts | awk '{print $6 $7 $8}' > result.log
        mcu_parse 4k

        /app/testcase/S17_SOC_System/S17E09_IPC/libipcfhal_test/bin/libipcfhal_case --gtest_filter=IPCFHALTest.test_perf_cpu2mcu_1kb --runtime 1000 --length 2048 > mcu.log 2>&1
        cat mcu.log | grep avg_ts | awk '{print $6 $7 $8}' > result.log
        mcu_parse 2k

        /app/testcase/S17_SOC_System/S17E09_IPC/libipcfhal_test/bin/libipcfhal_case --gtest_filter=IPCFHALTest.test_perf_cpu2mcu_1kb --runtime 1000 --length 1024 > mcu.log 2>&1
        cat mcu.log | grep avg_ts | awk '{print $6 $7 $8}' > result.log
        mcu_parse 1k
        rm result.log mcu.log
    fi
    echo "-----------------------mcu bench end-----------------------" >> $out_put_file
}
mcu_bench_func
