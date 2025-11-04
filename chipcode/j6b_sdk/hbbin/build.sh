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
	cp ${SRC_HBBIN_DIR}/fpt/flash_key.pkg ${TARGET_DEPLOY_DIR}/fpt/
	cd fpt/hpack
	./mk_pkg.sh ${FLASH_MODEL}
	cd -
	cp -r ${SRC_HBBIN_DIR}/fpt/${PART_MISC_ENC_MODE}/* ${TARGET_DEPLOY_DIR}/fpt/
	cp ${TARGET_DEPLOY_DIR}/fpt/${FLASH_MODEL}/hscp_nose_a.pkg ${TARGET_DEPLOY_DIR}/fpt/hscp_nose.pkg
	cp ${TARGET_DEPLOY_DIR}/fpt/${FLASH_MODEL}/hscp_se_a.pkg ${TARGET_DEPLOY_DIR}/fpt/hscp_se.pkg
	mkdir -p ${TARGET_DEPLOY_DIR}/ivf
	cp ${TARGET_DEPLOY_DIR}/fpt/ivf_se.pkg  ${TARGET_DEPLOY_DIR}/ivf/
	cp ${TARGET_DEPLOY_DIR}/fpt/ivf_se_L0.pkg  ${TARGET_DEPLOY_DIR}/ivf/
	cp ${TARGET_DEPLOY_DIR}/fpt/ivf_nose.pkg ${TARGET_DEPLOY_DIR}/ivf/

	cd fpt
	./gen_fpt.py -f ./fips/fpt_nose.json
	./gen_fpt.py -f ./fips/fpt.json
	./gen_fpt.py -f ./fips/fpt_L0.json
	cd -

	cd ${SRC_HBBIN_DIR}/fpt/hpack/
	./hpack -f ./xml/j6b/j6b_file_info.xml -a 0 -s 1 -p 0 -k 0 -n -g ${TARGET_DEPLOY_DIR}/fpt/fpt.bin
	KEY_PATH=${PART_CRYPT_KEY_PATH}/hpack/keys/
	mv $KEY_PATH/efusekey/efuse_hck.key $KEY_PATH/efusekey/efuse_hck.key.old
	dd if=/dev/zero of=$KEY_PATH/efusekey/efuse_hck.key bs=1 count=16 2>&1
	./hpack -f ./xml/j6b/j6b_file_info.xml -a 0 -s 1 -p 0 -k 0 -n -g ${TARGET_DEPLOY_DIR}/fpt/fpt_L0.bin
	mv $KEY_PATH/efusekey/efuse_hck.key.old $KEY_PATH/efusekey/efuse_hck.key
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

function mk_acore_cfg
{
	${SRC_HBBIN_DIR}/boot/${HR_TARGET_PROJECT}/bl31-dts/build.sh all

	mkdir -p ${TARGET_DEPLOY_DIR}/acore_cfg/
	cp ${OUTPUT_BUILD_DIR}/${HB_PKG_HBBIN_PATH}/boot/${HR_TARGET_PROJECT}/bl31-dts/hobot-${HR_TARGET_PROJECT}-bl31.dtb ${TARGET_DEPLOY_DIR}/acore_cfg/hobot-j6x-bl31.dtb
}

function mk_hsm
{
	KEY_PATH=${PART_CRYPT_KEY_PATH}/hpack/keys/
	mkdir -p ${TARGET_DEPLOY_DIR}/hsm/
	# zero key
	cd ${SRC_HBBIN_DIR}/hsm/j6b/hsm_j6b_keymgt_v2/
	cp ${KEY_PATH}/efusekey/efuse_hck.key ${KEY_PATH}/efusekey/efuse_hck.key.tmp
	dd if=/dev/zero of=${KEY_PATH}/efusekey/efuse_hck.key bs=1 count=16 2>&1
	cp ./images/in/${HR_TARGET_MODE}/* ./images/in/
	./mk_pkg_input_key.sh
	cp -r ./output/secure/efusekey/fips_lc_less_hip/hsmfw_se.pkg ${TARGET_DEPLOY_DIR}/hsm/hsmfw_se_L0.pkg
	cp -r ./output/secure/efusekey/fips_lc_less_hip/cmd_load_hsmfw ${TARGET_DEPLOY_DIR}/hsm/cmd_load_hsmfw_L0
	cp -r ./output/secure/efusekey/fips_lc_less_hip/cmd_exit_hsmfw ${TARGET_DEPLOY_DIR}/hsm/cmd_exit_hsmfw_L0
	rm -rf ./output
	mv ${KEY_PATH}/efusekey/efuse_hck.key.tmp ${KEY_PATH}/efusekey/efuse_hck.key
	cd -

	# hck or hrk images
	mkdir -p ${TARGET_DEPLOY_DIR}/hsm_ohp/
	mkdir -p ${TARGET_DEPLOY_DIR}/hsm_testkey/
	cd ${SRC_HBBIN_DIR}/hsm/j6b/hsm_j6b_keymgt_v2/
	./mk_pkg_input_key.sh
	cp -r ./output/secure/efusekey/fips_lc_less_hip/* ${TARGET_DEPLOY_DIR}/hsm/
	cp -r ./output/secure/efusekey/fips_lc_more_hip/* ${TARGET_DEPLOY_DIR}/hsm_ohp/
	cp -r ./output/secure/testkey/oscca_lc_less_hip/* ${TARGET_DEPLOY_DIR}/hsm_testkey/
	rm -rf ./output
	rm ./images/in/hsmfw
	cd -
}

function mk_keyimage
{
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
