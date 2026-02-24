#!/usr/bin/env python3
"""
Test script for ESCRYPT SW Signing Client using boot_sign_keyinfo
Signs a test payload using the configured smartcard and key
"""
import os
import sys
import ctypes
import binascii
import hashlib

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from kms_sign_mcu import get_signature_by_swsigningclient, SigKey_use_case_id

TEST_PAYLOAD = b"Test payload for SW signing client"

def sha256_digest(data: bytes) -> bytes:
    sha256 = hashlib.sha256()
    sha256.update(data)
    return sha256.digest()

def main():
    print("=" * 70)
    print("ESCRYPT SW SIGNING CLIENT - SIGNATURE TEST (boot_sign_keyinfo)")
    print("=" * 70)
    print()
    print(f"Test payload (hex): {binascii.hexlify(TEST_PAYLOAD)}")
    print(f"Test payload (ascii): {TEST_PAYLOAD}")
    digest = sha256_digest(TEST_PAYLOAD)
    print(f"SHA256 digest (hex): {binascii.hexlify(digest)}")
    print()
    try:
        print("[INFO] Attempting to sign SHA256 digest using boot_sign_keyinfo...")
        signature = get_signature_by_swsigningclient(
            data=digest,
            key_use_case_id=SigKey_use_case_id.SECURE_BOOT_SIGN_KEY,
            hash_algo="SHA2_256",
            padding_algo="PKCS_V1_5"
        )
        print("[SUCCESS] Signature generated!")
        print(f"Signature (hex): {binascii.hexlify(signature)}")
        print(f"Signature length: {len(signature)} bytes")
    except Exception as e:
        print(f"[ERROR] Failed to sign digest: {e}")
        import traceback
        traceback.print_exc()
        sys.exit(1)
    print("\nTest completed.")
    print("=" * 70)

if __name__ == "__main__":
    main()
