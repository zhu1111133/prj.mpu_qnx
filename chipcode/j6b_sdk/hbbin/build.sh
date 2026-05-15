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

# --- KMS ON: pre-encrypt HSM_FW/fpt/IVF with KMS-derived HCK root key ---
# Mirror of KMS OFF flow: instead of reading efuse_hck.key from local project
# folders, the 16-byte AES-128 HCK root key is derived on-the-fly from KMS:
#   HCK (16-byte AES-128): do_key_deriving_kms("hsm_fw_encrypt")
#     -> [hsmfwencrypt_keyinfo] -> slot AES_FVG4_TESTING_1_HCK_V01,
#        context HSM_GEN_ENCRYPTION_KEY
#     -> hb_pack.py CMAC-KDF: HCK root -> hck4 (fpt/ivf MAC L2)
#                              HCK root -> hck6 (HSM_FW NOR header L2/L4)
# NOTE: hb_pack.py also reads efuse_hrk.key and derives hrk1-4 internally,
# but hrk1-4 are NOT referenced in any hsm/fpt/ivf image key config -- they
# are derived but unused for these images. A 32-byte zero dummy satisfies the
# file read without any security impact.
# L0 zero-key variants (hck4_0/hck6_0) always derive from all-zeros root key
# -- unchanged regardless of KMS ON/OFF.
function mk_kms_preencrypt
{
	echo "[KMS ON] Deriving HCK root key from KMS for HSM_FW/fpt/IVF pre-encryption..."
	KMS_SCRIPT_DIR="${SRC_TOP_DIR}/system/security/kms/script"
	KMS_HPACK_TEMP=$(mktemp -d)
	mkdir -p "${KMS_HPACK_TEMP}/keys/efusekey"
	
	# Derive 16-byte AES-128 HCK root key from KMS -> efuse_hck.key replacement
	python3 "${SRC_HBBIN_DIR}/kms_hck_derive.py" \
		"${KMS_SCRIPT_DIR}" \
		"hsm_fw_encrypt" \
		"${KMS_HPACK_TEMP}/keys/efusekey/efuse_hck.key"
	if [ $? -ne 0 ]; then
		rm -rf "${KMS_HPACK_TEMP}"
		echo "[KMS ON][ERROR] Failed to derive HCK key from KMS"
		exit 1
	fi
	# efuse_hrk.key: required by hb_pack.py file read but hrk-derived keys are
	# unused in hsm/fpt/ivf image configs -- write a 32-byte zero dummy.
	python3 -c "open('${KMS_HPACK_TEMP}/keys/efusekey/efuse_hrk.key','wb').write(b'\\x00'*32)"
	export KMS_HPACK_KEY_PATH="${KMS_HPACK_TEMP}"
	echo "[KMS ON] KMS HCK key ready in temp dir (not stored in project): ${KMS_HPACK_KEY_PATH}"
}
function mk_kms_cleanup
{
	if [ -n "${KMS_HPACK_KEY_PATH}" ] && [ -d "${KMS_HPACK_KEY_PATH}" ]; then
		echo "[KMS ON] Cleaning up KMS temp key directory: ${KMS_HPACK_KEY_PATH}"
		rm -rf "${KMS_HPACK_KEY_PATH}"
		unset KMS_HPACK_KEY_PATH
	fi
}
function mk_fpt
{
	mkdir -p ${TARGET_DEPLOY_DIR}/fpt
	mkdir -p ${TARGET_DEPLOY_DIR}/ivf

	# Generate flash_key.pkg with the correct OTA NOR signing public key.
	# flash_key.pkg is a 256-byte binary containing the raw EC public key point.
	# gen_fpt.py embeds it into the FPT binary (fpt.bin / fpt_L0.bin / fpt_nose.bin)
	# at the "ota_key" and "ota_key_bak" slots per fips/fpt*.json.
	# The on-device SPL reads the embedded key from that FPT partition to verify
	# the ECDSA-P256 signatures on OTA NOR image chunks at boot.
	#
	# KMS OFF: embed ota_p256_public.pem  (chipcode test key matching ota_p256_private.pem)
	# KMS ON : embed 6506198_public_key.pem (HSM-backed KMS key, key ID 6506198 / ota_container_sign)
	#
	# flashkeypack.py reads the PEM, strips the 27-byte DER SubjectPublicKeyInfo header,
	# and writes the 65-byte uncompressed EC point (04 || X || Y) zero-padded to 230 bytes.
	# It must run from the flashkey_tools/ directory (outputs flash_key.pkg to CWD).
	FLASHKEY_DIR="${SRC_HBBIN_DIR}/../build_tools/hobot_tools/flashkey_tools"
	FLASHKEY_XML="${FLASHKEY_DIR}/j6_image_layout_flash_key.xml"
	if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ]; then
		export FLASH_KEY_OTA_PUBKEY_PEM="${SRC_TOP_DIR}/system/security/keyimage/platform/keys/ecc/6506198_public_key.pem"
		echo "[KMS ON] Generating flash_key.pkg with KMS OTA public key (ID 6506198): ${FLASH_KEY_OTA_PUBKEY_PEM}"
	else
		export FLASH_KEY_OTA_PUBKEY_PEM="${PART_CRYPT_KEY_PATH}/ota/ota_p256_public.pem"
		echo "[KMS OFF] Generating flash_key.pkg with local OTA public key: ${FLASH_KEY_OTA_PUBKEY_PEM}"
	fi
	# Run flashkeypack.py from its own directory so flash_key.pkg lands there
	(cd "${FLASHKEY_DIR}" && python3 flashkeypack.py "${FLASHKEY_XML}")
	cp "${FLASHKEY_DIR}/flash_key.pkg" ${TARGET_DEPLOY_DIR}/fpt/
	unset FLASH_KEY_OTA_PUBKEY_PEM

	cd fpt/hpack
	./mk_pkg.sh ${FLASH_MODEL}
	cd -

	cd fpt
	./gen_fpt.py -f ./fips/fpt_nose.json
	./gen_fpt.py -f ./fips/fpt.json
	./gen_fpt.py -f ./fips/fpt_L0.json
	cd -

	cd ${SRC_HBBIN_DIR}/fpt/hpack/
	if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ] && [ -n "${KMS_HPACK_KEY_PATH}" ]; then
		export HPACK_KEY_PATH="${KMS_HPACK_KEY_PATH}"
		echo "[KMS ON] Using KMS-derived HCK key for fpt/fpt_L0 add_mac"
	else
	export HPACK_KEY_PATH=${PART_CRYPT_KEY_PATH}/hpack/
	fi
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
	echo "[DEBUG] mk_acore_cfg: OUTPUT_BUILD_DIR=$OUTPUT_BUILD_DIR"
	echo "[DEBUG] mk_acore_cfg: HR_TARGET_PROJECT=$HR_TARGET_PROJECT"
	echo "[DEBUG] mk_acore_cfg: HR_TOP_DIR=$HR_TOP_DIR"
	${SRC_HBBIN_DIR}/boot/${HR_TARGET_PROJECT}/bl31-dts/build.sh all

	mkdir -p ${TARGET_DEPLOY_DIR}/acore_cfg/
	DTB_SRC="${OUTPUT_BUILD_DIR}/${HB_PKG_HBBIN_PATH}/boot/${HR_TARGET_PROJECT}/bl31-dts/hobot-${HR_TARGET_PROJECT}-bl31.dtb"
	DTB_DST="${TARGET_DEPLOY_DIR}/acore_cfg/hobot-j6x-bl31.dtb"
	echo "[DEBUG] mk_acore_cfg: DTB_SRC=$DTB_SRC"
	echo "[DEBUG] mk_acore_cfg: DTB_DST=$DTB_DST"
	if [ ! -f "$DTB_SRC" ]; then
		echo "ERROR: DTB source file not found: $DTB_SRC"
		exit 1
	fi
	cp "$DTB_SRC" "$DTB_DST"
	if [ ! -f "$DTB_DST" ]; then
		echo "ERROR: Failed to copy DTB to $DTB_DST"
		exit 1
	fi
	echo "[INFO] hobot-j6x-bl31.dtb generated at $DTB_DST"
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
	# --- KMS ON: Ensure j6b-gpt.json is present in img_packages before pre_cmd and boot.img/boot_r.img generation ---
	if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ]; then
		PRODUCT_IMAGE_DIR="${TARGET_PRODUCT_DIR:-${SRC_HBBIN_DIR}/../out/${HR_TARGET_MODE:-debug}-qnx-64/target/product}"
		IMG_PACKAGES_DIR="${PRODUCT_IMAGE_DIR}/img_packages"
		PRODUCT_GPT_JSON="${PRODUCT_IMAGE_DIR}/j6b-gpt.json"
		PARTITION_GPT_JSON="${SRC_TOP_DIR}/chipcode/j6b_sdk/device/horizon/j6/partition_config_files/j6b-gpt.json"
		IMG_PACKAGES_GPT_JSON="${IMG_PACKAGES_DIR}/j6b-gpt.json"
		# Ensure img_packages directory exists
		mkdir -p "$IMG_PACKAGES_DIR"
		# If j6b-gpt.json is missing in img_packages, try to copy from product dir, then from partition_config_files
		if [ ! -f "$IMG_PACKAGES_GPT_JSON" ]; then
			if [ -f "$PRODUCT_GPT_JSON" ]; then
				echo "[KMS ON][PATCH] Copying j6b-gpt.json from product to img_packages..."
				cp -f "$PRODUCT_GPT_JSON" "$IMG_PACKAGES_GPT_JSON"
				if [ -f "$IMG_PACKAGES_GPT_JSON" ]; then
					echo "[KMS ON][PATCH] Copied j6b-gpt.json to img_packages."
				else
					echo "[KMS ON][PATCH][ERROR] Failed to copy j6b-gpt.json to img_packages!"
					exit 1
				fi
			elif [ -f "$PARTITION_GPT_JSON" ]; then
				echo "[KMS ON][PATCH] Copying j6b-gpt.json from partition_config_files to img_packages..."
				cp -f "$PARTITION_GPT_JSON" "$IMG_PACKAGES_GPT_JSON"
				if [ -f "$IMG_PACKAGES_GPT_JSON" ]; then
					echo "[KMS ON][PATCH] Copied j6b-gpt.json to img_packages from partition_config_files."
				else
					echo "[KMS ON][PATCH][ERROR] Failed to copy j6b-gpt.json from partition_config_files!"
					exit 1
				fi
			else
				echo "[KMS ON][PATCH][ERROR] j6b-gpt.json missing in product, img_packages, and partition_config_files!"
				exit 1
			fi
		else
			echo "[KMS ON][PATCH] j6b-gpt.json already present in img_packages."
		fi
	fi
	# Ensure libhb_powman.so.1 is available for ifs-hobot-j6b-r.bin build
	mkdir -p ${TARGET_DEPLOY_DIR}/rootfs/lib
	LIBPOWMAN_SRC="${SRC_TOP_DIR}/chipcode/j6b_sdk/install/aarch64le/lib/libhb_powman.so.1"
	echo "[DEBUG] Checking for libhb_powman.so.1 at: $LIBPOWMAN_SRC"
	if [ -f "$LIBPOWMAN_SRC" ]; then
		echo "[DEBUG] libhb_powman.so.1 exists, copying to ${TARGET_DEPLOY_DIR}/rootfs/lib/"
		cp "$LIBPOWMAN_SRC" "${TARGET_DEPLOY_DIR}/rootfs/lib/"
		if [ -f "${TARGET_DEPLOY_DIR}/rootfs/lib/libhb_powman.so.1" ]; then
			echo "[DEBUG] libhb_powman.so.1 successfully copied to ${TARGET_DEPLOY_DIR}/rootfs/lib/"
		else
			echo "[ERROR] Copy failed: libhb_powman.so.1 not found at ${TARGET_DEPLOY_DIR}/rootfs/lib/ after copy!"
		fi
	else
		echo "[WARN] libhb_powman.so.1 not found at $LIBPOWMAN_SRC, skipping copy"
	fi
	mk_mcubin

	# --- KMS ON ONLY: Ensure j6b-gpt.json is in PRODUCT_IMAGE_DIR before mk_fpt ---
	# gen_fpt.py reads j6b-gpt.json from PRODUCT_IMAGE_DIR (env var).
	# In KMS ON builds, the file may not yet exist there at this point.
	# KMS OFF builds already have it present; no change needed for KMS OFF.
	if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ]; then
		_EARLYGPT_PDIR="${TARGET_PRODUCT_DIR:-${SRC_HBBIN_DIR}/../out/${HR_TARGET_MODE:-debug}-qnx-64/target/product}"
		_EARLYGPT_PKGS="${_EARLYGPT_PDIR}/img_packages/j6b-gpt.json"
		_EARLYGPT_SRC="${SRC_TOP_DIR}/chipcode/j6b_sdk/device/horizon/j6/partition_config_files/j6b-gpt.json"
		_EARLYGPT_RSRC="${SRC_TOP_DIR}/chipcode/j6b_sdk/device/horizon/j6/partition_config_files/j6b-gpt-recovery.json"
		mkdir -p "${_EARLYGPT_PDIR}"
		if [ ! -f "${_EARLYGPT_PDIR}/j6b-gpt.json" ]; then
			if [ -f "${_EARLYGPT_PKGS}" ]; then
				cp -f "${_EARLYGPT_PKGS}" "${_EARLYGPT_PDIR}/j6b-gpt.json"
				echo "[KMS ON] Copied j6b-gpt.json from img_packages (pre-mk_fpt)"
			elif [ -f "${_EARLYGPT_SRC}" ]; then
				cp -f "${_EARLYGPT_SRC}" "${_EARLYGPT_PDIR}/j6b-gpt.json"
				echo "[KMS ON] Copied j6b-gpt.json from partition_config_files (pre-mk_fpt)"
			else
				echo "[KMS ON][FATAL] j6b-gpt.json not found before mk_fpt!"
				exit 1
			fi
		fi
		if [ ! -f "${_EARLYGPT_PDIR}/j6b-gpt-recovery.json" ]; then
			_EARLYGPT_RPKGS="${_EARLYGPT_PDIR}/img_packages/j6b-gpt-recovery.json"
			if [ -f "${_EARLYGPT_RPKGS}" ]; then
				cp -f "${_EARLYGPT_RPKGS}" "${_EARLYGPT_PDIR}/j6b-gpt-recovery.json"
				echo "[KMS ON] Copied j6b-gpt-recovery.json from img_packages (pre-mk_fpt)"
			elif [ -f "${_EARLYGPT_RSRC}" ]; then
				cp -f "${_EARLYGPT_RSRC}" "${_EARLYGPT_PDIR}/j6b-gpt-recovery.json"
				echo "[KMS ON] Copied j6b-gpt-recovery.json from partition_config_files (pre-mk_fpt)"
			fi
		fi
		# KMS ON: Pre-derive HCK root key from KMS before hb_pack.py runs
		mk_kms_preencrypt
	fi
	mk_fpt
	mk_bl31
	mk_acore_cfg
	mk_hsm
	if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ]; then
		mk_kms_cleanup
	fi
	mk_keyimage
	mk_ddr
	mk_misc
	mk_static_bin
	mk_scp
	mk_r52stl
	mk_static_indicator_benchmark
	mk_qnxdtb
	# --- Begin: Ensure all required images/dirs exist for signing ---
	# 1. Ensure hobot-j6b-bl31.dtb exists (copy from hobot-j6x-bl31.dtb if needed)
	if [ ! -f "${TARGET_DEPLOY_DIR}/acore_cfg/hobot-j6b-bl31.dtb" ] && [ -f "${TARGET_DEPLOY_DIR}/acore_cfg/hobot-j6x-bl31.dtb" ]; then
		cp "${TARGET_DEPLOY_DIR}/acore_cfg/hobot-j6x-bl31.dtb" "${TARGET_DEPLOY_DIR}/acore_cfg/hobot-j6b-bl31.dtb"
		echo "[INFO] Copied hobot-j6x-bl31.dtb to hobot-j6b-bl31.dtb"
	fi
	# 2. Ensure optee/debug/tee-pager_v2.bin exists (copy from release if needed)
	if [ ! -f "${TARGET_DEPLOY_DIR}/optee/debug/tee-pager_v2.bin" ] && [ -f "${TARGET_DEPLOY_DIR}/optee/release/tee-pager_v2.bin" ]; then
		mkdir -p "${TARGET_DEPLOY_DIR}/optee/debug"
		cp "${TARGET_DEPLOY_DIR}/optee/release/tee-pager_v2.bin" "${TARGET_DEPLOY_DIR}/optee/debug/tee-pager_v2.bin"
		echo "[INFO] Copied optee/release/tee-pager_v2.bin to optee/debug/tee-pager_v2.bin"
	fi
	# 3. Ensure j6b-gpt.json and j6b-gpt-recovery.json are present in product dir AND in the exact path expected by pack_avb_img.sh
	AVB_PACK_SCRIPT="${SRC_HBBIN_DIR}/../build_tools/hobot_tools/core/pack_avb_img.sh"
	PRODUCT_IMAGE_DIR="${TARGET_PRODUCT_DIR:-${SRC_HBBIN_DIR}/../out/${HR_TARGET_MODE:-debug}-qnx-64/target/product}"
	IMG_PACKAGES_DIR="${PRODUCT_IMAGE_DIR}/img_packages"
	PRODUCT_GPT_JSON="${PRODUCT_IMAGE_DIR}/j6b-gpt.json"
	PRODUCT_GPT_RECOVERY_JSON="${PRODUCT_IMAGE_DIR}/j6b-gpt-recovery.json"
	IMG_PACKAGES_GPT_JSON="${IMG_PACKAGES_DIR}/j6b-gpt.json"
	IMG_PACKAGES_GPT_RECOVERY_JSON="${IMG_PACKAGES_DIR}/j6b-gpt-recovery.json"
	PARTITION_GPT_JSON="${SRC_TOP_DIR}/chipcode/j6b_sdk/device/horizon/j6/partition_config_files/j6b-gpt.json"
	PARTITION_GPT_RECOVERY_JSON="${SRC_TOP_DIR}/chipcode/j6b_sdk/device/horizon/j6/partition_config_files/j6b-gpt-recovery.json"
	# Path expected by pack_avb_img.sh
	AVB_EXPECTED_GPT_JSON="${OUTPUT_BUILD_DIR}/../../target/product/j6b-gpt.json"
	AVB_EXPECTED_GPT_RECOVERY_JSON="${OUTPUT_BUILD_DIR}/../../target/product/j6b-gpt-recovery.json"
	mkdir -p "$(dirname "$PRODUCT_GPT_JSON")"
	mkdir -p "$(dirname "$PRODUCT_GPT_RECOVERY_JSON")"
	mkdir -p "$(dirname "$AVB_EXPECTED_GPT_JSON")"
	mkdir -p "$(dirname "$AVB_EXPECTED_GPT_RECOVERY_JSON")"
	# Source selection logic for j6b-gpt.json
	if [ -f "$IMG_PACKAGES_GPT_JSON" ]; then
		echo "[PATCH] Copying $IMG_PACKAGES_GPT_JSON to $PRODUCT_GPT_JSON and $AVB_EXPECTED_GPT_JSON (for AVB pack)"
		cp -f "$IMG_PACKAGES_GPT_JSON" "$PRODUCT_GPT_JSON"
		cp -f "$IMG_PACKAGES_GPT_JSON" "$AVB_EXPECTED_GPT_JSON"
	elif [ -f "$PARTITION_GPT_JSON" ]; then
		echo "[PATCH] Copying $PARTITION_GPT_JSON to $PRODUCT_GPT_JSON and $AVB_EXPECTED_GPT_JSON (for AVB pack)"
		cp -f "$PARTITION_GPT_JSON" "$PRODUCT_GPT_JSON"
		cp -f "$PARTITION_GPT_JSON" "$AVB_EXPECTED_GPT_JSON"
	else
		echo "[FATAL] j6b-gpt.json not found in img_packages or partition_config_files!"
		exit 1
	fi
	# Source selection logic for j6b-gpt-recovery.json
	if [ -f "$IMG_PACKAGES_GPT_RECOVERY_JSON" ]; then
		echo "[PATCH] Copying $IMG_PACKAGES_GPT_RECOVERY_JSON to $PRODUCT_GPT_RECOVERY_JSON and $AVB_EXPECTED_GPT_RECOVERY_JSON (for AVB pack)"
		cp -f "$IMG_PACKAGES_GPT_RECOVERY_JSON" "$PRODUCT_GPT_RECOVERY_JSON"
		cp -f "$IMG_PACKAGES_GPT_RECOVERY_JSON" "$AVB_EXPECTED_GPT_RECOVERY_JSON"
	elif [ -f "$PARTITION_GPT_RECOVERY_JSON" ]; then
		echo "[PATCH] Copying $PARTITION_GPT_RECOVERY_JSON to $PRODUCT_GPT_RECOVERY_JSON and $AVB_EXPECTED_GPT_RECOVERY_JSON (for AVB pack)"
		cp -f "$PARTITION_GPT_RECOVERY_JSON" "$PRODUCT_GPT_RECOVERY_JSON"
		cp -f "$PARTITION_GPT_RECOVERY_JSON" "$AVB_EXPECTED_GPT_RECOVERY_JSON"
	else
		echo "[FATAL] j6b-gpt-recovery.json not found in img_packages or partition_config_files!"
		exit 1
	fi
	# 4. Ensure boot_r.img is copied to deploy/boot_r if it exists (do not generate here; let partition config post_cmd handle it)
	if [ -f "${PRODUCT_IMAGE_DIR}/boot_r.img" ]; then
		# If deploy/boot_r exists as a file, remove it
		if [ -f "${TARGET_DEPLOY_DIR}/boot_r" ]; then
			rm -f "${TARGET_DEPLOY_DIR}/boot_r"
		fi
		mkdir -p "${TARGET_DEPLOY_DIR}/boot_r"
		cp -f "${PRODUCT_IMAGE_DIR}/boot_r.img" "${TARGET_DEPLOY_DIR}/boot_r/boot_r.img"
		echo "[KMS ON] Copied boot_r.img to deploy/boot_r/boot_r.img"
	else
		echo "[KMS ON][INFO] boot_r.img not present yet; will be generated by partition config post_cmd."
	fi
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
function sign_secure_boot_images
{
	# Sign secure boot images (BL31, OP-TEE, U-Boot, ACFG, vbmeta)
	# using KMS smartcard signing when PART_BUILD_WITH_KMS_KEYS=y
	# Skip signing entirely if KMS mode is not enabled
	if [ "${PART_BUILD_WITH_KMS_KEYS}" != "y" ]; then
		echo "=== Secure Boot Signing: DISABLED (KMS mode not enabled) ==="
		echo "Images will NOT be signed"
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
	# if [ ! -f "${SIGNING_SCRIPT}" ]; then
	# 	echo "WARNING: Signing script not found: ${SIGNING_SCRIPT}"
	# 	echo "Skipping secure boot signing. Images will NOT be signed."
	# 	return 0
	# fi
	# Set RB_CUSTOMER_NAME from CUSTOMER environment variable or use default
	RB_CUSTOMER_NAME="${CUSTOMER:-${RB_CUSTOMER_NAME:-ppj_fvg4}}"
	# Export environment variables needed by signing script
	export HR_TARGET_MODE
	export TARGET_DEPLOY_DIR
	export TARGET_PRODUCT_DIR
	export RB_CUSTOMER_NAME
	# Pre-signing checks for all required images are now handled in pack_avb_img.sh for both KMS ON and OFF for consistency.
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
# Auto-detect SRC_TOP_DIR if not set
# hbbin/build.sh is at: <ws>/chipcode/j6b_sdk/hbbin/build.sh
# SRC_TOP_DIR = workspace root = 3 levels up from hbbin/
if [ -z "${SRC_TOP_DIR}" ]; then
    # First try: derive from HR_TOP_DIR if set (HR_TOP_DIR = <ws>/chipcode/j6b_sdk)
    if [ -n "${HR_TOP_DIR}" ]; then
        export SRC_TOP_DIR="$(cd "${HR_TOP_DIR}/../.." && pwd)"
        echo "[INFO] Auto-detected SRC_TOP_DIR from HR_TOP_DIR: $SRC_TOP_DIR"
    else
        # Fallback: 3 levels up from hbbin/ dir (hbbin -> j6b_sdk -> chipcode -> ws)
        export SRC_TOP_DIR="$(cd "$(dirname "${BASH_SOURCE[0]:-$0}")/../../.." && pwd)"
        echo "[INFO] Auto-detected SRC_TOP_DIR (relative fallback): $SRC_TOP_DIR"
    fi
fi
# Validate: system/security/kms must exist under SRC_TOP_DIR
if [ ! -d "${SRC_TOP_DIR}/system/security/kms" ]; then
    echo "[WARN] SRC_TOP_DIR=${SRC_TOP_DIR} does not contain system/security/kms. KMS scripts may not be found."
fi
echo "[INFO] SRC_TOP_DIR resolved to: ${SRC_TOP_DIR}"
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
	# Sign secure boot images after build completes
	sign_secure_boot_images
fi
