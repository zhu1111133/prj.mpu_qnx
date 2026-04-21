#!/bin/bash

find $1 -type f | while read -r file; do
    if file "$file" | grep -q "ELF"; then
        if file "$file" | grep -q "not stripped"; then
            echo "Stripping: $file"
            ${QNX_HOST}/usr/bin/ntoaarch64-strip "$file"
        else
            echo "Already stripped: $file"
        fi
    fi
done
