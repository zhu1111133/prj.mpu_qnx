#!/usr/bin/env bash
# deploy_keyimage.sh
#
# Generates keyimage.bin via key_image.sh for the current customer and stores
# the result directly in:
#   customers/<RB_CUSTOMER_NAME>/security/keyimage/keyimage.bin
#
# The keyimage.json component path references ${ROOT_CUSTOMER_PATH}/security/keyimage/keyimage.bin
# so partitions.py reads the binary from the customers folder directly — no staging needed.
#
# Required environment variables:
#   RB_CUSTOMER_NAME  - Customer/project name (e.g. ppj_fvg4, cpj_byd)
#
# Usage (called from mk_keyimage in hbbin/build.sh):

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

echo "[INFO] deploy_keyimage: customer=${RB_CUSTOMER_NAME}"

# ---------- Validate required environment ----------
if [ -z "${RB_CUSTOMER_NAME}" ]; then
    echo "[ERROR] deploy_keyimage: RB_CUSTOMER_NAME is not set"
    exit 1
fi

# ---------- Generate keyimage.bin via key_image.sh ----------
keyimage_script="${SCRIPT_DIR}/key_image.sh"
if [ ! -f "${keyimage_script}" ]; then
    echo "[ERROR] deploy_keyimage: key_image.sh not found at ${keyimage_script}"
    exit 1
fi

echo "[INFO] Running: key_image.sh -P ${RB_CUSTOMER_NAME}"
bash "${keyimage_script}" -P "${RB_CUSTOMER_NAME}"

# ---------- Verify output (key_image.sh writes directly to customers folder) ----------
customer_keyimage_dir="${SCRIPT_DIR}/../../../customers/${RB_CUSTOMER_NAME}/security/keyimage"
if [ ! -f "${customer_keyimage_dir}/keyimage.bin" ]; then
    echo "[ERROR] deploy_keyimage: keyimage.bin not found at: ${customer_keyimage_dir}/keyimage.bin"
    exit 1
fi
echo "[INFO] deploy_keyimage: keyimage.bin ready at ${customer_keyimage_dir}/keyimage.bin"

