#!/bin/bash
out_put_file=$1
os_bench_func() {
    echo "-----------------------os bench begin-----------------------" >> $out_put_file
    #schedule delay
    ./cyclictest -p 90 -m -c 0 -i 200 -h 100 -q -l 100000 > os.log 2>&1
    avg=`cat os.log | grep "Avg" | awk {'print $4'}`
    avg=$(echo "$avg" | sed 's/^0*//')
    avg_result="Thread sched avg latency: $avg us"
    echo $avg_result >> $out_put_file

    max=`cat os.log | grep "Max" | awk {'print $4'}`
    max=$(echo "$max" | sed 's/^0*//')
    max_result="Thread sched max latency: $max us"
    echo $max_result >> $out_put_file

    min=`cat os.log | grep "Min" | awk {'print $4'}`
    min=$(echo "$min" | sed 's/^0*//')
    min_result="Thread sched min latency: $min us"
    echo $min_result >> $out_put_file

    over=`cat os.log | grep "Overflows" | awk {'print $4'}`
    over=$(echo "$over" | sed 's/^0*//')
    over=${over:-0}
    over_result="Thread sched overflows count: $over"
    echo $over_result >> $out_put_file
    rm os.log
    cd $BENCH_MARK_PATH
    echo "-----------------------os bench end-----------------------" >> $out_put_file
    echo "" >> $out_put_file
}
os_bench_func
