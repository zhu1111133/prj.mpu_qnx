#!/usr/bin/env python3
"""
kms_sign_qtd.py — QTD signing bridge for mkqfs -Z
Reads a raw hash file, signs it via SW Signing Client, writes raw signature.

Usage:
    kms_sign_qtd.py --in <hashfile> --out <sigfile>
"""

import argparse
import sys
import os

# Ensure the script directory is in the path so kms_sign_mcu imports work
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from kms_sign_mcu import get_signature_by_swsigningclient, SigKey_use_case_id

def main():
    parser = argparse.ArgumentParser(description="Sign QTD hash via KMS SW Signing Client")
    parser.add_argument("--in",  dest="hashfile", required=True, help="Input hash file")
    parser.add_argument("--out", dest="sigfile",  required=True, help="Output signature file")
    args = parser.parse_args()

    # Read raw hash bytes
    with open(args.hashfile, "rb") as f:
        hash_data = f.read()

    print(f"[kms_sign_qtd.py] Signing {len(hash_data)} byte hash from '{args.hashfile}'")

    # Sign using ECDSA/SHA2-256 via SW Signing Client
    signature = get_signature_by_swsigningclient(
        data=hash_data,
        key_use_case_id=SigKey_use_case_id.QNX_TRUSTED_DISK_KEY,
        hash_algo="SHA2_256",
        padding_algo="ECDSA",
    )

    # Write raw signature
    with open(args.sigfile, "wb") as f:
        f.write(signature)

    print(f"[kms_sign_qtd.py] Wrote {len(signature)} byte signature to '{args.sigfile}'")

if __name__ == "__main__":
    main()
