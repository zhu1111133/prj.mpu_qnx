#!/bin/bash
out_put_file=$1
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
    cd $BENCH_MARK_PATH
    echo "-----------------------cpu bench end-----------------------" >> $out_put_file
    echo "" >> $out_put_file
}
cpu_bench_func
