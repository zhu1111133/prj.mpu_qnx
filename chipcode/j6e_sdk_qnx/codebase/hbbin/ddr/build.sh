#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end

function all
{
	TARGET="board_j6e_r52"
	OUT_BIN="ddrc_init_r52.bin"

	echo "out dir is ${OUT_DIR}"
	./build.py $TARGET --re_build -o=${OUT_DIR}
	cpfiles ${OUT_DIR}/${TARGET}/${OUT_BIN} ${TARGET_DEPLOY_DIR}/ddr/
}

function clean
{
	echo "no need clean"
}

cd ${SRC_DDR_DIR}

# export OUT_DIR
set_out_path

cmd=$1

if [ "$cmd" = "clean" ]
then
	echo "start to clean"
	clean
else
	# start to build
	echo "start to compile ddr:"
	all
fi
