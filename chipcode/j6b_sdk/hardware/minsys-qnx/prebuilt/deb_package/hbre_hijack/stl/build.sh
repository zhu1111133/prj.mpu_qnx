#!/bin/bash

# Check if the stl directory exists
if [ -d "./stl" ]; then
    echo "Found Makefile in current directory, starting compilation stl"

    # Enter the stl directory
    cd stl

    # Run make to compile
    if make; then
        echo "stl compiled successfully!"
    else
        echo "stl compilation failed. Please check the error logs!"
        exit 1
    fi

else
    echo "stl directory not found. "
    exit 0
fi