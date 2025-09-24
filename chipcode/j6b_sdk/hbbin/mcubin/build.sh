#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end

function mk_sbl
{
	if [ "${HR_TARGET_MODE}" = "debug" ]; then
		mkdir -p ${TARGET_DEPLOY_DIR}/sbl/
		cp -r ${SRC_HBBIN_DIR}/mcubin/sbl/debug/* ${TARGET_DEPLOY_DIR}/sbl/
	elif [ "${HR_TARGET_MODE}" = "release" ]; then
		mkdir -p ${TARGET_DEPLOY_DIR}/sbl/
		cp -r ${SRC_HBBIN_DIR}/mcubin/sbl/release/* ${TARGET_DEPLOY_DIR}/sbl/
	fi
}

function mk_mcu
{
	mkdir -p ${SRC_HBBIN_DIR}/mcubin/mcu/J6_MCU_ALL/
	if [ "${HR_TARGET_MODE}" = "debug" ]; then
		cp -r ${SRC_HBBIN_DIR}/mcubin/mcu_product_debug/* ${SRC_HBBIN_DIR}/mcubin/mcu/J6_MCU_ALL/		
	elif [ "${HR_TARGET_MODE}" = "release" ]; then
		cp -r ${SRC_HBBIN_DIR}/mcubin/mcu_product_release/* ${SRC_HBBIN_DIR}/mcubin/mcu/J6_MCU_ALL/		
	fi
	mkdir -p ${TARGET_DEPLOY_DIR}/mcu/
	cpfiles ${SRC_HBBIN_DIR}/mcubin/mcu/ ${TARGET_DEPLOY_DIR}/
	# unzip -o ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/J6_MCU.zip -d ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/
}

function mk_mcu_cfg
{
	${SRC_HBBIN_DIR}/mcubin/mcu_cfg/build.sh
	mkdir -p ${TARGET_DEPLOY_DIR}/mcu_cfg/
	cpfiles ${OUTPUT_BUILD_DIR}/hbbin/mcubin/mcu_cfg/PMCfg.bin ${TARGET_DEPLOY_DIR}/mcu_cfg/
}

function all
{
	mk_sbl
	mk_mcu
	mk_mcu_cfg
}

function clean
{
	if [ -d "${TARGET_DEPLOY_DIR}/sbl/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/sbl/
	fi
	if [ -d "${TARGET_DEPLOY_DIR}/mcu/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/mcu/
	fi
	if [ -d "${TARGET_DEPLOY_DIR}/mcu_cfg/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/mcu_cfg/
	fi
}

cd ${SRC_HBBIN_DIR}

# export OUT_DIR
set_out_path

cmd=$1

if [ "$cmd" = "clean" ]
then
    echo "start to clean"
    clean
else
    # start to build
    echo "start to make hbbin:"
    all
fi
