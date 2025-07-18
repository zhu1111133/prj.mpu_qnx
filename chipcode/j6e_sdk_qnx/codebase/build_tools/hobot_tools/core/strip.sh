#!/bin/bash
STRIP=${CROSS_COMPILE}strip

find "$1" -type f | while read -r file; do
    file_type=$(file "$file")
    
    if [[ "${file_type}" =~ "ELF" && "${file_type}" =~ "ARM" ]]; then
        ${STRIP} --strip-debug "$file"
    fi
done
