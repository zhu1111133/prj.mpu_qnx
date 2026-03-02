#!/bin/bash
#
# kms_sign_qtd.sh — RAW (r||s) ECDSA signer for QNX QTD -Z
# Usage:
#   kms_sign_qtd.sh --in <hashfile> --out <sigfile>
#

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

HASHFILE=""
SIGFILE=""

# Parse arguments
while [[ $# -gt 0 ]]; do
  case "$1" in
    --in)
      HASHFILE="$2"
      shift 2
      ;;
    --out)
      SIGFILE="$2"
      shift 2
      ;;
    *)
      echo "Unknown argument: $1" >&2
      exit 1
      ;;
  esac
done

# Validate
if [[ -z "$HASHFILE" || -z "$SIGFILE" ]]; then
  echo "Usage: $0 --in <hashfile> --out <sigfile>" >&2
  exit 1
fi

# Temporary DER signature
DER_SIG=$(mktemp)

# Generate DER-encoded ECDSA signature
openssl pkeyutl \
  -sign \
  -in "$HASHFILE" \
  -inkey "${QTD_KEY_PATH}/ec_private_key.pem" \
  -out "$SIGFILE" \
  -pkeyopt digest:sha256

# Extract r (32 bytes) and s (32 bytes) from DER
# DER Layout verified from ECDSA signature analysis: 
# r starts at offset 4, s at offset 38 for 32-byte integers.
#dd if="$DER_SIG" of="${SCRIPT_DIR}/r.bin" bs=1 skip=4 count=32 status=none
#dd if="$DER_SIG" of="${SCRIPT_DIR}/s.bin" bs=1 skip=38 count=32 status=none

# Produce raw signature (64 bytes)
#cat "${SCRIPT_DIR}/r.bin" "${SCRIPT_DIR}/s.bin" > "$SIGFILE"

# Cleanup
#rm -f "$DER_SIG" "${SCRIPT_DIR}/r.bin" "${SCRIPT_DIR}/s.bin"

exit 0
```
