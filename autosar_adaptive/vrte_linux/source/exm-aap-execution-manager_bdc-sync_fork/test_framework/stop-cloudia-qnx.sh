#!/bin/bash

#Terminate all proccesses started by the start_qnx.sh script


pid_01=$(pidof qemu-system-x86_64)
if [ -z "$pid_01" ]; then
        echo ERROR: Failed to stop process qemu-system-x86_64
else
        kill $pid_01
        echo Stopped process qemu-system-x86_64
fi

pid_02=$(pidof slirpvde)
if [ -z "$pid_02" ]; then
        echo ERROR: Failed to stop process slirpvde
else
        kill $pid_02
        echo Stopped process slirpvde
fi


pid_03=$(pidof vde_switch)
if [ -z "$pid_03" ]; then
    echo ERROR: Failed to stop process vde_switch
else
        kill $pid_03
        echo Stopped process vde_switch
fi


exit
