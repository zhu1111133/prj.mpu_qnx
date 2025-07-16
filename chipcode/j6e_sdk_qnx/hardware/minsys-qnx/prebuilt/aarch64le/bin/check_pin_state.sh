#!/bin/bash

hw_name=$(cat /sys/class/boardinfo/hw_name)

case "$hw_name" in
    "Zeekr")
        result=$(/system/bin/check_pin_state_zeekr.sh)
        ;;
    *)
        echo "Unknown hardware: $hw_name"
        ;;
esac

echo "$result"
