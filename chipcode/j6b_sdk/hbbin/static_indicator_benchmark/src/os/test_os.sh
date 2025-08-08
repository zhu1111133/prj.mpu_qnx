#!/bin/bash
out_put_file=$1

set -x

os_sysbench_thread() {
    thread_num_array=(1 2 3 4 5 6 8 16)
    for num in "${thread_num_array[@]}"; do
        echo "--------thread sysbench thread_num: $num begin--------" >> $out_put_file
        ./sysbench threads --threads=${num} --thread-yields=1000 --thread-locks=512 run > sysbench_thread.log 2>&1
        cpu_speed=`cat sysbench_thread.log | grep "events per second" | awk '{print $4}'`
        cpu_speed_result="Sysbench cpu speed events/s: $cpu_speed"
        echo $cpu_speed_result >> $out_put_file
        event_latency=`cat sysbench_thread.log | grep avg: | awk '{print $2}'`
        event_latency_result="Sysbench event latency(ms): $event_latency"
        echo $event_latency_result >> $out_put_file
        thread_fairness=`cat sysbench_thread.log | grep stddev | grep event`
        thread_fairness_result="Sysbench thread fairness $thread_fairness"
        echo $thread_fairness_result >> $out_put_file
        echo "--------thread sysbench thread_num: $num end--------" >> $out_put_file
    done
    rm sysbench_thread.log
}

os_sysbench_mutex() {
    thread_num_array=(1 2 3 4 5 6 8 16)
    for num in "${thread_num_array[@]}"; do
        echo "--------mutex sysbench thread_num: $num begin--------" >> $out_put_file
        ./sysbench mutex --threads=${num} --mutex-num=4096 --mutex-locks=50000 --mutex-loops=10000 run > sysbench_mutex.log 2>&1
        cpu_speed=`cat sysbench_mutex.log | grep "events per second" | awk '{print $4}'`
        cpu_speed_result="Sysbench cpu speed events/s: $cpu_speed"
        echo $cpu_speed_result >> $out_put_file
        event_latency=`cat sysbench_mutex.log | grep avg: | awk '{print $2}'`
        event_latency_result="Sysbench event latency(ms): $event_latency"
        echo $event_latency_result >> $out_put_file
        thread_fairness=`cat sysbench_mutex.log | grep stddev | grep event`
        thread_fairness_result="Sysbench thread fairness $thread_fairness"
        echo $thread_fairness_result >> $out_put_file
        echo "--------mutex sysbench thread_num: $num end--------" >> $out_put_file
    done
    rm sysbench_mutex.log
}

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
    cd ../sysbench
    echo "--------Sysbench thread begin--------" >> $out_put_file
    os_sysbench_thread
    echo "--------Sysbench thread end--------" >> $out_put_file
    
    echo "--------Sysbench mutex begin--------" >> $out_put_file
    os_sysbench_mutex
    echo "--------Sysbench mutex end--------" >> $out_put_file

    echo "-----------------------os bench end-----------------------" >> $out_put_file
    echo "" >> $out_put_file
}
os_bench_func
