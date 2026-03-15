#!/bin/sh

APP="./camera_sample -c hb_j6dev.json -v vpm_config.json -r 10000 -t b11 -s 1"
LOOPS=40            # Number of loops
RUN_TIME=10          # How long to keep the program running each time (in seconds)

i=1
while [ $i -le $LOOPS ]
do
    echo "==== Run $i ===="
    $APP &                      # Start the program in the background
    APP_PID=$!                  # Record the process ID (PID)
    echo "Started process PID: $APP_PID"

    sleep $RUN_TIME             # Let the program run for a while

    echo "Stopping run $i..."
    kill $APP_PID 2>/dev/null   # Kill the process
    sleep 5                     # Wait a bit to ensure the process stops

    i=$(($i + 1))
    echo "Preparing for run $i..."
    echo
done

echo "==== All $LOOPS runs completed ===="
