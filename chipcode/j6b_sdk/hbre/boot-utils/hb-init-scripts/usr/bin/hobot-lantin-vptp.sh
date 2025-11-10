#!/bin/bash

LANTIN_VPTP_NAME="/dev/lantin_vptp"

find_lantin_vptp_dev() {
    if test -e "$LANTIN_VPTP_NAME"; then
        echo "$LANTIN_VPTP_NAME"
        return 0
    fi
    return 1
}

echo "Start to init lantin vptp service"

dev_name=$(find_lantin_vptp_dev)

if [ -n "$dev_name" ]; then
    echo "Found lantin_vptp at $dev_name, starting phc2sys to sync time..."

    phc2sys -c "$dev_name" -s CLOCK_REALTIME -S 1.0 -O 0 -l 5
else
    echo "No found lantin_vptp"
fi

