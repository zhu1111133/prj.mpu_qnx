#!/bin/bash

cpu_cores=$(grep -c '^processor' /proc/cpuinfo)

if [ "$cpu_cores" -eq 6 ]; then
    echo "success, cpu core num:6"
    exit 0
else
    echo "failed, cpu core num: $cpu_cores"
    exit 1
fi


