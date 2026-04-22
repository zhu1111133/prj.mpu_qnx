#!/bin/ksh

BOARD_NAME_FILE="/sys/class/boardinfo/board_name"
TARGET_BOARD="J6B_EVM_PLUS_V1.0"

if [ ! -f "$BOARD_NAME_FILE" ]; then
    echo "boardname $BOARD_NAME_FILE not exist"
    exit 1
fi

current_board=$(cat "$BOARD_NAME_FILE" | tr -d ' \n')

if [ "$current_board" = "J6B_EVM_PLUS_V1.0" ]; then
    echo "J6B_EVM_PLUS_V1.0, Check eth ready"
    exit 0
fi

if [ "$current_board" = "J6B_LEMON_V1.0" ]; then
    echo "J6B_LEMON_V1.0, Check eth ready"
    exit 0
fi

DEVICE_NODE="/dev/io-sock/devs-dwceqos.so/dwceqos0"
TIMEOUT=30000
INTERVAL=200
elapsed=0

while [ $elapsed -lt $TIMEOUT ]; do
    if [ -e "$DEVICE_NODE" ]; then
        echo "Check eth ready"
        exit 0
    fi
    elapsed=$(echo "$elapsed + $INTERVAL" | bc)
done

echo "Check eth ready failed"
exit 1
