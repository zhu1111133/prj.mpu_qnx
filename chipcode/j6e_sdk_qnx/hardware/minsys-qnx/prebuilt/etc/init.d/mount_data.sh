#!/bin/sh

waitfor /userdata 1
if [ ! -d "/userdata/data" ]; then
    echo "/userdata/data not exist, creating ..."
    mkdir -p /userdata/data
fi