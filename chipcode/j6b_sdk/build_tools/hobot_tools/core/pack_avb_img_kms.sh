#!/bin/bash
# KMS initialization for pack_avb_img.sh
# Sourced by pack_avb_img.sh to set AVBTOOL_CMD and KMS_SIGNING_PARAMS.
# Keeping all KMS-specific code here minimises the SDK patch surface in pack_avb_img.sh.

# Default PART_CRYPT_KEY_PATH if not set by parent environment
if [ -z "${PART_CRYPT_KEY_PATH}" ]; then
    if [ -n "${HR_TOP_DIR}" ]; then
        export PART_CRYPT_KEY_PATH="${HR_TOP_DIR}/device/common/secure_keys_files"
    else
        echo "[ERROR] pack_avb_img_kms.sh: HR_TOP_DIR is not set, cannot default PART_CRYPT_KEY_PATH!"
        exit 2
    fi
fi

if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
    # ---------------------------------------------------------------------------
    # Locate SRC_TOP_DIR (workspace root that contains system/security/kms)
    # ---------------------------------------------------------------------------
    _kms_has_kms_dir() { [ -n "$1" ] && [ -d "${1}/system/security/kms" ]; }

    if ! _kms_has_kms_dir "${SRC_TOP_DIR}"; then
        # Strategy 1: derive from HR_TOP_DIR  (<ws>/chipcode/j6b_sdk -> 2 up = ws)
        if [ -n "${HR_TOP_DIR}" ] && _kms_has_kms_dir "$(cd "${HR_TOP_DIR}/../.." 2>/dev/null && pwd)"; then
            export SRC_TOP_DIR="$(cd "${HR_TOP_DIR}/../.." && pwd)"
        # Strategy 2: derive from script location (search upward)
        else
            _kms_sd="$(cd "$(dirname "${BASH_SOURCE[0]:-$0}")" && pwd)"
            for _kms_i in 1 2 3 4 5 6 7 8 9 10; do
                if _kms_has_kms_dir "$_kms_sd"; then
                    export SRC_TOP_DIR="$_kms_sd"
                    break
                fi
                _kms_sd="$(dirname "$_kms_sd")"
            done
        fi
        if ! _kms_has_kms_dir "${SRC_TOP_DIR}"; then
            echo "[ERROR] pack_avb_img_kms.sh: Cannot determine SRC_TOP_DIR (no system/security/kms found). Set SRC_TOP_DIR manually."
            exit 2
        fi
    fi

    KMS_SCRIPT_DIR="${SRC_TOP_DIR}/system/security/kms/script"
    AVBTOOL_CMD="python3 ${KMS_SCRIPT_DIR}/avbtool.py"

    # ---------------------------------------------------------------------------
    # Resolve KMS_KEY_CFG_PATH via env_bootstrap.py
    # ---------------------------------------------------------------------------
    if [ -z "${KMS_KEY_CFG_PATH}" ]; then
        # Priority: OEM (explicit override) > RB_CUSTOMER_NAME (set by platform_build.sh
        # from the -P <customer> flag) > P (legacy) > ppj_fvg4 (default).
        # RB_CUSTOMER_NAME is exported as e.g. "cpj_byd" by platform_build.sh and
        # written to out/tmp_environment_variables.sh so it is available here.
        OEM_NAME="${OEM:-${RB_CUSTOMER_NAME:-${P:-ppj_fvg4}}}"

        _kms_bootstrap="${KMS_SCRIPT_DIR}/env_bootstrap.py"
        if [ ! -f "${_kms_bootstrap}" ]; then
            echo "[ERROR] pack_avb_img_kms.sh: env_bootstrap.py not found at ${_kms_bootstrap}"
            exit 1
        fi
        KMS_KEY_CFG_PATH=$(python3 "${_kms_bootstrap}" --auto-select "${OEM_NAME}" 2>&1 \
            | grep -v '^\[TRACE\]' | grep -v '^$' | grep '\.cfg$' | tail -n 1)
        if [ -z "${KMS_KEY_CFG_PATH}" ] || [ ! -f "${KMS_KEY_CFG_PATH}" ]; then
            echo "[ERROR] pack_avb_img_kms.sh: KMS_KEY_CFG_PATH auto-selection failed (OEM=${OEM_NAME})"
            exit 1
        fi
        export KMS_KEY_CFG_PATH
    fi

    # ---------------------------------------------------------------------------
    # Read SMARTCARD_PINCODE from config
    # ---------------------------------------------------------------------------
    if [ -z "${SMARTCARD_PINCODE}" ]; then
        SMARTCARD_PINCODE=$(grep -A 1 "\[smartcard_info\]" "${KMS_KEY_CFG_PATH}" \
            | grep "smartcard_pw" | cut -d'=' -f2 | tr -d ' ')
        export SMARTCARD_PINCODE
    fi

    # ---------------------------------------------------------------------------
    # Read AVB key ID
    # ---------------------------------------------------------------------------
    KMS_KEY_ID=$(grep -A 5 "\[boot_sign_keyinfo\]" "${KMS_KEY_CFG_PATH}" \
        | grep "sec_boot_sign" | cut -d'=' -f2 | tr -d ' ')
    if [ -z "${KMS_KEY_ID}" ]; then
        echo "[ERROR] pack_avb_img_kms.sh: Failed to read KMS key ID from ${KMS_KEY_CFG_PATH}"
        exit 1
    fi

    KMS_SIGNING_PARAMS="--pincode ${SMARTCARD_PINCODE} --key_id ${KMS_KEY_ID}"
    echo "[INFO] KMS signing enabled (key_id=${KMS_KEY_ID}, cfg=${KMS_KEY_CFG_PATH})"

    # ---------------------------------------------------------------------------
    # AVB_KEY_FOR_VBMETA: RSA public key embedded in every vbmeta auth block.
    #
    # This MUST match avb_root_pub defined in the per-project header:
    #   uboot/include/avb_keys/<OEM_NAME>/avb_root_pub_kms.h
    # (e.g. avb_keys/ppj_fvg4/avb_root_pub_kms.h for ppj_fvg4)
    #
    # Lookup order (first match wins):
    #   1. system/security/keyimage/customer/<OEM_NAME>/keys/rsa/RSA_4096_pub_for_kms.pem
    #   2. system/security/keyimage/<OEM_NAME>/keys/rsa/RSA_4096_pub_for_kms.pem
    #   3. system/security/keyimage/platform/keys/rsa/RSA_4096_pub_for_kms.pem  (fallback)
    #
    # To add a new customer key: place the PEM at path #1 or #2 above and
    # update uboot/include/avb_keys/avb_root_pub_kms.h with the matching bytes.
    # ---------------------------------------------------------------------------
    _avb_pem="RSA_4096_pub_for_kms.pem"
    _cust_key="${SRC_TOP_DIR}/system/security/keyimage/customer/${OEM_NAME}/keys/rsa/${_avb_pem}"
    _oem_key="${SRC_TOP_DIR}/system/security/keyimage/${OEM_NAME}/keys/rsa/${_avb_pem}"
    _platform_key="${SRC_TOP_DIR}/system/security/keyimage/platform/keys/rsa/${_avb_pem}"

    if [ -f "${_cust_key}" ]; then
        AVB_KEY_FOR_VBMETA="${_cust_key}"
        echo "[INFO] AVB_KEY_FOR_VBMETA (customer/${OEM_NAME}): ${AVB_KEY_FOR_VBMETA}"
    elif [ -f "${_oem_key}" ]; then
        AVB_KEY_FOR_VBMETA="${_oem_key}"
        echo "[INFO] AVB_KEY_FOR_VBMETA (${OEM_NAME}): ${AVB_KEY_FOR_VBMETA}"
    elif [ -f "${_platform_key}" ]; then
        AVB_KEY_FOR_VBMETA="${_platform_key}"
        echo "[WARN] AVB_KEY_FOR_VBMETA: no OEM-specific key for '${OEM_NAME}', using platform fallback"
    else
        echo "[ERROR] pack_avb_img_kms.sh: RSA_4096_pub_for_kms.pem not found for OEM=${OEM_NAME}"
        echo "  Searched:"
        echo "    ${_cust_key}"
        echo "    ${_oem_key}"
        echo "    ${_platform_key}"
        echo "  Create the PEM and update uboot/include/avb_keys/${OEM_NAME}/avb_root_pub_kms.h to match."
        exit 1
    fi

else
    # KMS OFF: use standard avbtool with local key files
    AVBTOOL_CMD="python3 avbtool"
    KMS_SIGNING_PARAMS="--signing_helper_with_files ${SRC_SECURE_TOOLS_DIR}/avb_pack.sh"
    AVB_KEY_FOR_VBMETA="${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem"
fi
