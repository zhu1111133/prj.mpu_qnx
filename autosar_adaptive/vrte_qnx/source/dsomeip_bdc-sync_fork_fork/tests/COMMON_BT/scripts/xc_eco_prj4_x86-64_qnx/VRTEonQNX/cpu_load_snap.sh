#!/bin/sh
set -x
EVENT=${1:-noname_event}
FILE=${2:-/tmp/cpu_load.dat}    

echo "#[$(date): ${EVENT}]" >> "${FILE}"
top -b -i 1 | grep -e Mem -e "CPU states" | awk '{gsub(/\x1B\[[0-9;]*[mK]/, "")} 1'  >> "${FILE}"
