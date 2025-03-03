#!/bin/bash

cnt=0
num=10

function bl31_timesync()
{
    local time=$(date +%s -ud "$(date '+%F %T')")
    echo -n ${time} >/proc/bl31_debug/sync_time
}

while [ $cnt -lt ${num} ]; do
    bl31_timesync
    sleep 10
    cnt=$((cnt + 1))
done
