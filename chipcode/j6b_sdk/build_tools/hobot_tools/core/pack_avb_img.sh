#!/bin/bash
# This file is to pack boot.img recovery.img
# Unique debug marker to confirm script execution
echo "=== PACK_AVB_IMG_SH STARTED: $(date) ==="
set -x

# Print all received arguments for debug
echo "[DEBUG] pack_avb_img.sh: Received arguments: $@"

# --- DEBUG: Print all critical environment variables and fail early if missing ---
echo "[DEBUG] pack_avb_img.sh: Starting script"
echo "[DEBUG] PWD: $(pwd)"
echo "[DEBUG] Listing current directory:"
ls -l
echo "[DEBUG] OUTPUT_BUILD_DIR: ${OUTPUT_BUILD_DIR}"
echo "[DEBUG] SRC_AVBTOOLS_DIR: ${SRC_AVBTOOLS_DIR}"
echo "[DEBUG] SRC_SECURE_TOOLS_DIR: ${SRC_SECURE_TOOLS_DIR}"
echo "[DEBUG] PART_CRYPT_KEY_PATH: ${PART_CRYPT_KEY_PATH}"
echo "[DEBUG] PART_BUILD_WITH_KMS_KEYS: ${PART_BUILD_WITH_KMS_KEYS}"
echo "[DEBUG] PART_CRYPT_KEY_PATH: ${PART_CRYPT_KEY_PATH}"


# If PART_CRYPT_KEY_PATH is not set, set it to default
if [ -z "${PART_CRYPT_KEY_PATH}" ]; then
    if [ -n "${HR_TOP_DIR}" ]; then
        export PART_CRYPT_KEY_PATH="${HR_TOP_DIR}/device/common/secure_keys_files"
        echo "[INFO] PART_CRYPT_KEY_PATH not set, defaulting to: ${PART_CRYPT_KEY_PATH}"
    else
        echo "[ERROR] HR_TOP_DIR is not set, cannot set PART_CRYPT_KEY_PATH!"
        exit 2
    fi
fi
echo "[DEBUG] OEM: ${OEM}"

# Always check for AVBTOOLS and SECURE_TOOLS
if [ -z "${SRC_AVBTOOLS_DIR}" ]; then
    echo "[ERROR] SRC_AVBTOOLS_DIR is not set!"
    exit 2
fi
if [ ! -d "${SRC_AVBTOOLS_DIR}" ]; then
    echo "[ERROR] SRC_AVBTOOLS_DIR does not exist: ${SRC_AVBTOOLS_DIR}"
    exit 2
fi
if [ -z "${SRC_SECURE_TOOLS_DIR}" ]; then
    echo "[ERROR] SRC_SECURE_TOOLS_DIR is not set!"
    exit 2
fi
if [ ! -d "${SRC_SECURE_TOOLS_DIR}" ]; then
    echo "[ERROR] SRC_SECURE_TOOLS_DIR does not exist: ${SRC_SECURE_TOOLS_DIR}"
    exit 2
fi

if [ -z "${PART_CRYPT_KEY_PATH}" ]; then
    echo "[ERROR] PART_CRYPT_KEY_PATH is not set!"
    exit 2
fi
if [ ! -d "${PART_CRYPT_KEY_PATH}/avb" ]; then
    echo "[ERROR] PART_CRYPT_KEY_PATH/avb does not exist: ${PART_CRYPT_KEY_PATH}/avb"
    exit 2
fi
echo "[DEBUG] pack_avb_img.sh: Environment check passed."
echo "[DEBUG] pack_avb_img.sh: Environment check passed."

# --- DEBUG: Ensure j6b-gpt.json exists before any signing logic ---
PRODUCT_IMAGE_DIR_ABS="${OUTPUT_BUILD_DIR}/../../target/product"
GPT_JSON_PATH="${PRODUCT_IMAGE_DIR_ABS}/j6b-gpt.json"
echo "[DEBUG] pack_avb_img.sh: PWD is $(pwd)"
echo "[DEBUG] pack_avb_img.sh: OUTPUT_BUILD_DIR is ${OUTPUT_BUILD_DIR}"
echo "[DEBUG] pack_avb_img.sh: Checking for directory: $(dirname "$GPT_JSON_PATH")"
if [ ! -d "$(dirname "$GPT_JSON_PATH")" ]; then
    echo "[WARN] pack_avb_img.sh: Directory $(dirname "$GPT_JSON_PATH") does not exist. Creating it."
    mkdir -p "$(dirname "$GPT_JSON_PATH")"
fi
if [ ! -f "$GPT_JSON_PATH" ]; then
    echo "[ERROR] pack_avb_img.sh: j6b-gpt.json NOT FOUND at $GPT_JSON_PATH. Aborting."
    ls -l "$(dirname "$GPT_JSON_PATH")"
    exit 1
else
    echo "[DEBUG] pack_avb_img.sh: j6b-gpt.json found at $GPT_JSON_PATH"
fi

# --- DEBUG: Ensure j6b-gpt-recovery.json exists before any signing logic ---
GPT_RECOVERY_JSON_PATH="${PRODUCT_IMAGE_DIR_ABS}/j6b-gpt-recovery.json"
echo "[DEBUG] pack_avb_img.sh: Checking for directory: $(dirname \"$GPT_RECOVERY_JSON_PATH\")"
if [ ! -d "$(dirname "$GPT_RECOVERY_JSON_PATH")" ]; then
    echo "[WARN] pack_avb_img.sh: Directory $(dirname "$GPT_RECOVERY_JSON_PATH") does not exist. Creating it."
    mkdir -p "$(dirname "$GPT_RECOVERY_JSON_PATH")"
fi
if [ ! -f "$GPT_RECOVERY_JSON_PATH" ]; then
    echo "[ERROR] pack_avb_img.sh: j6b-gpt-recovery.json NOT FOUND at $GPT_RECOVERY_JSON_PATH. Aborting."
    ls -l "$(dirname "$GPT_RECOVERY_JSON_PATH")"
    exit 1
else
    echo "[DEBUG] pack_avb_img.sh: j6b-gpt-recovery.json found at $GPT_RECOVERY_JSON_PATH"
fi

# Validate SRC_TOP_DIR: ensure it actually contains system/security/kms (workspace root check)
_validate_src_top_dir() {
    local candidate="$1"
    [ -n "$candidate" ] && [ -d "${candidate}/system/security/kms" ]
}

if ! _validate_src_top_dir "${SRC_TOP_DIR}"; then
    echo "[WARN] pack_avb_img.sh: SRC_TOP_DIR='${SRC_TOP_DIR}' is missing system/security/kms. Re-detecting..."
    # Strategy 1: Derive from HR_TOP_DIR (HR_TOP_DIR = <ws>/chipcode/j6b_sdk)
    if [ -n "${HR_TOP_DIR}" ] && _validate_src_top_dir "$(cd "${HR_TOP_DIR}/../.." 2>/dev/null && pwd)"; then
        export SRC_TOP_DIR="$(cd "${HR_TOP_DIR}/../.." && pwd)"
        echo "[INFO] pack_avb_img.sh: SRC_TOP_DIR derived from HR_TOP_DIR: $SRC_TOP_DIR"
    # Strategy 2: Derive from SRC_BUILD_TOOLS_DIR (<ws>/chipcode/j6b_sdk/build_tools → 3 up = ws)
    elif [ -n "${SRC_BUILD_TOOLS_DIR}" ] && _validate_src_top_dir "$(cd "${SRC_BUILD_TOOLS_DIR}/../../.." 2>/dev/null && pwd)"; then
        export SRC_TOP_DIR="$(cd "${SRC_BUILD_TOOLS_DIR}/../../.." && pwd)"
        echo "[INFO] pack_avb_img.sh: SRC_TOP_DIR derived from SRC_BUILD_TOOLS_DIR: $SRC_TOP_DIR"
    # Strategy 3: Search upward from this script's location
    else
        SEARCH_DIR="$(cd "$(dirname "${BASH_SOURCE[0]:-$0}")" && pwd)"
        for i in {1..10}; do
            if _validate_src_top_dir "$SEARCH_DIR"; then
                export SRC_TOP_DIR="$SEARCH_DIR"
                echo "[INFO] pack_avb_img.sh: SRC_TOP_DIR found by upward search: $SRC_TOP_DIR"
                break
            fi
            SEARCH_DIR="$(dirname "$SEARCH_DIR")"
        done
        if ! _validate_src_top_dir "${SRC_TOP_DIR}"; then
            echo "[ERROR] pack_avb_img.sh: Cannot determine valid SRC_TOP_DIR (no system/security/kms found). Set SRC_TOP_DIR manually."
            exit 2
        fi
    fi
fi
echo "[INFO] pack_avb_img.sh: Using SRC_TOP_DIR=${SRC_TOP_DIR}"

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e
set -x
exec 2>&1

# start export core-utils functions for everyone project
. core-utils.sh
# end

# Setup avbtool path and KMS parameters based on PART_BUILD_WITH_KMS_KEYS
if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
    echo "[INFO] Using KMS-aware avbtool for AVB signing"

    KMS_SCRIPT_DIR="${SRC_TOP_DIR}/system/security/kms/script"
    AVBTOOL_CMD="python3 ${KMS_SCRIPT_DIR}/avbtool.py"

    # Auto-select KMS_KEY_CFG_PATH using env_bootstrap.py
    if [ -z "${KMS_KEY_CFG_PATH}" ]; then
        OEM_NAME="${OEM:-$P}"
        if [ -z "$OEM_NAME" ]; then
            OEM_NAME="ppj_fvg4"
        fi
        ENV_BOOTSTRAP_PATH=""
        ATTEMPTED_PATHS=()
        if [ -n "$SRC_TOP_DIR" ]; then
            ENV_BOOTSTRAP_PATH="$SRC_TOP_DIR/system/security/kms/script/env_bootstrap.py"
            ATTEMPTED_PATHS+=("$ENV_BOOTSTRAP_PATH")
        fi
        if [ -z "$ENV_BOOTSTRAP_PATH" ] || [ ! -f "$ENV_BOOTSTRAP_PATH" ]; then
            # Search upwards from script location
            SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
            SEARCH_PATH="$SCRIPT_DIR"
            FOUND=0
            for i in {1..8}; do
                CANDIDATE="$SEARCH_PATH/system/security/kms/script/env_bootstrap.py"
                ATTEMPTED_PATHS+=("$CANDIDATE")
                if [ -f "$CANDIDATE" ]; then
                    ENV_BOOTSTRAP_PATH="$CANDIDATE"
                    FOUND=1
                    break
                fi
                SEARCH_PATH="$(dirname "$SEARCH_PATH")"
            done
            if [ $FOUND -eq 0 ]; then
                ENV_BOOTSTRAP_PATH=""
            fi
        fi
        if [ -z "$ENV_BOOTSTRAP_PATH" ] || [ ! -f "$ENV_BOOTSTRAP_PATH" ]; then
            echo "[ERROR] env_bootstrap.py not found. Attempted paths:" >&2
            for p in "${ATTEMPTED_PATHS[@]}"; do
                echo "  $p" >&2
            done
            exit 1
        fi
        echo "[DEBUG] Calling env_bootstrap.py for OEM: $OEM_NAME"
        # Only capture the last non-empty, non-trace line (should be the config path)
        # Only capture the last non-empty, non-trace line ending with .cfg (should be the actual key config)
        KMS_KEY_CFG_PATH=$(python3 "$ENV_BOOTSTRAP_PATH" --auto-select "$OEM_NAME" 2>&1 | grep -v '^\[TRACE\]' | grep -v '^$' | grep '\.cfg$' | tail -n 1)
        echo "[DEBUG] env_bootstrap.py returned: $KMS_KEY_CFG_PATH"
        if [ -z "$KMS_KEY_CFG_PATH" ] || [ ! -f "$KMS_KEY_CFG_PATH" ]; then
            echo "[ERROR] KMS_KEY_CFG_PATH auto-selection failed. Please check env_bootstrap.py and OEM/project name."
            exit 1
        fi
        export KMS_KEY_CFG_PATH
        echo "[INFO] Auto-selected KMS_KEY_CFG_PATH: $KMS_KEY_CFG_PATH (OEM=$OEM_NAME)"
    fi

    # Read SMARTCARD_PINCODE from kms_key.cfg if not set
    if [ -z "${SMARTCARD_PINCODE}" ]; then
        if [ -f "${KMS_KEY_CFG_PATH}" ]; then
            SMARTCARD_PINCODE=$(grep -A 1 "\[smartcard_info\]" "${KMS_KEY_CFG_PATH}" | grep "smartcard_pw" | cut -d'=' -f2 | tr -d ' ')
            export SMARTCARD_PINCODE
            echo "[INFO] Auto-read SMARTCARD_PINCODE from KMS config: [hidden]"
        else
            echo "[ERROR] KMS_KEY_CFG_PATH not found, cannot read SMARTCARD_PINCODE"
            exit 1
        fi
    fi

    # Extract AVB key ID from config (assuming it's in the ota_sign_keyinfo section)
    KMS_KEY_ID=$(grep -A 5 "\[boot_sign_keyinfo\]" "${KMS_KEY_CFG_PATH}" | grep "sec_boot_sign" | cut -d'=' -f2 | tr -d ' ')

    if [ -z "${KMS_KEY_ID}" ]; then
        echo "[ERROR] Failed to read KMS key ID from config"
        exit 1
    fi

    KMS_SIGNING_PARAMS="--pincode ${SMARTCARD_PINCODE} --key_id ${KMS_KEY_ID}"
    echo "[INFO] KMS signing enabled with key_id=${KMS_KEY_ID}"
else
    echo "[INFO] Using standard avbtool with local keys"
    AVBTOOL_CMD="python3 avbtool"
    KMS_SIGNING_PARAMS="--signing_helper_with_files ${SRC_SECURE_TOOLS_DIR}/avb_pack.sh"
fi

function pack_avb_boot()
{
    local part_name=$1

    if [[ $part_name == *_r ]]; then
        local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta_r
        local part_basename=${part_name%_r}
        local boot_img=${PRODUCT_IMAGE_DIR}/recovery_img/${part_name}.img
        boot_size=$(GPTParse.py -s "${part_name}:size")
    else
        local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta
        local part_basename=$part_name
        local boot_img=${PRODUCT_IMAGE_DIR}/${part_name}.img
        boot_size=$(GPTParse.py -s "${part_name}_a:size")
    fi

    mkdir -p "${avb_out_dir}"
    echo "[DEBUG] pack_avb_boot: part_name=${part_name}"
    echo "[DEBUG] pack_avb_boot: boot_img=${boot_img}"
    echo "[DEBUG] pack_avb_boot: avb_out_dir=${avb_out_dir}"
    echo "[DEBUG] pack_avb_boot: AVBTOOL_CMD=${AVBTOOL_CMD}"
    echo "[DEBUG] pack_avb_boot: PART_BUILD_WITH_KMS_KEYS=${PART_BUILD_WITH_KMS_KEYS}"
    if [ ! -f "${boot_img}" ]; then
        echo "[ERROR] boot_img not found: ${boot_img}"
        exit 1
    fi
    if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
        echo "[DEBUG] pack_avb_boot: KMS_KEY_CFG_PATH=${KMS_KEY_CFG_PATH}"
        echo "[DEBUG] pack_avb_boot: SMARTCARD_PINCODE=${SMARTCARD_PINCODE}"
        echo "[DEBUG] pack_avb_boot: KMS_KEY_ID=${KMS_KEY_ID}"
        echo "[DEBUG] pack_avb_boot: KMS_SIGNING_PARAMS=${KMS_SIGNING_PARAMS}"
        if [ -z "${KMS_KEY_CFG_PATH}" ] || [ ! -f "${KMS_KEY_CFG_PATH}" ]; then
            echo "[ERROR] KMS_KEY_CFG_PATH missing or invalid: ${KMS_KEY_CFG_PATH}"
            exit 1
        fi
        if [ -z "${SMARTCARD_PINCODE}" ]; then
            echo "[ERROR] SMARTCARD_PINCODE missing"
            exit 1
        fi
        if [ -z "${KMS_KEY_ID}" ]; then
            echo "[ERROR] KMS_KEY_ID missing"
            exit 1
        fi
    else
        echo "[DEBUG] pack_avb_boot: KMS OFF mode, skipping KMS checks."
    fi
    echo "[DEBUG] Running avbtool command:"
    echo "${AVBTOOL_CMD} add_hash_footer --partition_name ${part_basename} --partition_size ${boot_size} --image ${boot_img} ${KMS_SIGNING_PARAMS} --output_vbmeta_image ${avb_out_dir}/vbmeta_${part_name}.img --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem --algorithm SHA256_RSA4096"
    ${AVBTOOL_CMD} add_hash_footer \
        --partition_name "${part_basename}" \
        --partition_size "${boot_size}" \
        --image "${boot_img}" \
        ${KMS_SIGNING_PARAMS} \
        --output_vbmeta_image "${avb_out_dir}/vbmeta_${part_name}.img" \
        --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem \
        --algorithm SHA256_RSA4096
    echo "[DEBUG] pack_avb_boot: avbtool command finished"
    if [ ! -f "${avb_out_dir}/vbmeta_${part_name}.img" ]; then
        echo "[ERROR] vbmeta_${part_name}.img not generated!"
        exit 1
    fi
    echo "[DEBUG] pack_avb_boot: vbmeta_${part_name}.img generated successfully"
}

function pack_avb_fs()
{
    local part_name=$1
    local cmdline=$2
    local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta
    local part_img=${PRODUCT_IMAGE_DIR}/${part_name}.img
    part_size=$(GPTParse.py -s "${part_name}_a:size")

    mkdir -p "${avb_out_dir}"
    echo "avbtool add_hashtree_footer to ${part_name}.img part_size=${part_size} cmdline=$cmdline"
    ${AVBTOOL_CMD} add_hashtree_footer \
        --partition_name "${part_name}" \
        --partition_size "${part_size}" \
        --image "${part_img}" \
        ${KMS_SIGNING_PARAMS} \
        --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem \
        --algorithm SHA256_RSA4096 \
        --do_not_generate_fec \
        --do_not_append_vbmeta_image \
        --no_hashtree \
        --internal_release_string ""  \
        --hash_algorithm sha256 \
        --output_vbmeta_image "$avb_out_dir/vbmeta_${part_name}.img" || {
            echo "make ${part_name} vbmeta add footer failed!"
            exit 1
        }
}

# Restore pack_avb_system (remove duplicate/incorrect definition)
function pack_avb_system()
{
    local part_name=$1
    local cmdline=$2
    local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta
    local part_img=${PRODUCT_IMAGE_DIR}/${part_name}.img
    local is_hashtree_verity=$(GPTParse.py -s "${part_name}_a:is_hashtree_verity")
    part_size=$(GPTParse.py -s "${part_name}_a:size")

    mkdir -p "${avb_out_dir}"
    echo "avbtool add_hashtree_footer to ${part_name}.img part_size=${part_size} cmdline=$cmdline"
    if [ "${is_hashtree_verity}" == "True" ]; then
        ${AVBTOOL_CMD} add_hashtree_footer \
        --partition_name "${part_name}" \
        --partition_size "${part_size}" \
        --image "${part_img}" \
        ${KMS_SIGNING_PARAMS} \
        --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem \
        --algorithm SHA256_RSA4096 \
        --do_not_generate_fec \
        --internal_release_string ""  \
        --hash_algorithm sha256 \
        --output_vbmeta_image "$avb_out_dir/vbmeta_${part_name}.img" || {
            echo "make ${part_name} vbmeta add footer failed!"
            exit 1
        }
    fi
}
### DEBUG PATCH: Add step-by-step debug output for KMS_KEY_CFG_PATH auto-selection
# Only run in KMS ON mode - KMS_KEY_CFG_PATH is intentionally empty in KMS OFF mode
if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ] && [ -z "$KMS_KEY_CFG_PATH" ]; then
    echo "[DEBUG] Entering KMS_KEY_CFG_PATH auto-selection block"
    echo "[DEBUG] OEM env: $OEM"
    OEM_NAME="${OEM:-}"
    echo "[DEBUG] OEM_NAME resolved: $OEM_NAME"
    KMS_ENV_BOOTSTRAP_PATH="${KMS_ENV_BOOTSTRAP:-../../../system/security/kms/script/env_bootstrap.py}"
    echo "[DEBUG] KMS_ENV_BOOTSTRAP_PATH: $KMS_ENV_BOOTSTRAP_PATH"
    if [ ! -f "$KMS_ENV_BOOTSTRAP_PATH" ]; then
        echo "[ERROR] env_bootstrap.py not found at $KMS_ENV_BOOTSTRAP_PATH"
        exit 1
    fi
    echo "[DEBUG] Running: python3 $KMS_ENV_BOOTSTRAP_PATH --auto-select $OEM_NAME"
    KMS_KEY_CFG_PATH_RAW=$(python3 "$KMS_ENV_BOOTSTRAP_PATH" --auto-select "$OEM_NAME" 2>&1)
    echo "[DEBUG] env_bootstrap.py output: >>>$KMS_KEY_CFG_PATH_RAW<<<"
    KMS_KEY_CFG_PATH=$(echo "$KMS_KEY_CFG_PATH_RAW" | grep -v TRACE | grep -E '^/' | head -n 1)
    echo "[DEBUG] KMS_KEY_CFG_PATH final: >>>$KMS_KEY_CFG_PATH<<<"
    if [ -z "$KMS_KEY_CFG_PATH" ] || [ ! -f "$KMS_KEY_CFG_PATH" ]; then
        echo "[ERROR] KMS_KEY_CFG_PATH auto-selection failed. Please check env_bootstrap.py and OEM/project name."
        exit 1
    fi
    export KMS_KEY_CFG_PATH
    echo "[DEBUG] KMS_KEY_CFG_PATH exported: $KMS_KEY_CFG_PATH"
fi
    # (Removed duplicate and misplaced function definition and stray code)

function pack_avb_add_verifysetup()
{
    local part_name=$1
    local cmdline=$2
    local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta
    local part_img=${PRODUCT_IMAGE_DIR}/${part_name}.img
    local is_hashtree_verity=$(GPTParse.py -s "${part_name}_a:is_hashtree_verity")
    local hashtree_data_size=$(GPTParse.py -s "${part_name}_a:hashtree_data_size")
    local part_size=$(GPTParse.py -s "${part_name}_a:size")
    local partition_align_size=$((${part_size} - ${hashtree_data_size} - 512*1024))
    local part_name=$1

    if [[ $part_name == *_r ]]; then
        # ...existing code...
        boot_size=$(GPTParse.py -s "${part_name}:size")
    else
        # ...existing code...
        boot_size=$(GPTParse.py -s "${part_name}_a:size")
    fi

    mkdir -p "${avb_out_dir}"
    echo "[DEBUG] pack_avb_boot: part_name=${part_name}"
    echo "[DEBUG] pack_avb_boot: boot_img=${boot_img}"
    echo "[DEBUG] pack_avb_boot: avb_out_dir=${avb_out_dir}"
    echo "[DEBUG] pack_avb_boot: AVBTOOL_CMD=${AVBTOOL_CMD}"
    echo "[DEBUG] pack_avb_boot: PART_BUILD_WITH_KMS_KEYS=${PART_BUILD_WITH_KMS_KEYS}"

    # Check boot image existence
    if [ ! -f "${boot_img}" ]; then
        echo "[ERROR] pack_avb_boot: boot_img not found: ${boot_img}"
        ls -l "$(dirname ${boot_img})"
        exit 1
    fi

    # Check AVB key existence
    if [ ! -f "${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem" ]; then
        echo "[ERROR] pack_avb_boot: AVB key not found: ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem"
        ls -l "${PART_CRYPT_KEY_PATH}/avb/"
        exit 1
    fi

    if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
        echo "[DEBUG] pack_avb_boot: KMS signing params ready: ${KMS_SIGNING_PARAMS}"
    else
        echo "[DEBUG] pack_avb_boot: KMS OFF mode, skipping KMS checks."
    fi

    echo "[DEBUG] Running avbtool command:"
    echo "${AVBTOOL_CMD} add_hash_footer --partition_name ${part_basename} --partition_size ${boot_size} --image ${boot_img} ${KMS_SIGNING_PARAMS} --output_vbmeta_image ${avb_out_dir}/vbmeta_${part_name}.img --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem --algorithm SHA256_RSA4096"

    # Run avbtool and capture output
    ${AVBTOOL_CMD} add_hash_footer \
        --partition_name ${part_basename} \
        --partition_size ${boot_size} \
        --image ${boot_img} \
        ${KMS_SIGNING_PARAMS} \
        --output_vbmeta_image ${avb_out_dir}/vbmeta_${part_name}.img \
        --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem \
        --algorithm SHA256_RSA4096
    avbtool_exit_code=$?
    echo "[DEBUG] pack_avb_boot: avbtool exit code: $avbtool_exit_code"
    if [ $avbtool_exit_code -ne 0 ]; then
        echo "[ERROR] pack_avb_boot: avbtool failed with exit code $avbtool_exit_code"
        exit $avbtool_exit_code
    fi

    if [ ! -f "${avb_out_dir}/vbmeta_${part_name}.img" ]; then
        echo "[ERROR] pack_avb_boot: vbmeta_${part_name}.img not generated!"
        ls -l "${avb_out_dir}"
        exit 1
    fi
    echo "[DEBUG] pack_avb_boot: vbmeta_${part_name}.img generated successfully"
    if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
        ${AVBTOOL_CMD} make_vbmeta_image \
            --output ${vbmeta_img} \
            ${KMS_SIGNING_PARAMS} \
            --algorithm SHA256_RSA4096 \
            --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem \
            --kernel_cmdline "${cmdline}" \
                ${include_boot} \
                ${include_system} || {
                echo "Failed! ******************"
                exit 1
            }
    else
        ${AVBTOOL_CMD} make_vbmeta_image \
            --output ${vbmeta_img} \
            ${KMS_SIGNING_PARAMS} \
            --algorithm SHA256_RSA4096 \
            --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem \
            --kernel_cmdline "${cmdline}" \
            ${include_boot} || {
                echo "Failed! ******************"
                exit 1
            }
    fi
}

function pack_avb_vbmeta()
{
    local part_name=$1
    local vbmeta_img="${PRODUCT_IMAGE_DIR}/${part_name}.img"
    local avb_out_dir="${TARGET_DEPLOY_DIR}/vbmeta"

    echo "[DEBUG] pack_avb_vbmeta: part_name=${part_name}"
    echo "[DEBUG] pack_avb_vbmeta: vbmeta_img=${vbmeta_img}"
    echo "[DEBUG] pack_avb_vbmeta: PRODUCT_IMAGE_DIR=${PRODUCT_IMAGE_DIR}"
    echo "[DEBUG] pack_avb_vbmeta: TARGET_DEPLOY_DIR=${TARGET_DEPLOY_DIR}"
    echo "[DEBUG] pack_avb_vbmeta: AVBTOOL_CMD=${AVBTOOL_CMD}"
    echo "[DEBUG] pack_avb_vbmeta: PART_BUILD_WITH_KMS_KEYS=${PART_BUILD_WITH_KMS_KEYS}"

    # If vbmeta.img was already created by the KMS pre-signing step
    # (create_signed_images.py run before partitions.py), use that file directly.
    if [ -f "${vbmeta_img}" ]; then
        echo "[INFO] pack_avb_vbmeta: ${vbmeta_img} already exists (created by KMS pre-sign step). Skipping rebuild."
        return 0
    fi

    echo "[INFO] pack_avb_vbmeta: ${vbmeta_img} not found. Building from AVB descriptors."

    # Require vbmeta_boot.img (produced by pack_avb_img.sh boot boot)
    if [ ! -f "${avb_out_dir}/vbmeta_boot.img" ]; then
        echo "[ERROR] pack_avb_vbmeta: vbmeta_boot.img not found: ${avb_out_dir}/vbmeta_boot.img"
        ls -l "${avb_out_dir}/" 2>/dev/null || echo "[WARN] avb_out_dir does not exist: ${avb_out_dir}"
        exit 1
    fi
    local include_boot="--include_descriptors_from_image ${avb_out_dir}/vbmeta_boot.img"
    local include_system=""
    if [ -f "${avb_out_dir}/vbmeta_system.img" ]; then
        include_system="--include_descriptors_from_image ${avb_out_dir}/vbmeta_system.img"
    fi

    mkdir -p "$(dirname "${vbmeta_img}")"

    echo "[DEBUG] pack_avb_vbmeta: Running make_vbmeta_image..."
    ${AVBTOOL_CMD} make_vbmeta_image \
        --output "${vbmeta_img}" \
        ${KMS_SIGNING_PARAMS} \
        --algorithm SHA256_RSA4096 \
        --key "${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem" \
        ${include_boot} \
        ${include_system} || {
            echo "[ERROR] pack_avb_vbmeta: make_vbmeta_image failed!"
            exit 1
        }

    if [ ! -f "${vbmeta_img}" ]; then
        echo "[ERROR] pack_avb_vbmeta: ${vbmeta_img} was not generated!"
        exit 1
    fi
    echo "[INFO] pack_avb_vbmeta: ${vbmeta_img} generated successfully"
}

function pack_avb_vbmeta_append()
{
    if [[ $part_name == *_r ]]; then
        local part_name=$1
        local vbmeta_img=${PRODUCT_IMAGE_DIR}/recovery_img/${part_name}.img
        local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta_r
        local include_boot="--include_descriptors_from_image ${avb_out_dir}/vbmeta_boot_r.img"
        local include_system=""
    else
        local part_name=$1
        local vbmeta_img=${PRODUCT_IMAGE_DIR}/${part_name}.img
        local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta
        local include_boot="--include_descriptors_from_image ${avb_out_dir}/vbmeta_boot.img"
        local include_system="--include_descriptors_from_image ${avb_out_dir}/vbmeta_system.img"
    fi
	if [ "$DM_VERIFY_ENABLE" = "y" ]; then
	    cmdline="bootverify dm-verity open dm-mod.waitfor=\$(SYSTEM_PART) dm-mod.create=\""
	    cmdline="${cmdline}$(gen_dm_verity_cmdline_from_vbmeta "system" "\$(SYSTEM_PART)")"
        cmdline="${cmdline}\" root=/dev/dm-0"
	else
        echo "dm-verity closed"
    fi

    ${AVBTOOL_CMD} make_vbmeta_image \
        --output ${vbmeta_img} \
        ${KMS_SIGNING_PARAMS} \
        --algorithm SHA256_RSA4096 \
        --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem \
        --kernel_cmdline "${cmdline}" \
        ${include_boot} \
        ${include_system} || {
            echo "Failed! ******************"
            exit 1
        }
}

cmdline=''

function parse_value(){
    local hash_txt=$1
    local label=$2
    cat ${hash_txt} |grep "${label}" |awk -F: '{print $2}'| sed 's/^[ \t]*//;s/[ \t]*$//'
}
function gen_dm_verity_cmdline(){
    local part_name=$1
    local VERITY_SB_SIZE=$((32 * 1024))
    local dev_part_num=$(GPTParse.py -s "${part_name}_a:part_num")
    local hash_part_num=$(GPTParse.py -s "${part_name}_verity_a:part_num")
    local part_img=${PRODUCT_IMAGE_DIR}/${part_name}.img
    local hash_img=${PRODUCT_IMAGE_DIR}/system_verity.img
    local hash_txt=${TARGET_DEPLOY_DIR}/vbmeta/hash_${part_name}.txt
    # local param1=10
    # local param2=$(($param1 - 2))
    local image_size=$(stat -c "%s" ${part_img})
    # local data_blks=$(((${image_size} - 1024*1024*100)/4096))
    # local data_blks=$((${image_size} / 4096 / ${param1} * ${param2}))
    #align 512 bytes
    # local hash_start_block=$((${image_size} / 512  / ${param1} * ${param2} * 512))
    # local data_len=$(($image_size / 4096 / ${param1} * ${param2} * 4096 / 512))
    # local hash_start_block=$(((${data_blks}*4096 + ${VERITY_SB_SIZE})/4096*4096 + 4096))
    local hash_start_block=1
    local data_len=$(($image_size / 512))
    dd if=/dev/zero of=${hash_img} bs=1M count=100
    # veritysetup -v --debug --data-blocks=${data_blks} --hash-offset=${hash_start_block} format ${part_img} ${hash_img} > ${hash_txt}
    veritysetup -v --debug format ${part_img} ${hash_img} > ${hash_txt}
    local roothash=$(parse_value ${hash_txt} "Root")
    local hashtype=$(parse_value ${hash_txt} "Hash type")
    local uuid=$(parse_value ${hash_txt} "UUID")
    local data_blks=$(parse_value ${hash_txt} "Data blocks")
    local data_blk_size=$(parse_value ${hash_txt} "Data block size")
    local hash_blk_size=$(parse_value ${hash_txt} "Hash block size")
    local algorithm=$(parse_value ${hash_txt} "Hash algorithm")
    local salt=$(parse_value ${hash_txt} "Salt")

    if [ "$DM_VERIFY_ENABLE" = "y" ]; then
        cmdline="dm-verity,,,ro,0 ${data_len} verity ${hashtype} \$(SYSTEM_PART) \$(SYSTEM_VERITY_PART) ${data_blk_size} ${hash_blk_size} ${data_blks} ${hash_start_block} ${algorithm} ${roothash} ${salt}"
        cmdline=$(echo bootverify dm-verity open dm-mod.waitfor=\$\(SYSTEM_PART\),\$\(SYSTEM_VERITY_PART\) dm-mod.create=\"$cmdline 1 \$\(ANDROID_VERITY_MODE\)\" root=/dev/dm-0)
    else
        echo "dm-verity closed"
    fi

    echo $cmdline >> ${hash_txt}
    echo $cmdline
}

function parse_vbmeta_value(){
    local hash_txt=$1
    local label=$2
    cat ${hash_txt} |grep "${label}" |awk -F: '{print $2}'| awk -F " " '{print $1}'
}

function gen_dm_verity_cmdline_from_vbmeta(){
    local part_name=$1
    local cmdline_part_name=$2
    local image_info_txt=${TARGET_DEPLOY_DIR}/vbmeta/image_info_${part_name}.txt
    local part_vbmeta_img=${TARGET_DEPLOY_DIR}/vbmeta/vbmeta_${part_name}.img
    python3 avbtool info_image --image ${part_vbmeta_img} > ${image_info_txt}

    local roothash=$(parse_vbmeta_value ${image_info_txt} "Root Digest")
    local image_size=$(parse_vbmeta_value ${image_info_txt} "Image Size")
    local data_len=$((${image_size} / 512))
    local hashtree_offset=$(parse_vbmeta_value ${image_info_txt} "Tree Offset")
    local hashtype="1"
    local data_blk_size=$(parse_vbmeta_value ${image_info_txt} "Data Block Size")
    local data_blks=$((${image_size} / ${data_blk_size}))
    local hash_blk_size=$(parse_vbmeta_value ${image_info_txt} "Hash Block Size")
    local hash_start_block=$((${hashtree_offset} / ${data_blk_size}))
    local algorithm=$(parse_vbmeta_value ${image_info_txt} "Hash Algorithm")
    local salt=$(parse_value ${image_info_txt} "Salt")

	if [ "$DM_VERIFY_ENABLE" = "y" ]; then
        cmdline="dm-verity-${part_name},,,ro,0 ${data_len} verity ${hashtype} ${cmdline_part_name} ${cmdline_part_name} ${data_blk_size} ${hash_blk_size} ${data_blks} ${hash_start_block} ${algorithm} ${roothash} ${salt} 1 \$(ANDROID_VERITY_MODE)"
        echo $cmdline >> ${image_info_txt}
        echo $cmdline
    else
        echo "dm-verity closed"
    fi
}

if [ -z "${SRC_AVBTOOLS_DIR}" ]; then
    echo "avbtool path is not exist"
    exit 1
fi

cd "${SRC_AVBTOOLS_DIR}/"

part_type=$1
part_name=$2


# Print summary of all critical environment variables and file existence before running
echo "[SUMMARY] pack_avb_img.sh:"
echo "  part_type: ${part_type}"
echo "  part_name: ${part_name}"
echo "  OUTPUT_BUILD_DIR: ${OUTPUT_BUILD_DIR}"
echo "  SRC_AVBTOOLS_DIR: ${SRC_AVBTOOLS_DIR}"
echo "  SRC_SECURE_TOOLS_DIR: ${SRC_SECURE_TOOLS_DIR}"
echo "  PART_CRYPT_KEY_PATH: ${PART_CRYPT_KEY_PATH}"
echo "  PART_BUILD_WITH_KMS_KEYS: ${PART_BUILD_WITH_KMS_KEYS}"
echo "  PRODUCT_IMAGE_DIR_ABS: ${PRODUCT_IMAGE_DIR_ABS}"
echo "  GPT_JSON_PATH: ${GPT_JSON_PATH} (exists: $(if [ -f "${GPT_JSON_PATH}" ]; then echo yes; else echo no; fi))"
echo "  GPT_RECOVERY_JSON_PATH: ${GPT_RECOVERY_JSON_PATH} (exists: $(if [ -f "${GPT_RECOVERY_JSON_PATH}" ]; then echo yes; else echo no; fi))"
echo "  AVB key: ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem (exists: $(if [ -f "${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem" ]; then echo yes; else echo no; fi))"

ret=0
if [ "${part_type}" = "boot" ]; then
    pack_avb_boot "${part_name}" || ret=$?
elif [ "${part_type}" = "fs" ]; then
    pack_avb_fs "${part_name}" "-" || ret=$?
elif [ "${part_type}" = "system" ]; then
    pack_avb_system "${part_name}" "-" || ret=$?
elif [ "${part_type}" = "verifysetup" ]; then
    pack_avb_add_verifysetup "${part_name}" "-" || ret=$?
elif [ "${part_type}" = "vbmeta" ]; then
    pack_avb_vbmeta "${part_name}" || ret=$?
elif [ "${part_type}" = "vbmeta_append" ]; then
    pack_avb_vbmeta_append "${part_name}" || ret=$?
else
    echo "[ERROR] Unknown part_type: ${part_type}"
    ret=99
fi

if [ $ret -ne 0 ]; then
    echo "[FATAL] pack_avb_img.sh failed for part_type=${part_type} part_name=${part_name} with exit code $ret"
    exit $ret
fi
