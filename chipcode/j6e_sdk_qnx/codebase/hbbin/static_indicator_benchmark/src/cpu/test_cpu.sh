#!/bin/bash
out_put_file=$1

set -x

cpu_sysbench_func() {
    thread_num_array=(1 2 3 4 5 6 8 16)
    for num in "${thread_num_array[@]}"; do
        echo "--------cpu sysbench thread_num: $num begin--------" >> $out_put_file
        ./sysbench cpu --threads=$num --cpu-max-prime=100000 run > sysbench_cpu.log 2>&1
        cpu_speed=`cat sysbench_cpu.log | grep "events per second" | awk '{print $4}'`
        cpu_speed_result="Sysbench cpu speed events/s: $cpu_speed"
        echo $cpu_speed_result >> $out_put_file
        event_latency=`cat sysbench_cpu.log | grep avg: | awk '{print $2}'`
        event_latency_result="Sysbench event latency(ms): $event_latency"
        echo $event_latency_result >> $out_put_file
        thread_fairness=`cat sysbench_cpu.log | grep stddev | grep event`
        thread_fairness_result="Sysbench thread fairness $thread_fairness"
        echo $thread_fairness_result >> $out_put_file
        echo "--------cpu sysbench thread_num: $num end--------" >> $out_put_file
    done
    rm sysbench_cpu.log
}

cpu_bench_func() {
    echo "-----------------------cpu bench begin-----------------------" >> $out_put_file
    #DMIPS: Performance of integer and logical operations
    ./dhrystone > dhry.log 2>&1
    dps=`cat dhry.log | grep Second | awk '{print $4}'`
    dmips=$(echo "scale=2; $dps/1757000" | bc)
    dhry_result="Dhrystones(KDMIPS): $dmips"
    echo $dhry_result >> $out_put_file
    rm dhry.log
    #MIPS: Performance of floating point computing
    whet_mips=`./whetstone 10000000 | grep MIPS | awk '{print $6}'`
    whetstone_result="Whetstones(MIPS): $whet_mips"
    echo $whetstone_result >> $out_put_file
    cd ../sysbench/
    cpu_sysbench_func
    echo "-----------------------cpu bench end-----------------------" >> $out_put_file
    echo "" >> $out_put_file
    cd $BENCH_MARK_PATH
}
cpu_bench_func
