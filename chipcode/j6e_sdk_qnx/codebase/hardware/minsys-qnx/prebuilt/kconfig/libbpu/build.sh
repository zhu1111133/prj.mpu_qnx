#!/bin/bash

# Check if the libbpu directory exists
if [ -d "./libbpu" ]; then
    echo "Found libbpu directory, starting compilation..."

    # Enter the libbpu directory
    cd libbpu || { echo "Failed to enter the libbpu directory!"; exit 1; }

    # Run make to compile
    if make; then
        echo "libbpu compiled successfully!"
    else
        echo "libbpu compilation failed. Please check the error logs!"
        exit 1
    fi

    # Return to the previous directory
    cd ..
else
    echo "libbpu directory not found. "
    exit 0
fi