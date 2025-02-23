#!/bin/bash

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PATH=$PATH:$SCRIPT_DIR/bin

OUTPUT_DIR=$SCRIPT_DIR/output
OUTPUT_FILE=$OUTPUT_DIR/temp


function get_temp () {
    mkdir -p $OUTPUT_DIR
    touch $OUTPUT_FILE
    truncate -s 0 $OUTPUT_FILE

    while true; do
        #TODO: need to check
        # pvt_cmn_pvtc1_t1=$(cat /sys/class/thermal/thermal_zone0/temp)
        # pvt_cmn_pvtc1_t2=$(cat /sys/class/thermal/thermal_zone1/temp)
        # pvt_mcu_pvtc1_t1=$(cat /sys/class/thermal/thermal_zone2/temp)
        # pvt_mcu_pvtc1_t2=$(cat /sys/class/thermal/thermal_zone3/temp)
        # pvt_bpu_pvtc1_t1=$(cat /sys/class/thermal/thermal_zone4/temp)
        # echo -n "$(date): "
        # echo -n "$(date): " >> $OUTPUT_FILE
        # echo "Temp: pvt_cmn_pvtc1_t1  pvt_cmn_pvtc1_t2  pvt_mcu_pvtc1_t1  pvt_mcu_pvtc1_t2  pvt_bpu_pvtc1_t1"
        # echo "Temp: pvt_cmn_pvtc1_t1  pvt_cmn_pvtc1_t2  pvt_mcu_pvtc1_t1  pvt_mcu_pvtc1_t2  pvt_bpu_pvtc1_t1" >> $OUTPUT_FILE

        # echo -n "$(date): "
        # echo -n "$(date): " >> $OUTPUT_FILE
        # echo "        $pvt_cmn_pvtc1_t1          $pvt_cmn_pvtc1_t2           $pvt_mcu_pvtc1_t1           $pvt_mcu_pvtc1_t2           $pvt_bpu_pvtc1_t1"
        # echo "        $pvt_cmn_pvtc1_t1          $pvt_cmn_pvtc1_t2           $pvt_mcu_pvtc1_t1           $pvt_mcu_pvtc1_t2           $pvt_bpu_pvtc1_t1" >> $OUTPUT_FILE

        sleep 1
    done
}

while getopts "s" opt; do
    case $opt in
        s)
            get_temp
            ;;
        \?)
            exit 1
            ;;
    esac
done
