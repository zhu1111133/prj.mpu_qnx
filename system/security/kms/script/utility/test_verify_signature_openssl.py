#!/usr/bin/env python3
"""
Test script for verifying image signature using OpenSSL
Verifies a signature against a payload and public key
"""
import os
import sys
import binascii
import subprocess
import tempfile




# Use BIN_PATH as the payload (can be changed for other bin files)
# If SIGN_TEST_IMAGE env var is set, use it; else use default path
BIN_PATH = os.getenv('SIGN_TEST_IMAGE', os.path.join(
    os.path.dirname(__file__), "..", "..", "..", "..", "chipcode", "j6b_sdk", "deploy", "bl31", "bl31.bin")
)
try:
    with open(BIN_PATH, "rb") as f:
        TEST_PAYLOAD = f.read()
except Exception as e:
    print(f"[ERROR] Failed to read bin file: {e}")
    TEST_PAYLOAD = b""

SIG_PATH = os.getenv('SIGN_TEST_SIGNATURE')
if SIG_PATH and os.path.exists(SIG_PATH):
    try:
        with open(SIG_PATH, 'rb') as f:
            TEST_SIGNATURE = f.read()
        print(f"[INFO] Loaded signature from: {SIG_PATH}")
    except Exception as e:
        print(f"[ERROR] Failed to read signature file: {e}")
        TEST_SIGNATURE = b""
else:
    TEST_SIGNATURE = b""  # Fill with actual signature bytes if not using file
TEST_PUBLIC_KEY_PEM = os.path.join(os.path.dirname(__file__), "..", "..", "..", "keyimage", "platform", "keys", "rsa", "RSA_4096_pub_for_kms.pem")  # Relative path to KMS public key PEM file


def write_temp_file(data, suffix):
    fd, path = tempfile.mkstemp(suffix=suffix)
    with os.fdopen(fd, 'wb') as f:
        f.write(data)
    return path


def verify_signature_openssl(payload, signature, pubkey_path):
    payload_path = write_temp_file(payload, ".bin")
    sig_path = write_temp_file(signature, ".sig")
    try:
        # Use OpenSSL to verify signature
        cmd = [
            "openssl", "dgst", "-sha256", "-verify", pubkey_path,
            "-signature", sig_path, payload_path
        ]
        print(f"[INFO] Running: {' '.join(cmd)}")
        result = subprocess.run(cmd, capture_output=True, text=True)
        print(result.stdout)
        if result.returncode == 0 and "Verified OK" in result.stdout:
            print("[SUCCESS] Signature verified!")
            return True
        else:
            print("[ERROR] Signature verification failed!")
            print(result.stderr)
            return False
    finally:
        os.remove(payload_path)
        os.remove(sig_path)


def main():
    print("=" * 70)
    print("OPENSSL SIGNATURE VERIFICATION TEST")
    print("=" * 70)
    print()
    print(f"Payload file path: {BIN_PATH}")
    print(f"Signature file path: {SIG_PATH if SIG_PATH else '[not set]'}")
    print(f"Public key PEM path: {TEST_PUBLIC_KEY_PEM}")
    print(f"Test payload (hex): {binascii.hexlify(TEST_PAYLOAD)}")
    print(f"Test payload (ascii): {TEST_PAYLOAD}")
    print(f"Signature (hex): {binascii.hexlify(TEST_SIGNATURE)}")
    print()
    if not os.path.exists(TEST_PUBLIC_KEY_PEM):
        print(f"[ERROR] Public key PEM file not found: {TEST_PUBLIC_KEY_PEM}")
        sys.exit(1)
    if not TEST_SIGNATURE:
        print("[ERROR] Please fill TEST_SIGNATURE with actual signature bytes.")
        sys.exit(1)
    verified = verify_signature_openssl(TEST_PAYLOAD, TEST_SIGNATURE, TEST_PUBLIC_KEY_PEM)
    print("\nTest completed.")
    print("=" * 70)

if __name__ == "__main__":
    main()
