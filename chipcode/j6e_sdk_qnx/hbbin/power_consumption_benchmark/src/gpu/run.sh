#!/bin/bash

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
OUTPUT_DIR=$SCRIPT_DIR/output
mkdir -p $OUTPUT_DIR

# glmark2-es2-drm --run-forever --winsys-options drm-device=/dev/dri/card0 --off-screen >> $OUTPUT_DIR/data &

screen -c /system/usr/lib/graphics/j6e/graphics.conf
sleep 2
gles2-gears -interval=0  >> $OUTPUT_DIR/data &
