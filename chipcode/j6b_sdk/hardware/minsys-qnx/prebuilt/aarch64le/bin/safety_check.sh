#!/bin/ksh

TARGET_FILE="/proc/config"
SEARCH_STR="safety_state:on"

while true; do
    sleep 10
    if ! cat "$TARGET_FILE" 2>/dev/null | grep -q "$SEARCH_STR"; then
        echo "$(date '+%Y-%m-%d %H:%M:%S') safety_state check failed"
        exit 1
    fi
done
