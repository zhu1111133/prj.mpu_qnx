import os
from wrapper.kms_ota_wrapper import get_ota_signing
from kms_sign_mcu import SigKey_use_case_id

payload = b"OTA firmware test payload"

# This writes the buffer to update.ecdsa
get_ota_signing(
    data=payload,
    key_use_case_id=SigKey_use_case_id.PATITION_OTA_SIGN_KEY,
)

# Now read the file and print in 0xNN format
with open("update.ecdsa", "rb") as f:
    buffer = f.read()

print("Output buffer:")
print(", ".join(f"0x{b:02X}" for b in buffer))
