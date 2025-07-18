#!/bin/ksh

THRESHOLD=3000
LOG_FILE="/log/ps_all.txt"

while true; do
    PROC_COUNT=$(pidin ar | wc -l)

    if [ "$PROC_COUNT" -gt "$THRESHOLD" ]; then
        echo "$(date): Process count ($PROC_COUNT) exceeds threshold ($THRESHOLD)"
        echo "==========================" >> $LOG_FILE
        echo "$(date)" >> $LOG_FILE
        pidin -F "%a %A" >> $LOG_FILE
    fi
    sleep 3
done
