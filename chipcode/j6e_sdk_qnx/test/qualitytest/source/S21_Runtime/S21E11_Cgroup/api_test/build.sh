#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end

function all()
{
	make all  || {
		echo "make failed"
		exit 1
	}
}


function clean()
{
	make clean
}

cd $(dirname $0)

# export OUT_DIR
set_out_path

cmd=$1

if [ "$cmd" = "clean" ]; then
	echo "start to clean"
	clean
elif [ "$cmd" = "all" ]; then
	echo "start to compile cgroup api test:"
	all
fi

