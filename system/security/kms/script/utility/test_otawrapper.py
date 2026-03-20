import os
from wrapper.kms_ota_wrapper import get_ota_signing
from kms_sign_mcu import SigKey_use_case_id

payload = bytes.fromhex("USER SHOULD REPLACE THE HASH OF THE OTA IMAGE TO BE SIGNED HERE")  # Example payload, replace with actual data to sign

# Test 1: Write to custom output path
script_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
custom_output = os.path.join(script_dir, "out", "test_custom_signature.ecdsa")

get_ota_signing(
    data=payload,
    key_use_case_id=SigKey_use_case_id.PATITION_OTA_SIGN_KEY,
    output_path=custom_output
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
)

default_output = os.path.join(script_dir, "out", "update.ecdsa")
print(f"[INFO] Signature written to default path: {default_output}")
