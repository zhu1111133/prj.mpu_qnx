#!/bin/bash
out_put_file=$1
mem_bench_func() {
    echo "-----------------------mem bench begin-----------------------" >> $out_put_file
    #Seq Read
    ./bw_mem -P 4 -W 1 -N 3 1024M rd > srd.log 2>&1
    srd=`cat srd.log | awk '{print $2}'`
    srd_result="Sequential Read(1024Mb): $srd(Mb/s)"
    echo $srd_result >> $out_put_file
    rm srd.log
    #Seq Write
    ./bw_mem -P 4 -W 1 -N 3 1024M wr > swr.log 2>&1
    swr=`cat swr.log | awk '{print $2}'`
    swr_result="Sequential Write(1024Mb): $swr(Mb/s)"
    echo $swr_result >> $out_put_file
    rm swr.log
    #Read && Write
    ./bw_mem -P 4 -W 1 -N 3 1024M rdwr > rdwr.log 2>&1
    rdwr=`cat rdwr.log | awk '{print $2}'`
    srdwr_result="Read && Write(1024Mb): $rdwr(Mb/s)"
    echo $srdwr_result >> $out_put_file
    rm rdwr.log
    #Random Read
    ./bw_mem -P 4 -W 1 -N 3 1024M frd > frd.log 2>&1
    frd=`cat frd.log | awk '{print $2}'`
    frd_result="Random Read(1024Mb): $frd(Mb/s)"
    echo $frd_result >> $out_put_file
    rm frd.log
    #Random Write
    ./bw_mem -P 4 -W 1 -N 3 1024M fwr > fwr.log 2>&1
    fwr=`cat fwr.log | awk '{print $2}'`
    fwr_result="Random Write(1024Mb): $fwr(Mb/s)"
    echo $fwr_result >> $out_put_file
    rm fwr.log
    #latency test
    ./lat_mem_rd -P 1 -W 1 -N 10 -t 1024MB 1024 > latency.log 2>&1
    latency=`cat latency.log | grep 1024. | awk {'print $2'}`
    latency_result="1024MB latency is: $latency ns"
    echo $latency_result >> $out_put_file
    rm latency.log
    echo "-----------------------mem bench end-----------------------" >> $out_put_file
    echo "" >> $out_put_file
}

dma_bench_func() {
    echo "-----------------------dma bench begin-----------------------" >> $out_put_file
    if [ ! -f "/app/testcase/S17_SOC_System/S17E03_DMA/mdma/testsuite/j6e_mdmac_test.sh" ]; then
        chmod +x j6e_mdmac_test.sh
        ./j6e_mdmac_test.sh | grep speed | awk {'print $3 " " $4 $5 " " $6 " " $7'} >> $out_put_file
    else
        /app/testcase/S17_SOC_System/S17E03_DMA/mdma/testsuite/j6e_mdmac_test.sh | grep speed | awk {'print $3 " " $4 $5 " " $6 " " $7'} >> $out_put_file
    fi
    echo "-----------------------dma bench end-----------------------" >> $out_put_file
    echo "" >> $out_put_file
}

mem_bench_func
#dma_bench_func
