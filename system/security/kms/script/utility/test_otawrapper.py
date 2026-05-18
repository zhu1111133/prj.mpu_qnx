import os
import hashlib
from wrapper.kms_ota_wrapper import get_ota_signing
from wrapper.encrypt_update_zip import encrypt_update_zip
from kms_sign_mcu import SigKey_use_case_id

payload = bytes.fromhex("USER SHOULD REPLACE THE HASH OF THE OTA IMAGE TO BE SIGNED HERE")  # Example payload, replace with actual data to sign

# Test 1: Write to custom output path
script_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
custom_output = os.path.join(script_dir, "out", "test_custom_signature.ecdsa")

# Paths for update.zip (input) and encrypted output
update_zip_path = os.path.join(script_dir, "out", "update.zip")  # USER SHOULD REPLACE with actual update.zip path
output_encrypted_zip_path = os.path.join(script_dir, "out", "update_encrypted.zip")

# Compute SHA-256 hash of the update.zip (32 bytes)
with open(update_zip_path, "rb") as f:
    update_zip_hash = hashlib.sha256(f.read()).digest()

get_ota_signing(
    data=payload,
    key_use_case_id=SigKey_use_case_id.PATITION_OTA_SIGN_KEY,
    output_path=custom_output,
    update_zip_hash=update_zip_hash,
    encrypt_update_zip_func=lambda: encrypt_update_zip(update_zip_path, output_encrypted_zip_path)
)

print(f"[INFO] Signature written to custom path: {custom_output}")

# Read and print the signature file
with open(custom_output, "r") as f:
    print(f"[INFO] Signature content:\n{f.read()}")

# Test 2: Default behavior (backward compatibility)
print("\n[INFO] Testing default output path...")
get_ota_signing(
    data=payload,
    key_use_case_id=SigKey_use_case_id.PATITION_OTA_SIGN_KEY,
    update_zip_hash=update_zip_hash,
    encrypt_update_zip_func=lambda: encrypt_update_zip(update_zip_path, output_encrypted_zip_path)
)

default_output = os.path.join(script_dir, "out", "update.ecdsa")
print(f"[INFO] Signature written to default path: {default_output}")
