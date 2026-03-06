#!/bin/bash
#
# Secure Boot Image Signing Script
# 
# This script signs all secure boot images (BL31, OP-TEE, U-Boot, ACFG, vbmeta)
# using either KMS (Key Management Service) or local keys based on the
# PART_BUILD_WITH_KMS_KEYS environment variable.
#
# Smartcard PIN is automatically read from KMS config file based on project selection.
#
# Usage:
#   export PART_BUILD_WITH_KMS_KEYS=y  # Enable KMS signing
#   ./build.sh -P ppj_fvg4              # Project selection auto-detects config
#
# Or:
#   export PART_BUILD_WITH_KMS_KEYS=n  # Use local keys
#   ./build.sh -P ppj_fvg4
#

# Enable immediate exit on error for KMS mode (fail fast)
# Temporarily DISABLED set -e for advanced diagnostics
if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ]; then
    # set -e  # DISABLED for diagnostics
    echo "KMS Mode: Strict error checking enabled (build will stop on signing failure) (set -e DISABLED for diagnostics)"
fi

# Trap handlers for diagnostics
trap 'echo "[TRAP] ERR trap triggered at line $LINENO (exit code: $?)"' ERR
trap 'echo "[TRAP] EXIT trap triggered at line $LINENO (exit code: $?)"' EXIT

# Get script directory
# Use BASH_SOURCE[0] with fallback to $0 for compatibility with different invocation methods
SCRIPT_SOURCE="${BASH_SOURCE[0]:-$0}"
if [ -z "$SCRIPT_SOURCE" ]; then
    echo "WARNING: Cannot determine script location, trying to use relative paths"
    SCRIPT_DIR="$(pwd)"
else
    SCRIPT_DIR="$(cd "$(dirname "$SCRIPT_SOURCE")" 2>/dev/null && pwd)"
fi

# Validate SCRIPT_DIR
if [ -z "$SCRIPT_DIR" ]; then
    echo "ERROR: SCRIPT_DIR could not be determined"
    exit 1
fi

# Find project root - use cd and pwd instead of realpath for better compatibility
# Navigate 5 levels up: partition_tools -> hobot_tools -> build_tools -> j6b_sdk -> chipcode -> prj.mpu_qnx
PROJECT_ROOT="$(cd "${SCRIPT_DIR}/../../../../.." 2>/dev/null && pwd)"

if [ -z "$PROJECT_ROOT" ] || [ ! -d "$PROJECT_ROOT" ]; then
    echo "ERROR: Could not determine PROJECT_ROOT from SCRIPT_DIR: ${SCRIPT_DIR}"
    exit 1
fi

# KMS signing script location
KMS_SCRIPT_DIR="${PROJECT_ROOT}/system/security/kms/script"
SIGNING_SCRIPT="${KMS_SCRIPT_DIR}/create_signed_images.py"

# Check if signing script exists
if [ ! -f "${SIGNING_SCRIPT}" ]; then
    echo "WARNING: Signing script not found: ${SIGNING_SCRIPT}"
    echo "Skipping secure boot image signing"
    exit 0  # Exit gracefully, not an error for backward compatibility
fi


# ============================================================
# KMS OFF: Skip signing entirely (develop/local branch behavior)
# Local signing is handled by pre_cmd in sub_config/*.json files
# ============================================================
if [ "${PART_BUILD_WITH_KMS_KEYS}" != "y" ]; then
    echo "=== Secure Boot Signing: DISABLED (KMS mode not enabled) ==="
    echo "Images will NOT be signed (local/develop mode)"
    exit 0
fi

# This script is only called when PART_BUILD_WITH_KMS_KEYS=y
# No need to check mode - always KMS
SIGNING_MODE="KMS"
echo "=== Secure Boot Signing Mode: KMS (Hardware Security Module) ==="
echo "Note: Smartcard PIN will be read from KMS config file"
echo ""

# Check if kms_lib is available (required Python package)
if ! python3 -c "import kms_lib" 2>/dev/null; then
    echo "╔════════════════════════════════════════════════════════════════╗"
    echo "║            KMS LIBRARY NOT FOUND - BUILD FAILED               ║"
    echo "╚════════════════════════════════════════════════════════════════╝"
    echo ""
    echo "ERROR: kms_lib Python package is not installed or not in PYTHONPATH"
    echo ""
    echo "KMS signing requires the kms_lib package which is installed in the Docker container."
    echo ""
    echo "Solution:"
    echo "  1. Run build inside Docker container:"
    echo "     ./build_docker.sh ./build.sh -P ppj_fvg4"
    echo ""
    echo "  OR"
    echo ""
    echo "  2. Disable KMS signing:"
    echo "     export PART_BUILD_WITH_KMS_KEYS=n"
    echo "     ./build.sh -P ppj_fvg4"
    echo ""
    exit 1
fi

PINCODE_ARG=""

# Get deployment and image paths from environment or use defaults
DEPLOY_PATH="${TARGET_DEPLOY_DIR:-${PROJECT_ROOT}/chipcode/j6b_sdk/out/${HR_TARGET_MODE:-debug}-qnx-64/target/deploy}"
IMAGE_PATH="${TARGET_PRODUCT_DIR:-${PROJECT_ROOT}/chipcode/j6b_sdk/out/${HR_TARGET_MODE:-debug}-qnx-64/target/product}"

echo "Deploy Path: ${DEPLOY_PATH}"
echo "Image Path: ${IMAGE_PATH}"
echo "OEM: ${RB_CUSTOMER_NAME:-ppj_fvg4}"
echo ""

# Check if deploy path exists and has bootloader binaries
if [ ! -d "${DEPLOY_PATH}" ]; then
    echo "ERROR: Deploy path does not exist: ${DEPLOY_PATH}"
    echo "Please build bootloader binaries first"
    exit 1
fi

# OEM name (use RB_CUSTOMER_NAME if set, otherwise default to ppj_fvg4)
OEM_NAME="${RB_CUSTOMER_NAME:-ppj_fvg4}"

# Export OEM for Python scripts to auto-detect KMS config file
# This eliminates the need for manual KMS_KEY_CFG_PATH export
export OEM="${OEM_NAME}"

# List of images to sign (KMS ON does not generate recovery variants)
IMAGES_TO_SIGN=(
    "bl31"
    "optee"
    "uboot"
    "acfg"
    "vbmeta"
)

# Wait for optee binary to be available before starting the signing loop.
# optee is built by a separate module that may still be running in parallel.
# The build system copies optee/release/ -> optee/debug/ when debug mode is active.
OPTEE_DEBUG_BIN="${DEPLOY_PATH}/optee/debug/tee-pager_v2.bin"
OPTEE_RELEASE_BIN="${DEPLOY_PATH}/optee/release/tee-pager_v2.bin"
MAX_WAIT_SECONDS=300
WAIT_INTERVAL=10
WAITED=0
echo "[INFO] Checking optee binary availability before signing..."
while true; do
    if [ -f "${OPTEE_DEBUG_BIN}" ]; then
        echo "[INFO] optee/debug binary ready: ${OPTEE_DEBUG_BIN}"
        break
    elif [ -f "${OPTEE_RELEASE_BIN}" ]; then
        echo "[INFO] optee/release binary found, copying to debug/..."
        mkdir -p "$(dirname "${OPTEE_DEBUG_BIN}")"
        cp "${OPTEE_RELEASE_BIN}" "${OPTEE_DEBUG_BIN}"
        echo "[INFO] Copied optee release -> debug binary"
        break
    fi
    if [ ${WAITED} -ge ${MAX_WAIT_SECONDS} ]; then
        echo "[ERROR] optee binary not found after waiting ${MAX_WAIT_SECONDS}s"
        echo "[ERROR] Expected at: ${OPTEE_DEBUG_BIN}"
        echo "[ERROR] Or at:       ${OPTEE_RELEASE_BIN}"
        echo "[ERROR] Ensure the optee module is built before hbbin signing."
        exit 1
    fi
    echo "[INFO] Waiting for optee binary... (${WAITED}/${MAX_WAIT_SECONDS}s elapsed)"
    sleep ${WAIT_INTERVAL}
    WAITED=$((WAITED + WAIT_INTERVAL))
done

# Sign each image
SIGN_SUCCESS=0
SIGN_FAILED=0

echo "[TRACE] Entering image signing loop. Total images: ${#IMAGES_TO_SIGN[@]}"
image_idx=0
for image in "${IMAGES_TO_SIGN[@]}"; do
    echo "----------------------------------------"
    echo "[TRACE] Loop index: $image_idx, Image: ${image}"
    echo "[DEBUG] Signing image: ${image}"
    echo "[DEBUG] Command: python3 ${SIGNING_SCRIPT} --deploy_path ${DEPLOY_PATH} --image_path ${IMAGE_PATH} --oem ${OEM_NAME} --image_name ${image} ${PINCODE_ARG}"
    # Build signing command
    CMD="python3 ${SIGNING_SCRIPT} \
        --deploy_path ${DEPLOY_PATH} \
        --image_path ${IMAGE_PATH} \
        --oem ${OEM_NAME} \
        --image_name ${image} \
        ${PINCODE_ARG}"
    set -x
    if eval ${CMD}; then
        set +x
        echo "[SUCCESS] Signed ${image} (index: $image_idx)"
        SIGN_SUCCESS=$((SIGN_SUCCESS+1))
    else
        EXIT_CODE=$?   # capture BEFORE set +x overwrites $?
        set +x
        echo "[FAILED] Failed to sign ${image} (exit code: ${EXIT_CODE}, index: $image_idx)"
        SIGN_FAILED=$((SIGN_FAILED+1))
        # Print KMS-specific error block, but do not exit immediately
        if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ]; then
            echo ""
            echo "╔════════════════════════════════════════════════════════════════╗"
            echo "║                    KMS SIGNING FAILED                          ║"
            echo "╚════════════════════════════════════════════════════════════════╝"
            echo ""
            echo "ERROR: KMS signing failed for ${image} (index: $image_idx)"
            echo ""
            echo "Possible causes:"
            echo "  1. Smartcard not inserted or not detected"
            echo "  2. Wrong PIN code in KMS config file ([smartcard_info] section)"
            echo "  3. KMS/HSM service unavailable"
            echo "  4. Timeout waiting for smartcard response"
            echo "  5. Wrong KMS config file for this project"
            echo ""
            echo "Continuing to next image (summary will be shown at end)."
            echo ""
        fi
    fi
    echo "[TRACE] Finished signing ${image} (index: $image_idx)"
    echo ""
    image_idx=$((image_idx+1))
done
echo "[TRACE] Exited image signing loop."

# Summary
echo "[TRACE] Entering summary section..."
echo "========================================"
echo "Secure Boot Signing Summary"
echo "========================================"
echo "Mode: ${SIGNING_MODE}"
echo "Successful: ${SIGN_SUCCESS}"
echo "Failed: ${SIGN_FAILED}"
echo "Total: ${#IMAGES_TO_SIGN[@]}"
echo "========================================"

if [ ${SIGN_FAILED} -gt 0 ]; then
    echo "[TRACE] Exiting script with failure (some images failed)"
    echo "ERROR: Some images failed to sign"
    exit 1
else
    echo "[TRACE] Exiting script with success (all images signed)"
    echo "SUCCESS: All secure boot images signed successfully!"
    exit 0
fi
