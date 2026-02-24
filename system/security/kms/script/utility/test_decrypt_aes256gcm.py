#!/usr/bin/env python3
"""
Test script for decrypting an image file using AES-256-GCM.
Usage:
  Set environment variables:
    DECRYPT_IMAGE_PATH: Path to encrypted image file
    DECRYPT_KEY_PATH: Path to file containing 32-byte AES key (binary)
    DECRYPT_IV_PATH: Path to file containing 12-byte IV (binary)
    DECRYPT_TAG_PATH: Path to file containing 16-byte GCM tag (binary)
  Example:
    DECRYPT_IMAGE_PATH=/tmp/encrypted.img \
    DECRYPT_KEY_PATH=/tmp/aes_key.bin \
    DECRYPT_IV_PATH=/tmp/aes_iv.bin \
    DECRYPT_TAG_PATH=/tmp/aes_tag.bin \
    python3 test_decrypt_aes256gcm.py
"""
import os
import sys
from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes

# Get paths from environment
IMAGE_PATH = os.getenv('DECRYPT_IMAGE_PATH')
KEY_PATH = os.getenv('DECRYPT_KEY_PATH')
IV_PATH = os.getenv('DECRYPT_IV_PATH')
TAG_PATH = os.getenv('DECRYPT_TAG_PATH')

if not IMAGE_PATH or not KEY_PATH or not IV_PATH or not TAG_PATH:
    print("[ERROR] Please set DECRYPT_IMAGE_PATH, DECRYPT_KEY_PATH, DECRYPT_IV_PATH, DECRYPT_TAG_PATH environment variables.")
    sys.exit(1)

try:
    with open(IMAGE_PATH, 'rb') as f:
        ciphertext = f.read()
    with open(KEY_PATH, 'rb') as f:
        key = f.read()
    with open(IV_PATH, 'rb') as f:
        iv = f.read()
    with open(TAG_PATH, 'rb') as f:
        tag = f.read()
except Exception as e:
    print(f"[ERROR] Failed to read input files: {e}")
    sys.exit(1)

if len(key) != 32:
    print(f"[ERROR] AES-256 key must be 32 bytes, got {len(key)} bytes.")
    sys.exit(1)
if len(iv) != 12:
    print(f"[ERROR] AES-GCM IV must be 12 bytes, got {len(iv)} bytes.")
    sys.exit(1)
if len(tag) != 16:
    print(f"[ERROR] AES-GCM tag must be 16 bytes, got {len(tag)} bytes.")
    sys.exit(1)

try:
    decryptor = Cipher(
        algorithms.AES(key),
        modes.GCM(iv, tag),
    ).decryptor()
    plaintext = decryptor.update(ciphertext) + decryptor.finalize()
    print("[SUCCESS] Decryption completed.")
    # Optionally write output
    output_path = os.getenv('DECRYPT_OUTPUT_PATH', 'decrypted_output.bin')
    with open(output_path, 'wb') as f:
        f.write(plaintext)
    print(f"[INFO] Decrypted output written to: {output_path}")
except Exception as e:
    print(f"[ERROR] Decryption failed: {e}")
    sys.exit(1)
