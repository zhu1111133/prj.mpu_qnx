import struct
from typing import List
import os

from kms_sign_mcu import (
    get_signature_by_ecupkiclient,
    get_cvccertificate_by_ecupkiclient,
    SigKey_use_case_id,
)

def print_info(message: str):
    print(f"[INFO] {message}")

def use_case_to_str(key_use_case_id):
    if hasattr(key_use_case_id, "name"):
        return key_use_case_id.name
    return str(key_use_case_id)

class EcupkiKmsWrapper:
    """
    Wrapper class to fetch certificate + signature from ECUPKI
    and return them as a single byte buffer in 0xNN format.
    """

    def __init__(self, key_use_case_id: SigKey_use_case_id):
        self.key_use_case_id = key_use_case_id

    def sign_and_fetch_certificate(self, data: bytes, mechanism: str = "ECDSA") -> None:
        # Fetch certificate in hex format and convert to bytes
        cert_hex = get_cvccertificate_by_ecupkiclient(self.key_use_case_id)
        cert_bytes = bytes.fromhex(cert_hex.decode())

        print_info("OTA signing flow started")
        # Fetch the signature
        signature_bytes = get_signature_by_ecupkiclient(
            data=data,
            key_use_case_id=self.key_use_case_id,
            mechanism=mechanism,
        )

        print_info(f"Signature and certificate generated successfully "f"(total_length={len(cert_bytes + signature_bytes)} bytes)")

        # Prepare the binary buffer
        binary_buffer = cert_bytes + signature_bytes

        # Create out directory in script folder
        script_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
        out_dir = os.path.join(script_dir, "out")
        os.makedirs(out_dir, exist_ok=True)

        # Write hex formatted data to update.ecdsa file
        output_file = os.path.join(out_dir, "update.ecdsa")

        try:
            hex_output = ", ".join(f"0x{b:02X}" for b in binary_buffer)
            with open(output_file, "w") as f:
                # f.write("Output buffer:\n")
                f.write(hex_output)

            print_info(
                f"Output file written successfully: {output_file} "
                f"(length={len(binary_buffer)} bytes)"
            )

        except OSError as e:
            print_info("ERROR: Failed to write update.ecdsa")
            raise RuntimeError(f"File write failed: {e}")

        print_info("OTA signing completed successfully with no errors")

def get_ota_signing(
    data: bytes,
    key_use_case_id: SigKey_use_case_id,
    mechanism: str = "ECDSA",
) -> None:
    # Create an instance of the wrapper and write the data to the file
    wrapper = EcupkiKmsWrapper(key_use_case_id)
    use_case_str = use_case_to_str(key_use_case_id)
    wrapper.sign_and_fetch_certificate(data, mechanism)
