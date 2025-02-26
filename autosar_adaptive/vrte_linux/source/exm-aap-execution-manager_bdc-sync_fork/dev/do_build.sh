#!/usr/bin/bash

# Simple helper script to launch a build and redirect
# output so any compiler errors can easily be seen.

# GTEST generates some warnings, so these need to be filtered out.

if	( [[ $1 = bt ]] || [[ $1 = ut ]] ) && \
	( [[ $2 == linux ]] || [[ $2 == qnx ]] ) ; then
	clear
	logfile=`dirname $0`/build_$1_$2.log
	echo Executing a $1 build of $2
	echo Writing compiler errors and warnings to the console and the complete log to $logfile
	`dirname $0`/$1/build/$1_build.sh $2 2>&1 | tee $logfile | grep -v "warning: \"GTEST_\|warning: \"_MSC_VER" | grep -C 5 "error:\|warning:"
	echo Show the end of the build log...
	tail $logfile
else
	echo Usage: $0 { bt \| ut } { linux \| qnx }
fi
