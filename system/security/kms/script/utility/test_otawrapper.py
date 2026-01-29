import os
from wrapper.kms_ota_wrapper import get_ota_signing
from kms_sign_mcu import SigKey_use_case_id

payload = b"OTA firmware test payload"

# This writes the hex formatted buffer to update.ecdsa in out folder
get_ota_signing(
    data=payload,
    key_use_case_id=SigKey_use_case_id.PATITION_OTA_SIGN_KEY,
)

# Read and print the update.ecdsa file from out folder
script_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
out_file = os.path.join(script_dir, "out", "update.ecdsa")
with open(out_file, "r") as f:
    print(f.read())
