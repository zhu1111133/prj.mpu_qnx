#!/bin/bash

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
PATH=$PATH:$SCRIPT_DIR

cd $SCRIPT_DIR || exit 1

export LD_LIBRARY_PATH=$SCRIPT_DIR/lib/:${LD_LIBRARY_PATH}
export BPU_BUF_GROUP=true

check_r_range() {
    local num=$1
    if [ "$num" -lt 5 ] || [ "$num" -gt 100 ]; then
        echo "Error: -r parameter must be within the range (5-100)."
        exit 1
    fi
}

check_l_range() {
    local num=$1
    if [ "$num" -lt 1000 ] || [ "$num" -gt 1000000 ]; then
        echo "Error: -l parameter must be within the range (1000-1000000)."
        exit 1
    fi
}

while getopts "r:l:" opt; do
    case $opt in
        r)
            r_value=$OPTARG
            ;;
        l)
            l_value=$OPTARG
            ;;
        \?)
            echo "Invalid option: -$OPTARG" >&2
            exit 1
            ;;
    esac
done

if [ -z "$r_value" ]; then
    echo "Usage: $0 -r <number> [-l <number>]"
    exit 1
fi

if ! echo "$r_value" | grep -qE '^[0-9]+$'; then
    echo "Error: -r parameter must be a positive integer."
    exit 1
fi

check_r_range $r_value


    echo "###################################"

    echo "Set bpu ratio is: $r_value"
if [ -z "$l_value" ]; then
    l_value=0
else
    if ! echo "$l_value" | grep -qE '^[0-9]+$'; then
        echo "Error: -l parameter must be a positive integer."
        exit 1
    fi

    check_l_range $l_value
    echo "Set bpu running time is: $l_value"
fi

    echo "###################################"

part1=$r_value
part2=0
part3=0
part4=0
part5=0
part6=0
part7=0
part8=0

bash $SCRIPT_DIR/../monitor/monitor_bpu.sh -s &

if [ "$r_value" -ge 5 ] && [ "$r_value" -lt 50 ]; then
    part1=$(( r_value / 2 ))
    part2=$(( r_value - part1))
    bpu_os_test -m yolov3.hbm -d input_1.bin,input_2.bin -a yolov3_original_float_model_ -l $l_value -n 2 -r "$part1,$part2" -g "1,2"
elif [ "$r_value" -ge 50 ] && [ "$r_value" -lt 70 ]; then
    part1=$(( r_value / 4 ))
    part2=$part1
    part3=$part1
    part4=$(( r_value - part1 - part2 - part3 ))
    bpu_os_test -m yolov3.hbm -d input_1.bin,input_2.bin -a yolov3_original_float_model_ -l $l_value -n 4 -r "$part1,$part2,$part3,$part4" -g "1,2,3,4"
elif [ "$r_value" -ge 70 ] && [ "$r_value" -lt 90 ]; then
    part1=$(( r_value / 6 ))
    part2=$part1
    part3=$part1
    part4=$part1
    part5=$part1
    part6=$(( r_value - part1 - part2 - part3 - part4 - part5))
    bpu_os_test -m yolov3.hbm -d input_1.bin,input_2.bin -a yolov3_original_float_model_ -l $l_value -n 6 -r "$part1,$part2,$part3,$part4,$part5,$part6" -g "1,2,3,4,5,6"
elif [ "$r_value" -ge 90 ] && [ "$r_value" -le 100 ]; then
    part1=$(( r_value / 8 ))
    part2=$part1
    part3=$part1
    part4=$part1
    part5=$part1
    part6=$part1
    part7=$part1
    part8=$(( r_value - part1 - part2 - part3 - part4 - part5 - part6 - part7))
    bpu_os_test -m yolov3.hbm -d input_1.bin,input_2.bin -a yolov3_original_float_model_ -l $l_value -n 8 -r "$part1,$part2,$part3,$part4,$part5,$part6,$part7,$part8" -g "1,2,3,4,5,6,7,8"
fi


