#!/bin/bash

export LD_LIBRARY_PATH=./lib/:${LD_LIBRARY_PATH}
export BPU_BUF_GROUP=true

check_range() {
    local num=$1
    if [ "$num" -lt 5 ] || [ "$num" -gt 100 ]; then
        echo "Error: Input value must be within the range (5-100)."
        exit 1
    fi
}

while getopts "r:" opt; do
    case $opt in
        r)
            value=$OPTARG
            ;;
        \?)
            echo "Invalid option: -$OPTARG" >&2
            exit 1
            ;;
    esac
done

if [ -z "$value" ]; then
    echo "Usage: $0 -r <number>"
    exit 1
fi

if ! echo "$value" | grep -qE '^[0-9]+$'; then
    echo "Error: -r parameter must be a positive integer."
    exit 1
fi

check_range $value

part1=$value
part2=0
part3=0
part4=0

if [ "$value" -ge 5 ] && [ "$value" -lt 50 ]; then
    ./bpu_os_test -m yolov3.hbm -d input_1.bin,input_2.bin -a yolov3_original_float_model_ -l 100000 -n 1 -r "$part1,$part2,$part3,$part4" -g "1"
elif [ "$value" -ge 50 ] && [ "$value" -lt 70 ]; then
    part1=$(( value / 2 ))
    part2=$(( value - part1 ))
    ./bpu_os_test -m yolov3.hbm -d input_1.bin,input_2.bin -a yolov3_original_float_model_ -l 100000 -n 2 -r "$part1,$part2,$part3,$part4" -g "1,2"
elif [ "$value" -ge 70 ] && [ "$value" -lt 90 ]; then
    part1=$(( value / 3 ))
    part2=$part1
    part3=$(( value - part1 - part2 ))
    ./bpu_os_test -m yolov3.hbm -d input_1.bin,input_2.bin -a yolov3_original_float_model_ -l 100000 -n 3 -r "$part1,$part2,$part3,$part4" -g "1,2,3"
elif [ "$value" -ge 90 ] && [ "$value" -le 100 ]; then
    part1=$(( value / 4 ))
    part2=$part1
    part3=$part1
    part4=$(( value - part1 - part2 - part3 ))
   ./bpu_os_test -m yolov3.hbm -d input_1.bin,input_2.bin -a yolov3_original_float_model_ -l 100000 -n 4 -r "$part1,$part2,$part3,$part4" -g "1,2,3,4"
fi









