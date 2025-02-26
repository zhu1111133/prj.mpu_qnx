#!/bin/bash

#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
echo "Run $0 (date: `date`, user: `whoami`, node: `hostname`)"

argLen=$#

firstArg=$1

helpFunc()
{
    echo "Welcome to Memory Comparison Tool"
    echo
    echo "You run the command as described below:"
    echo "./deployment-memory-checker.sh <param1> <param2> <param3> ..."
    echo
    echo "<param1>: It will be \"1\" or \"2\""
    echo "1: Compare the size of binary and libraries between the HEAD version and the current commit (Feature branch)"
    echo "2: Compare the size of binary and libraries of many released versions, draw the chart"
    echo
    echo "<param2>, <param3>, ...: These are the versions which you want to compare the memory size"
    echo "With each version, you need to determine the repository for it by adding \"p-\" or \"s-\""
    echo "\"p-\": The released version belongs to project repository, e.g: p-vcup-r20-10, p-HEAD"
    echo "\"s-\": The released version belongs to shared project repository, e.g: e.g: s-prp-r21-01, s-HEAD"
    echo
    echo "Example:"
    echo "./deployment-memory-checker.sh 1 s-HEAD F_ARA_LOG_AR1911"
    echo "./deployment-memory-checker.sh 2 p-HEAD p-vcup-r20-06 p-vcup-r20-08 p-vcup-r20-10 p-vcup-r21-01"
}

flag=true

if [ "$1" == "-h" ]; then
    helpFunc

    flag=false
fi

if [ $firstArg == "1" ] && [ $(($argLen - 1)) -ne 2 ]; then
    echo "Please run ./deployment-memory-checker.sh -h"
    exit 1
fi

if [ $firstArg == "2" ] && [ $(($argLen - 1)) -lt 2 ]; then
    echo "Please run ./deployment-memory-checker.sh -h"
    exit 1
fi

argStr=""
for argItem in $@
do
    argStr+=$argItem
    argStr+=" "
done

if [ $flag = true ]; then
    echo "python3 deployment-memory-checker.py $argStr"
    python3 deployment-memory-checker.py $argStr
fi
