#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end

function mk_mcubin
{
	${SRC_HBBIN_DIR}/mcubin/build.sh all
}

function mk_clean_mcubin
{
	${SRC_HBBIN_DIR}/mcubin/build.sh clean
}

function mk_fpt
{
	mkdir -p ${TARGET_DEPLOY_DIR}/fpt
	cp -r ${SRC_HBBIN_DIR}/fpt/${PART_MISC_ENC_MODE}/* ${TARGET_DEPLOY_DIR}/fpt/
	if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ]; then
		if [ -n "${HR_BASE_BOARD_TYPE}" ]; then
			PRJ_ROOT_DIR_XX="${SRC_HBBIN_DIR%/*/*/*}"
			PRJ_ROOT_DIR_XX="$(realpath "${PRJ_ROOT_DIR_XX}")"
			RB_CUSTOMER_NAME_L="${HR_BASE_BOARD_TYPE}"
			if [ "${RB_CUSTOMER_NAME_L}" = "midtrim" ]; then
				if [ -n "${RB_CUSTOMER_NAME}" ]; then
					RB_CUSTOMER_NAME_L="${RB_CUSTOMER_NAME}"
				else
					RB_CUSTOMER_NAME_L="jetour"
				fi
			fi
			if [[ "$RB_CUSTOMER_NAME_L" == *_qnx ]]; then
				RB_CUSTOMER_NAME_L="${RB_CUSTOMER_NAME_L%_qnx}"
			fi
			echo "RB_CUSTOMER_NAME: ${RB_CUSTOMER_NAME_L}"
			DEST_PATH="${SRC_HBBIN_DIR}/fpt/flash_key_kms.pkg"
			FILE_PATH="${PRJ_ROOT_DIR_XX}/system/security/${RB_CUSTOMER_NAME_L}/kms_sign_scripts/flash_key_kms.pkg"
			if [ -e "$FILE_PATH" ]; then
				echo "flash pub key copyed for:${RB_CUSTOMER_NAME_L}"
				echo "flash pub key file src:${FILE_PATH} "
				echo "flash pub key file dest:${DEST_PATH} "
				cp ${FILE_PATH} ${DEST_PATH}
			else
				echo "flash pub key no exit: ${FILE_PATH}"
				exit 1;
			fi
		else
			echo "No customer specified when copy ser flash pub key"
			exit 1;
		fi
		cp ${SRC_HBBIN_DIR}/fpt/flash_key_kms.pkg ${TARGET_DEPLOY_DIR}/fpt/flash_key.pkg
	else
		cp ${SRC_HBBIN_DIR}/fpt/flash_key.pkg ${TARGET_DEPLOY_DIR}/fpt/flash_key.pkg
	fi
	cp ${TARGET_DEPLOY_DIR}/fpt/${FLASH_MODEL}/xspicp_nose_a.pkg ${TARGET_DEPLOY_DIR}/fpt/xspicp_nose.pkg
	cp ${TARGET_DEPLOY_DIR}/fpt/${FLASH_MODEL}/xspicp_se_a.pkg ${TARGET_DEPLOY_DIR}/fpt/xspicp_se.pkg
	cp ${TARGET_DEPLOY_DIR}/fpt/mx25/xspicp_nose_a.pkg ${TARGET_DEPLOY_DIR}/fpt/xspicp_nose_mx25.pkg
	cp ${TARGET_DEPLOY_DIR}/fpt/mx25/xspicp_se_a.pkg ${TARGET_DEPLOY_DIR}/fpt/xspicp_se_mx25.pkg

	if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ]; then
		python3 ${SRC_HBBIN_DIR}/fpt/gen_fpt.py -f ${SRC_HBBIN_DIR}/fpt/${PART_MISC_ENC_MODE}/fpt.json
		python3 ${SRC_HBBIN_DIR}/fpt/gen_fpt.py -f ${SRC_HBBIN_DIR}/fpt/${PART_MISC_ENC_MODE}/fpt_nose.json
		if [ "${PART_MISC_ENC_MODE}" = "fips" ]; then
			python3 ${SRC_HBBIN_DIR}/fpt/gen_fpt.py -f ${SRC_HBBIN_DIR}/fpt/${PART_MISC_ENC_MODE}/fpt_mx25.json
			python3 ${SRC_HBBIN_DIR}/fpt/gen_fpt.py -f ${SRC_HBBIN_DIR}/fpt/${PART_MISC_ENC_MODE}/fpt_nose_mx25.json
		fi
	fi
}

function mk_bl31
{
	if [ "${HR_TARGET_MODE}" = "debug" ]; then
		mkdir -p ${TARGET_DEPLOY_DIR}/bl31/
		cpfiles ${SRC_HBBIN_DIR}/boot/j6e/debug/bl31.bin ${TARGET_DEPLOY_DIR}/bl31/
	elif [ "${HR_TARGET_MODE}" = "release" ]; then
		mkdir -p ${TARGET_DEPLOY_DIR}/bl31/
		cpfiles ${SRC_HBBIN_DIR}/boot/j6e/release/bl31.bin ${TARGET_DEPLOY_DIR}/bl31/
	fi
}

function mk_misc
{
	mkdir -p ${TARGET_DEPLOY_DIR}/misc/
	cpfiles ${SRC_HBBIN_DIR}/misc/ ${TARGET_DEPLOY_DIR}/
}

function mk_acore_cfg
{
	local board='j6e'

	${SRC_HBBIN_DIR}/boot/${board}/bl31-dts/build.sh all

	mkdir -p ${TARGET_DEPLOY_DIR}/acore_cfg/
	cpfiles ${OUTPUT_BUILD_DIR}/hbbin/boot/${board}/bl31-dts/hobot-j6e-fpga-bl31.dtb ${TARGET_DEPLOY_DIR}/acore_cfg/
	cpfiles ${OUTPUT_BUILD_DIR}/hbbin/boot/${board}/bl31-dts/hobot-j6e-bl31.dtb ${TARGET_DEPLOY_DIR}/acore_cfg/
	cpfiles ${OUTPUT_BUILD_DIR}/hbbin/boot/${board}/bl31-dts/hobot-bl31-dtb.bin ${TARGET_DEPLOY_DIR}/acore_cfg/
}

function mk_hsm
{
	mkdir -p ${TARGET_DEPLOY_DIR}/hsm/
	cp -r ${SRC_HBBIN_DIR}/hsm/${HR_TARGET_MODE}/${PART_MISC_ENC_MODE}/flash/* ${TARGET_DEPLOY_DIR}/hsm/
	cp -r ${SRC_HBBIN_DIR}/hsm/${HR_TARGET_MODE}/${PART_MISC_ENC_MODE}/flash/* ${PRODUCT_IMAGE_DIR}/
	mkdir -p ${TARGET_DEPLOY_DIR}/hsm_ohp/
	cp -r ${SRC_HBBIN_DIR}/hsm/ohp/* ${TARGET_DEPLOY_DIR}/hsm_ohp/
}

function mk_keyimage
{
	if [ "${PART_MISC_ENC_MODE}" = "fips" ]; then
		${SRC_HOBOT_TOOLS_DIR}/keyimage_tools/key_image.sh debug ${SRC_HOBOT_TOOLS_DIR}/keyimage_tools/key_image.json
		cp ${SRC_HOBOT_TOOLS_DIR}/keyimage_tools/out/keyimage.bin ${SRC_HBBIN_DIR}/keyimage/${PART_MISC_ENC_MODE}/keyimage.bin
		${SRC_HOBOT_TOOLS_DIR}/keyimage_tools/key_image.sh debug recovery ${SRC_HOBOT_TOOLS_DIR}/keyimage_tools/key_image.json
		cp ${SRC_HOBOT_TOOLS_DIR}/keyimage_tools/out/keyimage_r.bin ${SRC_HBBIN_DIR}/keyimage/${PART_MISC_ENC_MODE}/recovery/keyimage.bin
	else
		${SRC_HOBOT_TOOLS_DIR}/keyimage_tools/key_image.sh debug ${SRC_HOBOT_TOOLS_DIR}/keyimage_tools/key_image_oscca.json
		cp ${SRC_HOBOT_TOOLS_DIR}/keyimage_tools/out/keyimage.bin ${SRC_HBBIN_DIR}/keyimage/${PART_MISC_ENC_MODE}/keyimage.bin
		${SRC_HOBOT_TOOLS_DIR}/keyimage_tools/key_image.sh debug recovery ${SRC_HOBOT_TOOLS_DIR}/keyimage_tools/key_image_oscca.json
		cp ${SRC_HOBOT_TOOLS_DIR}/keyimage_tools/out/keyimage_r.bin ${SRC_HBBIN_DIR}/keyimage/${PART_MISC_ENC_MODE}/recovery/keyimage.bin
	fi
	mkdir -p ${TARGET_DEPLOY_DIR}/keyimage
	cp -r ${SRC_HBBIN_DIR}/keyimage/${PART_MISC_ENC_MODE}/* ${TARGET_DEPLOY_DIR}/keyimage/
}

function mk_ddr
{
	TARGET="board_j6e_a78"
	OUT_BIN="ddrc_init_a78.bin"
	OUT_DIR="${TARGET_DEPLOY_DIR}/ddr/"

	echo "out dir is ${OUT_DIR}"
	pushd ddr
	./build.py $TARGET --re_build -o=${OUT_DIR}
	cp ${OUT_DIR}/${TARGET}/${OUT_BIN} ${OUT_DIR}
	popd
}

function mk_scp
{
	cpfiles ${SRC_HBBIN_DIR}/scp/ ${TARGET_DEPLOY_DIR}/
}

function mk_r52stl
{
	cpfiles ${SRC_HBBIN_DIR}/r52stl/ ${TARGET_DEPLOY_DIR}/
}

function mk_power_consumption_benchmark
{
	${SRC_HBBIN_DIR}/power_consumption_benchmark/build.sh
}

function mk_static_indicator_benchmark
{
	${SRC_HBBIN_DIR}/static_indicator_benchmark/build.sh
}

function mk_qnxdtb
{
	${SRC_HBBIN_DIR}/qnxdts/build.sh all
}

function all
{
	mk_mcubin

	mk_fpt
	mk_bl31
	mk_acore_cfg
	mk_hsm
	mk_keyimage
	mk_ddr
	mk_misc
	mk_scp
	mk_r52stl
	mk_power_consumption_benchmark
	mk_static_indicator_benchmark
	mk_qnxdtb
}

function clean
{
	mk_clean_mcubin

	if [ -d "${TARGET_DEPLOY_DIR}/fpt/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/fpt/
	fi
	if [ -d "${TARGET_DEPLOY_DIR}/bl31/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/bl31/
	fi
	if [ -d "${TARGET_DEPLOY_DIR}/acore_cfg/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/acore_cfg/
		rm -rf ${OUTPUT_BUILD_DIR}/hbbin/boot/*
	fi
	if [ -d "${TARGET_DEPLOY_DIR}/hsm/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/hsm/
	fi
	if [ -d "${TARGET_DEPLOY_DIR}/keyimage/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/keyimage/
	fi
	if [ -d "${TARGET_DEPLOY_DIR}/ddrc/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/ddrc/
	fi
	if [ -d "${TARGET_DEPLOY_DIR}/misc/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/misc/
	fi
	if [ -d "${TARGET_DEPLOY_DIR}/scp/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/scp/
	fi
	if [ -d "${TARGET_DEPLOY_DIR}/r52stl/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/r52stl/
	fi
	if [ -d "$TARGET_PRODUCT_DIR/tools" ]; then
		rm -rf $TARGET_PRODUCT_DIR/tools/power_consumption_benchmark_tool*
	fi
	if [ -d "$TARGET_PRODUCT_DIR/tools" ]; then
		rm -rf $TARGET_PRODUCT_DIR/tools/static_indicator_benchmark_tool*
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
