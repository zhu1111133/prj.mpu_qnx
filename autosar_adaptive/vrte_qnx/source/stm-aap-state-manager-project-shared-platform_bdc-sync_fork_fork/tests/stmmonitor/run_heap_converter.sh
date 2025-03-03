#!/bin/bash

#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
echo "Run $0 (date: `date`, user: `whoami`, node: `hostname`)"

LOGS_DIR="./BTReports"
BINARY_PATH="_bin"
STORAGE_FOLDER="_converted_heap_logs"

#find all heap logs in BT reports
files=`find $LOGS_DIR -type f -name "heap.log*"`
counter=0
#for each heap log file run heap converter and place the result file in the storage folder
for f in $files;
do
    echo -e "$STORAGE_FOLDER/heap.log.$counter \t $f" >> "$STORAGE_FOLDER/coversion_map.log"
    python3 extras/tools/heap_trace/heap_convert.py $f $BINARY_PATH > "$STORAGE_FOLDER/heap.log.$counter"
    let "counter+=1"
done

