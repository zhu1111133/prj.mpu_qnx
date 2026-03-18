#!/usr/bin/env python3
"""
Build Signing Client Test - Mimics build system signing logic
Signs a real image file digest using boot_sign_keyinfo and prints debug info
"""
import os
import sys
import ctypes
import binascii
import hashlib

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from kms_sign_mcu import get_signature_by_swsigningclient, SigKey_use_case_id

IMAGE_PATH = os.getenv('SIGN_TEST_IMAGE', '/tmp/test_image.bin')  # Set this env var or use default

def sha256_digest_file(file_path):
    sha256 = hashlib.sha256()
    with open(file_path, 'rb') as f:
        for byte_block in iter(lambda: f.read(4096), b""):
            sha256.update(byte_block)
    return sha256.digest()

def print_env():
    print("[DEBUG] Environment Variables:")
    for var in ['KMS_KEY_CFG_PATH', 'OEM', 'PATH', 'PYTHONPATH', 'SMARTCARD_PINCODE']:
        print(f"  {var} = {os.getenv(var)}")
    print(f"  Python executable = {sys.executable}")
    print(f"  User = {os.getenv('USER', 'unknown')}")

def main():
    print("=" * 70)
    print("BUILD SIGNING CLIENT TEST - IMAGE SIGNING")
    print("=" * 70)
    print_env()
    print()
    print(f"[INFO] Using image file: {IMAGE_PATH}")
    if not os.path.exists(IMAGE_PATH):
        print(f"[ERROR] Image file not found: {IMAGE_PATH}")
        sys.exit(1)
    digest = sha256_digest_file(IMAGE_PATH)
    print(f"[DEBUG] SHA256 digest (hex): {binascii.hexlify(digest)}")
    print(f"[DEBUG] Digest length: {len(digest)} bytes")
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
        # Write signature to file if SIGN_TEST_SIGNATURE env var is set
        sig_path = os.getenv('SIGN_TEST_SIGNATURE')
        if sig_path:
            try:
                with open(sig_path, 'wb') as sigf:
                    sigf.write(signature)
                print(f"[INFO] Signature written to: {sig_path}")
            except Exception as e:
                print(f"[ERROR] Failed to write signature file: {e}")
    except Exception as e:
        print(f"[ERROR] Failed to sign digest: {e}")
        import traceback
        traceback.print_exc()
        sys.exit(1)
    print("\nTest completed.")
    print("=" * 70)

if __name__ == "__main__":
    main()
