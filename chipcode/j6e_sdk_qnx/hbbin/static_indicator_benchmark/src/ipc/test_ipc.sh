#!/bin/bash
out_put_file=$1
ipc_bench_func() {
    echo "-----------------------ipc bench begin-----------------------" >> $out_put_file
    #Testing shared domain sockets
    cd domain
    sudo ./domain -c 100000 -s 100 > domain.log 2>&1
    domain_avg=`cat domain.log  | grep Average | awk {'print $3'}`
    domain_min=`cat domain.log  | grep Minimum | awk {'print $3'}`
    domain_max=`cat domain.log  | grep Maximum | awk {'print $3'}`
    echo "domain Average duration: $domain_avg us" >> $out_put_file
    echo "domain Minimum duration: $domain_min us" >> $out_put_file
    echo "domain Maximum duration: $domain_max us" >> $out_put_file
    rm domain.log
    cd ..

    #Testing pipe (FIFO) communication
    cd fifo
    sudo ./fifo -c 100000 -s 100 > fifo.log 2>&1
    fifo_avg=`cat fifo.log  | grep Average | awk {'print $3'}`
    fifo_min=`cat fifo.log  | grep Minimum | awk {'print $3'}`
    fifo_max=`cat fifo.log  | grep Maximum | awk {'print $3'}`
    echo "fifo Average duration: $fifo_avg us" >> $out_put_file
    echo "fifo Minimum duration: $fifo_min us" >> $out_put_file
    echo "fifo Maximum duration: $fifo_max us" >> $out_put_file
    rm fifo.log
    cd ..

    #Testing Message Queue Communication
    cd mq
    sudo ./mq -c 100000 -s 100 > mq.log 2>&1
    mq_avg=`cat mq.log  | grep Average | awk {'print $3'}`
    mq_min=`cat mq.log  | grep Minimum | awk {'print $3'}`
    mq_max=`cat mq.log  | grep Maximum | awk {'print $3'}`
    echo "mq Average duration: $mq_avg us" >> $out_put_file
    echo "mq Minimum duration: $mq_min us" >> $out_put_file
    echo "mq Maximum duration: $mq_max us" >> $out_put_file
    rm mq.log
    cd ..

    #Testing share memory Communication
    cd shm
    sudo ./shm -c 100000 -s 100 > shm.log 2>&1
    shm_avg=`cat shm.log  | grep Average | awk {'print $3'}`
    shm_min=`cat shm.log  | grep Minimum | awk {'print $3'}`
    shm_max=`cat shm.log  | grep Maximum | awk {'print $3'}`
    echo "shm Average duration: $shm_avg us" >> $out_put_file
    echo "shm Minimum duration: $shm_min us" >> $out_put_file
    echo "shm Maximum duration: $shm_max us" >> $out_put_file
    rm shm.log
    cd ..

    #Testing tcp Communication
    #cd tcp
    #sudo ./tcp -c 100000 -s 100 > tcp.log 2>&1
    #tcp_avg=`cat tcp.log  | grep Average | awk {'print $3'}`
    #tcp_min=`cat tcp.log  | grep Minimum | awk {'print $3'}`
    #tcp_max=`cat tcp.log  | grep Maximum | awk {'print $3'}`
    #echo "tcp Average duration: $tcp_avg us" >> $out_put_file
    #echo "tcp Minimum duration: $tcp_min us" >> $out_put_file
    #echo "tcp Maximum duration: $tcp_max us" >> $out_put_file
    #rm tcp.log
    cd $BENCH_MARK_PATH
    echo "-----------------------ipc bench end-----------------------" >> $out_put_file
    echo "" >> $out_put_file
}
ipc_bench_func
