#!/bin/bash

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
OUTPUT_DIR=$SCRIPT_DIR/output
mkdir -p $OUTPUT_DIR

gles2-gears -interval=0  >> $OUTPUT_DIR/data &
