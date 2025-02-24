#!/bin/bash

err=0
blacklist_paths=("/proc" "/app" "/dev" "/run" "/media" "/tmp")

for dir in /*; do
    skip_check=false
    for path in "${blacklist_paths[@]}"; do
        if [ "$dir" == "$path" ]; then
            skip_check=true
            break
        fi
    done

    if [ "$skip_check" == false ] && [ -d "$dir" ]; then
        find "$dir" -group root | while read -r file; do
            if [ -L "$file" ]; then
                continue
            fi
            if [[ $file == "/sys/fs/cgroup/memory"* || $file == "/var/tmp"* ]]; then
                continue
            fi
            permissions=$(stat -c "%A" "$file")
            if [[ ${permissions:8:1} == "w" ]]; then
                ((err++))
                echo "Error: $file has write permission for others ($permissions)"
            fi
        done
    fi
done

if [ "$err" -ne 0 ]; then
    echo "err count $err"
    exit 1
fi

echo "dac check success"
exit 0
