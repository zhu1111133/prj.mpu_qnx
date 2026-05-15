#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end

MODULE_CUR_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
MODULE_OUT_DIR=""
PARSE_EXEC="bl31_config_parse"

if [ x"$OUTPUT_BUILD_DIR" != x"" ]; then
	MODULE_OUT_DIR=${OUTPUT_BUILD_DIR}${MODULE_CUR_DIR#$HR_TOP_DIR}
else
	MODULE_OUT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
fi

mkdir -p $MODULE_OUT_DIR

function build_dtb () {
	set -e
	if [[ $# -lt 2 ]]; then
		echo "Usage: $0 [cpp flags] [dts file]"
		exit 1
	fi

	DTS_CPP_FLAGS="-nostdinc -Iinclude -undef -D__DTS__ -x assembler-with-cpp"

	while [[ $# -gt 1 ]]; do
		DTS_CPP_FLAGS="$DTS_CPP_FLAGS $1"
		shift
	done
	shift $((OPTIND - 1))

	DTS_FILE=$1
	DTS_NAME="${DTS_FILE##*/}"
	DTS_RAW_NAME="${DTS_NAME%%.*}"

	echo "DTS_CPP_FLAGS = $DTS_CPP_FLAGS"
	echo "DTS_FILE= $DTS_FILE"
	echo "DTS_RAW_NAME = $DTS_RAW_NAME"

	if [ "$(command -v clang)" ]; then
		clang -E -Wp,-MMD,${MODULE_OUT_DIR}/${DTS_RAW_NAME}.dts.dep.tmp ${DTS_CPP_FLAGS} -o ${MODULE_OUT_DIR}/${DTS_RAW_NAME}.dts.tmp ${DTS_FILE}
	elif [ "$(command -v cpp)" ]; then
		cpp -Wp,-MD,${MODULE_OUT_DIR}/${DTS_RAW_NAME}.dts.dep.tmp ${DTS_CPP_FLAGS} -o ${MODULE_OUT_DIR}/${DTS_RAW_NAME}.dts.tmp ${DTS_FILE}
	else
		echo "no cpp and clang, make dtb failed"
		exit 1
	fi

	dtc -O dtb -o ${MODULE_OUT_DIR}/${DTS_RAW_NAME}.dtb -b 0 -d ${MODULE_OUT_DIR}/${DTS_RAW_NAME}.dts.dep.tmp ${MODULE_OUT_DIR}/${DTS_RAW_NAME}.dts.tmp

}

function build_dtb_all () {
	build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-${HR_TARGET_PROJECT}-bl31.dts
}

function build_dtb_bin () {
	$MODULE_OUT_DIR/src/$PARSE_EXEC -f $MODULE_OUT_DIR/hobot-${HR_TARGET_PROJECT}-bl31.dtb
}

function all()
{
	build_dtb_all

	make all PARSE_EXEC=$PARSE_EXEC || {
		echo "make failed"
		exit 1
	}

	build_dtb_bin || {
		echo "Update dtb failed"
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
	echo "start to compile acore cfg:"
	all
elif [ "$cmd" = "dtb_only" ]; then
	echo "start to compile acore cfg:"
	build_dtb_all
fi
