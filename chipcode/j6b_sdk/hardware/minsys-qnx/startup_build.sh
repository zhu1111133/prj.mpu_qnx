#!/bin/bash
if [[ "$1" == "all" ]]; then
    make hinstall
    make install
elif [[ "$1" == "clean" ]]; then
    make clean
else
    echo "Unknown argument: $1"
fi
