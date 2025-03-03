#! /bin/bash

export TestName=IT_TC8
export Machine=FS2
export LOG_FOLDER_PATH=/opt/shared_folder/logs
export Length='32'
export DSOMEIP_CONFIGURATION=/opt/shared_folder/${Machine}/config/Machine_${TestName}_${Machine}_someip.json
export SleepTime='5'
export MaxTestCount=100000
mkdir -p ${LOG_FOLDER_PATH}

#192.168.111.11
while getopts "L:S:M" opt; do
    case $opt in
        L)
            Length=$(echo $OPTARG)
            ;;
        M)
            export DSOMEIP_CONFIGURATION=/opt/shared_folder/${Machine}/config/Machine_${TestName}_${Machine}_MultiEntry_sd.json
            ;;
        S)
            SleepTime=$(echo $OPTARG)
            ;;
     esac
done

source /env.sh

# Restart each process in a loop
cnt=0
while :
do
    tcpdump -U -n -i eth0 -s 0 -w ${LOG_FOLDER_PATH}/${Machine}_${cnt}.cap &
    tcpdump_pid=$!
    sleep ${SleepTime}
    #run sub shell
    (
        /opt/vrte/bin/crypto_daemon -k seccfg -c /opt/vrte/etc/config &
    )
    crypto_daemon_pid=$(ps aux | grep crypto_daemon | grep -v grep | awk '{ print $2 }')

    sleep 1
    /opt/vrte/bin/arapipcd 2&> ${LOG_FOLDER_PATH}/arapipcd_${Machine}_${cnt}.log &
    arapipcd_pid=$!

    sleep 1
    /opt/vrte/bin/someip_domain_gateway 2&> ${LOG_FOLDER_PATH}/someip_domain_gateway_${Machine}_${cnt}.log &
    gateway_pid=$!

    sleep 1
    /opt/shared_folder/${Machine}/Length_${Length}/${TestName}_app2 2>&1 | tee ${LOG_FOLDER_PATH}/${TestName}_${Machine}_${cnt}.log

    sleep ${SleepTime}
    kill -SIGKILL ${gateway_pid}
    kill -SIGKILL ${arapipcd_pid}
    kill -SIGKILL ${crypto_daemon_pid}
    kill -SIGKILL ${tcpdump_pid}

    sleep 1
    rm -rf /dev/shm/*
    cnt=`expr $cnt + 1`
    if [ $cnt -eq $MaxTestCount ]; then
        break
    fi
done

echo ${PIPESTATUS[0]} > ${LOG_FOLDER_PATH}/RESULT
#/bin/bash

