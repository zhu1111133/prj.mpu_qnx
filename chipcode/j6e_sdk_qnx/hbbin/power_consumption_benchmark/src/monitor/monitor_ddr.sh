#!/bin/bash

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PATH=$PATH:$SCRIPT_DIR/bin

OUTPUT_DIR=$SCRIPT_DIR/output
OUTPUT_FILE=$OUTPUT_DIR/ddr_bandwidth


function get_ddr_bandwidth () {
    mkdir -p $OUTPUT_DIR
    touch $OUTPUT_FILE
    truncate -s 0 $OUTPUT_FILE

    #TODO: need to transplant
    # hrut_ddr -t all -p 1000000 -n 1 >> $OUTPUT_FILE
}

while getopts "s" opt; do
    case $opt in
        s)
            get_ddr_bandwidth
            ;;
        \?)
            exit 1
            ;;
    esac
done
