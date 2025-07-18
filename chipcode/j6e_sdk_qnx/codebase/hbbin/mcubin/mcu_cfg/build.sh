#!/bin/bash

MODULE_CUR_DIR=$(dirname "$(readlink -f "$0")")
MODULE_OUT_DIR=""

if [ x"$OUTPUT_BUILD_DIR" != x"" ]; then
	MODULE_OUT_DIR=${OUTPUT_BUILD_DIR}${MODULE_CUR_DIR#$HR_TOP_DIR}
else
	MODULE_OUT_DIR=$(dirname "$(readlink -f "$0")")
fi

mkdir -p $MODULE_OUT_DIR

gcc -I$MODULE_CUR_DIR/include/ $MODULE_CUR_DIR/PMCfgToBin.c -o $MODULE_CUR_DIR/PMCfgToBin

chmod +x $MODULE_CUR_DIR/PMCfgToBin

cd $MODULE_CUR_DIR

./PMCfgToBin

mv ./PMCfg.bin $MODULE_OUT_DIR

rm ./PMCfgToBin
