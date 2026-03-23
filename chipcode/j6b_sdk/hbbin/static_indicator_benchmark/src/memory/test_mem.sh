#!/bin/bash
out_put_file=$1

set -x

mem_bench_func() {
    #Seq Read
    ./bw_mem -P 4 -W 1 -N 3 512M rd > srd.log 2>&1
    srd=`cat srd.log | awk '{print $2}'`
    srd_result="Sequential Read(512Mb): $srd(Mb/s)"
    echo $srd_result >> $out_put_file
    rm srd.log
    #Seq Write
    ./bw_mem -P 4 -W 1 -N 3 512M wr > swr.log 2>&1
    swr=`cat swr.log | awk '{print $2}'`
    swr_result="Sequential Write(512Mb): $swr(Mb/s)"
    echo $swr_result >> $out_put_file
    rm swr.log
    #Read && Write
    ./bw_mem -P 4 -W 1 -N 3 512M rdwr > rdwr.log 2>&1
    rdwr=`cat rdwr.log | awk '{print $2}'`
    srdwr_result="Read && Write(512Mb): $rdwr(Mb/s)"
    echo $srdwr_result >> $out_put_file
    rm rdwr.log
    #Random Read
    ./bw_mem -P 4 -W 1 -N 3 512M frd > frd.log 2>&1
    frd=`cat frd.log | awk '{print $2}'`
    frd_result="Random Read(512Mb): $frd(Mb/s)"
    echo $frd_result >> $out_put_file
    rm frd.log
    #Random Write
    ./bw_mem -P 4 -W 1 -N 3 512M fwr > fwr.log 2>&1
    fwr=`cat fwr.log | awk '{print $2}'`
    fwr_result="Random Write(512Mb): $fwr(Mb/s)"
    echo $fwr_result >> $out_put_file
    rm fwr.log
    #latency test
    ./lat_mem_rd -P 1 -W 1 -N 10 -t 512MB 1024 > latency.log 2>&1
    latency=`cat latency.log | grep 512. | awk {'print $2'}`
    latency_result="512MB latency is: $latency ns"
    echo $latency_result >> $out_put_file
    rm latency.log
}

sysbench_mem_func() {
    cd ../sysbench
    thread_num_array=(1 2 3 4 5 6 8 16)
    for num in "${thread_num_array[@]}"; do
        echo "--------memory sysbench thread_num: $num begin--------" >> $out_put_file
        ./sysbench memory --threads=$num --memory-total-size=1G --memory-oper=read --memory-access-mode=seq run > sysbench_mem.log 2>&1
        srd=`cat sysbench_mem.log  | grep transferred | awk {'print $4'} | awk -F "(" '{print $2}'`
        srd_result="Sysbench seq read(MB/s): $srd"
        echo $srd_result >> $out_put_file

        ./sysbench memory --threads=$num --memory-total-size=1G --memory-oper=read --memory-access-mode=rnd run > sysbench_mem.log 2>&1
        frd=`cat sysbench_mem.log  | grep transferred | awk {'print $4'} | awk -F "(" '{print $2}'`
        frd_result="Sysbench rnd read(MB/s): $frd"
        echo $frd_result >> $out_put_file

        ./sysbench memory --threads=$num --memory-total-size=1G --memory-oper=write --memory-access-mode=seq run > sysbench_mem.log 2>&1
        swr=`cat sysbench_mem.log  | grep transferred | awk {'print $4'} | awk -F "(" '{print $2}'`
        swr_result="Sysbench seq write(MB/s): $srd"
        echo $swr_result >> $out_put_file

        ./sysbench memory --threads=$num --memory-total-size=1G --memory-oper=write --memory-access-mode=rnd run > sysbench_mem.log 2>&1
        fwr=`cat sysbench_mem.log  | grep transferred | awk {'print $4'} | awk -F "(" '{print $2}'`
        fwr_result="Sysbench rnd write(MB/s): $fwr"
        echo $fwr_result >> $out_put_file
        echo "--------memory sysbench thread_num: $num end--------" >> $out_put_file
    done
    rm sysbench_mem.log
    cd $BENCH_MARK_PATH
}

echo "-----------------------mem bench begin-----------------------" >> $out_put_file
mem_bench_func
sysbench_mem_func
echo "-----------------------mem bench end-----------------------" >> $out_put_file
echo "" >> $out_put_file