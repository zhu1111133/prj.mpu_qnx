#!/bin/bash
#
# kms_sign_qtd.sh — RAW (r||s) ECDSA signer for QNX QTD -Z
# Delegates signing to kms_sign_qtd.py which uses the KMS SW Signing Client.
# Usage:
#   kms_sign_qtd.sh --in <hashfile> --out <sigfile>
#
# KMS customer selection: kms_sign_qtd.py imports kms_sign_mcu.py which
# auto-detects KMS_KEY_CFG_PATH from OEM / RB_CUSTOMER_NAME / P env vars
# (set by platform_build.sh via -P <customer>). No KMS_KEY_CFG_PATH export
# needed in this script.
#

set -euo pipefail

# Resolve OEM name (Priority: OEM > RB_CUSTOMER_NAME > P > ppj_fvg4).
# kms_sign_mcu.py reads OEM / RB_CUSTOMER_NAME / P to auto-select the
# per-customer KMS key config (KMS_KEY_CFG_PATH) when it is imported.
export OEM="${OEM:-${RB_CUSTOMER_NAME:-${P:-ppj_fvg4}}}"
export RB_CUSTOMER_NAME="${OEM}"

KMS_SCRIPT_DIR="${ROOT_PROJECT_PATH}/system/security/kms/script"

exec python3 "${KMS_SCRIPT_DIR}/kms_sign_qtd.py" "$@"