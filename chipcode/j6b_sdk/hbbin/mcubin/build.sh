#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end

function mk_sbl
{	
	mkdir -p ${TARGET_DEPLOY_DIR}/sbl/
	echo "+++++++ DEBUG: CONSUME_MCU_BINS_FROM_CONAN: $CONSUME_MCU_BINS_FROM_CONAN"
	if [[ "$CONSUME_MCU_BINS_FROM_CONAN" == "False" ]]; then
		if [ "${HR_TARGET_MODE}" = "debug" ]; then
			cp ${SRC_HBBIN_DIR}/mcubin/sbl/debug/* ${TARGET_DEPLOY_DIR}/sbl/
		elif [ "${HR_TARGET_MODE}" = "release" ]; then
			cp ${SRC_HBBIN_DIR}/mcubin/sbl/release/* ${TARGET_DEPLOY_DIR}/sbl/
		fi
	else
		echo "+++++++ DEBUG: copy Conan files to ${TARGET_DEPLOY_DIR}/sbl/"
		cp ${SBL_MCU_BIN_PATH}/rpu_mpc4_ghsarm_sbl.bin ${TARGET_DEPLOY_DIR}/sbl/
		cp ${SBL_MCU_BIN_PATH}/sbl.pkg ${TARGET_DEPLOY_DIR}/sbl/
	fi
}

function mk_mcu
{
	mkdir -p ${TARGET_DEPLOY_DIR}/mcu/
	cpfiles ${SRC_HBBIN_DIR}/mcubin/mcu/ ${TARGET_DEPLOY_DIR}/
	mkdir -p ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/
	echo "+++++++ DEBUG: CONSUME_MCU_BINS_FROM_CONAN: $CONSUME_MCU_BINS_FROM_CONAN"
	if [[ "$CONSUME_MCU_BINS_FROM_CONAN" == "False" ]]; then
		if [ "${HR_TARGET_MODE}" = "debug" ]; then
			cp ${SRC_HBBIN_DIR}/mcubin/mcu_product_debug/* ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/
		elif [ "${HR_TARGET_MODE}" = "release" ]; then
			cp ${SRC_HBBIN_DIR}/mcubin/mcu_product_release/* ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/
		fi
	else
		echo "+++++++ DEBUG: copy Conan files to ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/"
		cp ${APP_1B_MCU_BIN_PATH}/rpu_mpc4_ghsarm_app.bin ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/
		cp ${APP_2B_MCU_BIN_PATH}/rpu_mpc4_ghsarm_app.bin ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/
		cp ${APP_1BB_B2_MCU_BIN_PATH}/rpu_mpc4_ghsarm_app.bin ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/
		cp ${APP_2BB_B2_MCU_BIN_PATH}/rpu_mpc4_ghsarm_app.bin ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/
		cp ${APP_2BB_B1_SVC_MCU_BIN_PATH}/rpu_mpc4_ghsarm_app.bin ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/
		cp ${APP_2BB_B2_SVC_MCU_BIN_PATH}/rpu_mpc4_ghsarm_app.bin ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/
	fi
	#unzip -o ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/J6_MCU.zip -d ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/
}


function all
{
	mk_sbl
	mk_mcu
}

function clean
{
	if [ -d "${TARGET_DEPLOY_DIR}/sbl/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/sbl/
	fi
	if [ -d "${TARGET_DEPLOY_DIR}/mcu/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/mcu/
	fi
}
echo "############## OWN_DEBUG: run chipcode/j6b_sdk/hbbin/mcubin/build.sh ##############"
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
