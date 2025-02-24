#!/bin/bash

insmod hobot_acore_dma.ko
NUM_RESTARTS=3
./test_acore_dma -c 1 -l 1000 -a 0 -m 0 -s 0 &
./test_acore_dma -c 2 -l 1000 -a 0 -m 0 -s 0 &
./test_acore_dma -c 4 -l 1000 -a 0 -m 0 -s 0 &
./test_acore_dma -c 8 -l 1000 -a 0 -m 0 -s 0 &

for ((i = 1; i <= NUM_RESTARTS; i++))
do
    sleep 5
    kill -9 "$(pgrep -f "test_acore_dma -c 1")"
    kill -9 "$(pgrep -f "test_acore_dma -c 8")"
    ./test_acore_dma -c 1 -l 1000 -a 0 -m 0 -s 0 &
    ./test_acore_dma -c 8 -l 1000 -a 0 -m 0 -s 0 &

    sleep 2
done

