#!/bin/bash
#
# kms_sign_qtd.sh — RAW (r||s) ECDSA signer for QNX QTD -Z
# Delegates signing to kms_sign_qtd.py which uses the KMS SW Signing Client.
# Usage:
#   kms_sign_qtd.sh --in <hashfile> --out <sigfile>
#

set -euo pipefail

KMS_SCRIPT_DIR="${ROOT_PROJECT_PATH}/system/security/kms/script"
source /root/.local/build-python3-env/bin/activate
exec python3 "${KMS_SCRIPT_DIR}/kms_sign_qtd.py" "$@"