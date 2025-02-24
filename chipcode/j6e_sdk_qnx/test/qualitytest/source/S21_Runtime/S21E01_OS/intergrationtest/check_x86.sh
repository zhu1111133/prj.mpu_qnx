#!/bin/bash -e

count=$(find /usr/hobot/ -type f -exec file {} \; | grep x86 | wc -l)
if [ "$count" -ne 0 ]; then
    echo "Error: Found $count occurrences of 'x86'"
    exit 1
fi

count=$(find /usr/bin ! -name 'qemu-aarch64-static' -type f -exec file {} \; | grep x86 | wc -l)
if [ "$count" -ne 0 ]; then
    echo "Error: Found $count occurrences of 'x86'"
    exit 1
fi

echo "check x86 success"
exit 0
