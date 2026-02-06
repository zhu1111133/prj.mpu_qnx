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

function sign_secure_boot_images
{
	# Sign secure boot images (BL31, OP-TEE, U-Boot, ACFG, vbmeta)
	# using KMS smartcard signing when PART_BUILD_WITH_KMS_KEYS=y
	
	# Skip signing entirely if KMS mode is not enabled
	# This maintains backward compatibility with develop branch behavior
	if [ "${PART_BUILD_WITH_KMS_KEYS}" != "y" ]; then
		echo "=== Secure Boot Signing: DISABLED (KMS mode not enabled) ==="
		echo "Images will NOT be signed (same as develop branch behavior)"
		return 0
	fi
	
	echo "=== Starting Secure Boot Image Signing (KMS Mode) ==="
	
	# Check if SRC_HBBIN_DIR is set
	if [ -z "${SRC_HBBIN_DIR}" ]; then
		echo "WARNING: SRC_HBBIN_DIR not set, cannot locate signing script"
		echo "Skipping secure boot signing"
		return 0
	fi

	PARTITION_TOOLS_DIR="${SRC_HBBIN_DIR}/../build_tools/hobot_tools/partition_tools"
	SIGNING_SCRIPT="${PARTITION_TOOLS_DIR}/sign_secure_boot_images.sh"
	
	if [ ! -f "${SIGNING_SCRIPT}" ]; then
		echo "WARNING: Signing script not found: ${SIGNING_SCRIPT}"
		echo "Skipping secure boot signing. Images will NOT be signed."
		return 0
	fi
	
	# Set RB_CUSTOMER_NAME from CUSTOMER environment variable or use default
	RB_CUSTOMER_NAME="${CUSTOMER:-${RB_CUSTOMER_NAME:-ppj_fvg4}}"
	
	# Export environment variables needed by signing script
	export HR_TARGET_MODE
	export TARGET_DEPLOY_DIR
	export TARGET_PRODUCT_DIR
	export RB_CUSTOMER_NAME

	echo "Executing signing script: ${SIGNING_SCRIPT}"
	
	if bash "${SIGNING_SCRIPT}"; then
		echo "=== Secure Boot Image Signing Completed Successfully ==="
		return 0
	else
		SIGNING_EXIT_CODE=$?
		
		# Check if KMS mode is enabled
		if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ]; then
			echo ""
			echo "╔════════════════════════════════════════════════════════════════════════╗"
			echo "║                                                                        ║"
			echo "║                     ❌  BUILD FAILED  ❌                               ║"
			echo "║                                                                        ║"
			echo "║  Reason: KMS Secure Boot Signing Failed                               ║"
			echo "║  Exit Code: ${SIGNING_EXIT_CODE}                                                          ║"
			echo "║                                                                        ║"
			echo "╠════════════════════════════════════════════════════════════════════════╣"
			echo "║                                                                        ║"
			echo "║  ⚠️  CHECK THE ERROR OUTPUT ABOVE FOR SPECIFIC DETAILS  ⚠️            ║"
			echo "║                                                                        ║"
			echo "║  Most Common Causes:                                                   ║"
			echo "║                                                                        ║"
			echo "║  1. 🔴 kms_lib NOT AVAILABLE (not in Docker container)                ║"
			echo "║     → Use: ./build_docker.sh ./build.sh -P ppj_fvg4                   ║"
			echo "║     → Or install kms_lib in WSL environment                            ║"
			echo "║                                                                        ║"
			echo "║  2. 🔴 SMARTCARD NOT INSERTED                                          ║"
			echo "║     → Insert smartcard into reader and try again                      ║"
			echo "║                                                                        ║"
			echo "║  3. 🔴 WRONG PIN CODE                                                  ║"
			echo "║     → PIN is read from KMS config file                                ║"
			echo "║     → Check: system/security/kms/keys/platform/kms_key.cfg            ║"
			echo "║                                                                        ║"
			echo "║  4. 🔴 TIMEOUT (Process hung for 60+ seconds)                          ║"
			echo "║     → Check smartcard reader connection                               ║"
			echo "║     → Verify KMS/HSM service is running                               ║"
			echo "║                                                                        ║"
			echo "║  5. 🔴 KMS SERVICE UNAVAILABLE                                         ║"
			echo "║     → Check network connection to HSM                                 ║"
			echo "║     → Verify KMS client library is installed                          ║"
			echo "║                                                                        ║"
			echo "╠════════════════════════════════════════════════════════════════════════╣"
			echo "║                                                                        ║"
			echo "║  Solutions:                                                            ║"
			echo "║                                                                        ║"
			echo "║  Option A: Use Docker build (RECOMMENDED)                             ║"
			echo "║    → ./build_docker.sh ./build.sh -P ppj_fvg4                         ║"
			echo "║                                                                        ║"
			echo "║  Option B: Fix the specific issue and rebuild                         ║"
			echo "║    → Address the error shown above                                     ║"
			echo "║    → Re-run: ./build.sh -P ppj_fvg4                                    ║"
			echo "║                                                                        ║"
			echo "║  Option C: Build without KMS (local keys)                             ║"
			echo "║    → unset PART_BUILD_WITH_KMS_KEYS                                    ║"
			echo "║    → ./build.sh -P ppj_fvg4                                            ║"
			echo "║                                                                        ║"
			echo "║  Debug logs: See output above and in out/debug-qnx-64/log/            ║"
			echo "║                                                                        ║"
			echo "╚════════════════════════════════════════════════════════════════════════╝"
			echo ""
			return ${SIGNING_EXIT_CODE}  # FAIL the build in KMS mode
		else
			echo ""
			echo "┌────────────────────────────────────────────────────────────────────────┐"
			echo "│ WARNING: Secure Boot Signing Failed (exit code ${SIGNING_EXIT_CODE})                   │"
			echo "│ Continuing build without signed images (local mode)                   │"
			echo "└────────────────────────────────────────────────────────────────────────┘"
			echo ""
			return 0  # Only continue in local mode
		fi
	fi
}

# Initialize SRC_HBBIN_DIR if not set by parent script
if [ -z "${SRC_HBBIN_DIR}" ]; then
	SCRIPT_SOURCE="${BASH_SOURCE[0]:-$0}"
	SRC_HBBIN_DIR="$(cd "$(dirname "${SCRIPT_SOURCE}")" && pwd)"
fi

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
    
    # Sign secure boot images after build completes (non-fatal)
    sign_secure_boot_images
fi
