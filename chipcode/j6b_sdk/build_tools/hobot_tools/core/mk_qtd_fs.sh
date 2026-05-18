#!/bin/bash
set -e

# Named parameters for clarity
readonly DEVICE="$1"
readonly PARTITION="$2"
readonly SIZE_MB="$3"

readonly PRIKEY_QTD="${QTD_KEY_PATH}/ec_private_key.pem"
readonly SCRIPT_PATH="${ROOT_PROJECT_PATH}/system/security/kms/script/kms_sign_qtd.sh"
readonly MKQFS="${QNX_HOST}/usr/bin/mkqfs"
readonly MKXFS="${QNX_HOST}/usr/bin/mkxfs"
readonly MKQNX6FSIMG="${QNX_HOST}/usr/bin/mkqnx6fsimg"
readonly TMP_IMG="${PRODUCT_IMAGE_DIR}/${PARTITION}_tmp.img"
readonly OUT_IMG="${PRODUCT_IMAGE_DIR}/${PARTITION}.img"
readonly BUILD_FILE="${SRC_BLD_DIR}/${PARTITION}.build"

echo "QTD build: partition=${PARTITION}, size=${SIZE_MB}M"

# Resolve QTD_ENABLE from build type
case "${RB_BUILD_TYPE}" in
	release)
		echo "Build type is release: forcing QTD enabled"
		QTD_ENABLE="yes"
		;;
	debug)
		echo "Build type is debug: forcing QTD disabled"
		QTD_ENABLE="no"
		;;
	*)
		echo "Warning: BUILD_TYPE='${RB_BUILD_TYPE}' is unrecognised, falling back to QTD_ENABLE='${QTD_ENABLE}'"
		;;
esac

# Helper: patch num_sectors in the .build file
patch_num_sectors() {
	local overhead="$1"
	local sectors=$(( (SIZE_MB / 4) - overhead ))
	sed -i "s/\[num_sectors=[0-9]\+k\]/[num_sectors=${sectors}k]/" "${BUILD_FILE}"
}

# Helper: apply QTD signing to an existing tmp image, producing the final image
run_mkqfs_qtd() {
	if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
		fakeroot -- "${MKQFS}" qtd -s -vv -B 16384 -H sha256 -S ecdsa-sha256 \
			-Z "${SCRIPT_PATH} --in <hashfile> --out <sigfile>" \
			-P "${SIZE_MB}M" -o "${OUT_IMG}" "${TMP_IMG}"
	else
		fakeroot -- "${MKQFS}" qtd -s -vv -B 16384 -H sha256 -S ecdsa-sha256 \
			-K "${PRIKEY_QTD}" \
			-P "${SIZE_MB}M" -o "${OUT_IMG}" "${TMP_IMG}"
	fi
}

if [ "${QTD_ENABLE}" == "yes" ]; then
	echo "****** QTD enabled *******"

	case "${PARTITION}" in
		system)
			patch_num_sectors 10
			fakeroot -- "${MKXFS}" -t qnx6fsimg "${BUILD_FILE}" "${TMP_IMG}"
			;;
		basesystem)
			patch_num_sectors 2
			fakeroot -- "${MKQNX6FSIMG}" "${BUILD_FILE}" "${DEVICE}" "${TMP_IMG}"
			;;
		bsw)
			patch_num_sectors 10
			# bsw.build has all entries with =${DEPLOY_BSW_DIR}/... absolute paths;
			# omit source_dir to avoid auto-discovery 'Entry redefined' conflicts.
			fakeroot --  "${MKQNX6FSIMG}" "${BUILD_FILE}" "${TMP_IMG}"
			;;
		*)
			patch_num_sectors 10
			fakeroot -- "${MKQNX6FSIMG}" "${BUILD_FILE}" "${DEVICE}" "${TMP_IMG}"
			;;
	esac

	run_mkqfs_qtd
	rm -rf "${TMP_IMG}"
else
	echo "****** QTD disabled *******"

	case "${PARTITION}" in
		system)
			patch_num_sectors 0
			fakeroot -- "${MKXFS}" -t qnx6fsimg "${BUILD_FILE}" "${OUT_IMG}"
			;;
		bsw)
			# bsw.build has all entries with =${DEPLOY_BSW_DIR}/... absolute paths;
			# omit source_dir to avoid auto-discovery 'Entry redefined' conflicts.
			fakeroot -- "${MKQNX6FSIMG}" "${BUILD_FILE}" "${OUT_IMG}"
			;;
		*)
			fakeroot -- "${MKQNX6FSIMG}" "${BUILD_FILE}" "${DEVICE}" "${OUT_IMG}"
			;;
	esac
fi
echo "QTD build End"