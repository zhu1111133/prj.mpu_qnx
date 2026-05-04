#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e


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
	DTS_RAW_NAME=${DTS_FILE/%.dts}

	echo "DTS_CPP_FLAGS = $DTS_CPP_FLAGS"
	echo "DTS_FILE= $DTS_FILE"
	echo "DTS_RAW_NAME = $DTS_RAW_NAME"

	if [ "$(command -v clang)" ]; then
		clang -E -Wp,-MMD,${DTS_RAW_NAME}.dts.dep.tmp ${DTS_CPP_FLAGS} -o ${DTS_RAW_NAME}.dts.tmp ${DTS_FILE}
	elif [ "$(command -v cpp)" ]; then
		cpp -Wp,-MD,${DTS_RAW_NAME}.dts.dep.tmp ${DTS_CPP_FLAGS} -o ${DTS_RAW_NAME}.dts.tmp ${DTS_FILE}
	else
		echo "no cpp and clang, make dtb failed"
		exit 1
	fi

	dtc -O dtb -o ${DTS_RAW_NAME}.dtb -b 0 -d ${DTS_RAW_NAME}.dts.dep.tmp ${DTS_RAW_NAME}.dts.tmp
	if [ x"$OUTPUT_BUILD_DIR" != x"" ]; then
		mv ${DTS_RAW_NAME}.dtb $MODULE_OUT_DIR
	fi

	rm ${DTS_RAW_NAME}.dts.dep.tmp
	rm ${DTS_RAW_NAME}.dts.tmp

}

function update_extlinux_conf () {
	set -e
	local EXTLINUX_CONF_PATH="$(dirname "${MODULE_CUR_DIR}")/device/horizon/j6/extlinux/extlinux.conf"
	
	if [ ! -f "$EXTLINUX_CONF_PATH" ]; then
		echo "Warning: extlinux.conf not found at $EXTLINUX_CONF_PATH"
		return 0
	fi
	
	echo "Updating extlinux.conf default entry based on build mode: ${HR_TARGET_MODE}"
	
	if [ "${HR_TARGET_MODE}" = "debug" ]; then
		# Set default to debug kernel entry by removing any -release suffix
		sed -i 's/^default \(.*\)-kernel-release/default \1-kernel/' "$EXTLINUX_CONF_PATH"
	elif [ "${HR_TARGET_MODE}" = "release" ]; then
		# Set default to release kernel entry by adding -release suffix
		sed -i 's/^default \(.*\)-kernel$/default \1-kernel-release/' "$EXTLINUX_CONF_PATH"
	fi
	
	echo "Updated default entry in extlinux.conf to: $(grep '^default' "$EXTLINUX_CONF_PATH")"
}

function build_dtb_all () {
	if [ "${HR_TARGET_MODE}" = "debug" ]; then
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-1b-b0.dts
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-1b-b2.dts
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-1b-c0.dts
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-2b-b0.dts
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-2b-b1.dts
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-2b-b2.dts
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-2b-c0.dts
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-2b-chery.dts
	elif [ "${HR_TARGET_MODE}" = "release" ]; then
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-1b-b0-release.dts
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-1b-b2-release.dts
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-1b-c0-release.dts
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-2b-b0-release.dts
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-2b-b1-release.dts
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-2b-b2-release.dts
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-2b-c0-release.dts
		build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-2b-chery-release.dts
	fi
	build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-1b-ion-ext.dts
	build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-2bb-svc.dts
	build_dtb -I$MODULE_CUR_DIR/include $MODULE_CUR_DIR/hobot-j6b-mpc4-2bb-b2-svc.dts
	
	# Update extlinux.conf to use correct kernel entry based on build mode
	update_extlinux_conf
}

function all()
{
	build_dtb_all > /dev/null 2>&1
}


function clean()
{
	make clean
}

cd $(dirname $0)

cmd=$1

if [ "$cmd" = "clean" ]; then
	echo "start to clean"
	clean
elif [ "$cmd" = "all" ]; then
	echo "start to compile acore cfg:"
	all
fi
