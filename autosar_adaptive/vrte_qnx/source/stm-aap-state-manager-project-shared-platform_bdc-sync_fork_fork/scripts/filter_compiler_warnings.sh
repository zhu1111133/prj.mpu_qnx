#!/bin/bash
#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# This script filters project repo sourced warnings from
# input file and prints them to console. Expected input file format
# is the same as the one build system produces as QA artifact (warning.log)
# which contains only build warning separated by an empty line.
# Console output can be redirected to a file for storage.
#
# Usage: ./script_name FILENAME
#
#echo "Run $0 (date: `date`, user: `whoami`, node: `hostname`)"

SCRIPT_NAME=`basename "$0"`

if [ $# -eq 0 ];then
    echo $SCRIPT_NAME" Error: No filename supplied"
    echo "Usage: ./${SCRIPT_NAME} FILENAME"
    exit 1
fi

if [ ! -f "$1" ];then
    echo $SCRIPT_NAME" Error: Input file does not exist"
    exit 1
fi

WARNING_KEYWORD=": warning:"
INCLUDE="p"
EXCLUDE="d"
LINKER_WARNINGS="ld"
EXCLUDED_WARNINGS=""

#Assumes all warnings from _build folder are external sourced.
#Regular expressions can be extended to reduce the scope when above assumption is not valid.
declare -a excluded_paths=("\/_build\/" "\/\.conan\/")

for i in "${excluded_paths[@]}"; do
    EXCLUDED_WARNINGS=${EXCLUDED_WARNINGS}";"
    EXCLUDED_WARNINGS=${EXCLUDED_WARNINGS}"/$i.*${WARNING_KEYWORD}/${EXCLUDE}"
done

#as exceptional cases to exclude warnings, defines forced included ones
INCLUDED_WARNINGS="${LINKER_WARNINGS}${WARNING_KEYWORD}/${INCLUDE}"

sed "/./{H;\$!d};x;/${INCLUDED_WARNINGS}${EXCLUDED_WARNINGS}" $1
