#!/bin/bash

FLASH_MODEL=$1

function mk_pkg()
{
	if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ] && [ -n "${KMS_HPACK_KEY_PATH}" ]; then
		export HPACK_KEY_PATH="${KMS_HPACK_KEY_PATH}"
		echo "[KMS ON] Using KMS-derived HCK key for fpt/ivf pre-encryption"
	else
        export HPACK_KEY_PATH=${PART_CRYPT_KEY_PATH}/hpack/
	fi
    # make efusekey imgs
    python3 scripts/hb_pack.py pkgs all configs/${PLATFORM}/fpt_${FLASH_MODEL}.json
}

mk_pkg
