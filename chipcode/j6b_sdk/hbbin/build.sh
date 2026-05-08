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
	mkdir -p ${TARGET_DEPLOY_DIR}/ivf
	cp ${SRC_HBBIN_DIR}/fpt/flash_key.pkg ${TARGET_DEPLOY_DIR}/fpt/
	cd fpt/hpack
	./mk_pkg.sh ${FLASH_MODEL}
	cd -

	cd fpt
	./gen_fpt.py -f ./fips/fpt_nose.json
	./gen_fpt.py -f ./fips/fpt.json
	./gen_fpt.py -f ./fips/fpt_L0.json
	cd -

	cd ${SRC_HBBIN_DIR}/fpt/hpack/
	export HPACK_KEY_PATH=${PART_CRYPT_KEY_PATH}/hpack/
	python3 scripts/hb_pack.py add_mac:L2:fpt ${TARGET_DEPLOY_DIR}/fpt/fpt.bin configs/fpt_gd25.json
	python3 scripts/hb_pack.py add_mac:L0:fpt ${TARGET_DEPLOY_DIR}/fpt/fpt_L0.bin configs/fpt_gd25.json
	cd -
}

function mk_bl31
{
	if [ "${HR_TARGET_MODE}" = "debug" ]; then
		mkdir -p ${TARGET_DEPLOY_DIR}/bl31/
		cpfiles ${SRC_HBBIN_DIR}/boot/j6b/debug/bl31.bin ${TARGET_DEPLOY_DIR}/bl31/
	elif [ "${HR_TARGET_MODE}" = "release" ]; then
		mkdir -p ${TARGET_DEPLOY_DIR}/bl31/
		cpfiles ${SRC_HBBIN_DIR}/boot/j6b/release/bl31.bin ${TARGET_DEPLOY_DIR}/bl31/
	fi
}

function mk_misc
{
	mkdir -p ${TARGET_DEPLOY_DIR}/misc/
	cpfiles ${SRC_HBBIN_DIR}/misc/ ${TARGET_DEPLOY_DIR}/
}

function mk_static_bin
{
	cpfiles ${SRC_HBBIN_DIR}/static_config/ ${TARGET_DEPLOY_DIR}/
}

function mk_acore_cfg
{
	${SRC_HBBIN_DIR}/boot/${HR_TARGET_PROJECT}/bl31-dts/build.sh all

	mkdir -p ${TARGET_DEPLOY_DIR}/acore_cfg/
	cp ${OUTPUT_BUILD_DIR}/${HB_PKG_HBBIN_PATH}/boot/${HR_TARGET_PROJECT}/bl31-dts/hobot-${HR_TARGET_PROJECT}-bl31.dtb ${TARGET_DEPLOY_DIR}/acore_cfg/hobot-j6x-bl31.dtb
}

function mk_hsm
{
	mkdir -p ${TARGET_DEPLOY_DIR}/hsm/
	mkdir -p ${TARGET_DEPLOY_DIR}/hsm_ohp/
	mkdir -p ${TARGET_DEPLOY_DIR}/hsm_testkey/
	cd ${SRC_HBBIN_DIR}/hsm/
	./mk_pkg.sh
	cd -
}

function mk_keyimage
{
	# Derive workspace root from SRC_HBBIN_DIR (hbbin -> j6b_sdk -> chipcode -> ws root)
	local _ws_root="${SRC_TOP_DIR:-$(cd "${SRC_HBBIN_DIR}/../../.." && pwd)}"
	mkdir -p ${TARGET_DEPLOY_DIR}/keyimage
	cp -r ${SRC_HBBIN_DIR}/keyimage/${PART_MISC_ENC_MODE}/* ${TARGET_DEPLOY_DIR}/keyimage/
	bash "${_ws_root}/system/security/keyimage/deploy_keyimage.sh"
}

function mk_ddr
{
        TARGET="board_j6b_r52"
        OUT_BIN="ddrc_init_r52.bin"
	OUT_DIR="${TARGET_DEPLOY_DIR}/ddr/"

	echo "out dir is ${OUT_DIR}"
	pushd ddr
	./build.py $TARGET --re_build -o=${OUT_DIR}
	cp ${OUT_DIR}/${TARGET}/${OUT_BIN} ${OUT_DIR}
	# popd
    #     python3 ${SRC_HBBIN_DIR}/mcubin/merge_bin.py \
    #             ${TARGET_DEPLOY_DIR}/sbl/J6B_BootLoader_DEBUG_NoDDR.bin \
    #             ${OUT_DIR}/${OUT_BIN} \
    #             ${TARGET_DEPLOY_DIR}/sbl/J6_BootLoader_DEBUG.bin
}

function mk_scp
{
	cpfiles ${SRC_HBBIN_DIR}/scp/ ${TARGET_DEPLOY_DIR}/
}

function mk_r52stl
{
	cpfiles ${SRC_HBBIN_DIR}/r52stl/ ${TARGET_DEPLOY_DIR}/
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
	mk_static_bin
	mk_scp
	mk_r52stl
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
	if [ -d "${TARGET_DEPLOY_DIR}/static_config/" ]; then
		rm -rf ${TARGET_DEPLOY_DIR}/static_config/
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
