#!/bin/bash
out_put_file=$1
io_bench_func() {
    echo "-----------------------io bench begin-----------------------" >> $out_put_file
	rm -rf /ota/*
    #Seq Write
    dd if=/dev/zero of=/ota/largefile bs=1M count=1024
    ./fio -filename=/ota/largefile -iodepth 1 -thread -rw=write -ioengine=psync -bs=1024k -size=1G -numjobs=1 -runtime=4 -group_reporting -name=seq_100write_1024k > swr.log 2>&1
    swr=`cat swr.log  | grep WRITE | awk '{print $2}' | awk -F "=" '{print $2}'`
    swr_result="Sequential Write(1GB): $swr"
    echo $swr_result >> $out_put_file
    rm /ota/largefile swr.log
    #Seq Read
    sleep 10
    dd if=/dev/zero of=/ota/largefile bs=1M count=1024
    ./fio -filename=/ota/largefile -iodepth 1 -thread -rw=read -ioengine=psync -bs=1024k -size=1G -numjobs=2 -runtime=4 -group_reporting -name=seq_100read_1024k > srd.log 2>&1
    srd=`cat srd.log  | grep READ | awk '{print $2}' | awk -F "=" '{print $2}'`
    srd_result="Sequential Read(1GB): $srd"
    echo $srd_result >> $out_put_file
    rm /ota/largefile srd.log

    #Random Write
    sleep 10
    dd if=/dev/zero of=/ota/largefile bs=1M count=1024
    ./fio -filename=/ota/largefile -iodepth 1 -thread -rw=randwrite -ioengine=psync -bs=1024k -size=1G -numjobs=1 -runtime=4 -group_reporting -name=random_write_4k > fwr.log 2>&1
    fwr=`cat fwr.log  | grep WRITE | awk '{print $2}' | awk -F "=" '{print $2}'`
    fwr_result="Random Write(1GB): $fwr"
    echo $fwr_result >> $out_put_file
    rm /ota/largefile fwr.log
    #Random Read
    sleep 10
    dd if=/dev/zero of=/ota/largefile bs=1M count=1024
    ./fio -filename=/ota/largefile -iodepth 1 -thread -rw=randread -ioengine=psync -bs=1024k -size=1G -numjobs=1 -runtime=4 -group_reporting -name=random_read_4k > frd.log 2>&1
    frd=`cat frd.log  | grep READ | awk '{print $2}' | awk -F "=" '{print $2}'`
    frd_result="Random Read(1GB): $frd"
    echo $frd_result >> $out_put_file
    rm -r /ota/largefile frd.log
    cd $BENCH_MARK_PATH
    echo "-----------------------io bench end-----------------------" >> $out_put_file
    echo "" >> $out_put_file
}
io_bench_func
