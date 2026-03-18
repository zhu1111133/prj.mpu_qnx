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

    def sign_and_fetch_certificate(self, data: bytes, mechanism: str = "ECDSA", output_path: str = None, update_zip_hash: bytes = None, encrypt_update_zip_func=None) -> None:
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

        print_info(f"Signature and certificate generated successfully (total_length={len(cert_bytes + signature_bytes)} bytes)")

        # Prepare the binary buffer (351 bytes)
        binary_buffer = cert_bytes + signature_bytes

        # Prepare the 4092-byte header
        header = bytearray(4092)
        # Write binary_buffer at the start
        header[0:len(binary_buffer)] = binary_buffer

        # Write update.zip hash at 0xE00 (3584), must be 32 bytes
        if update_zip_hash is None or len(update_zip_hash) != 32:
            raise ValueError("update_zip_hash (32 bytes) must be provided for update.header")

        header[0xE00:0xE00+32] = update_zip_hash

        # Generate IV and perform encryption internally, never expose IV outside
        if encrypt_update_zip_func is None:
            raise ValueError("encrypt_update_zip_func must be provided for encryption and IV generation")
        # The encrypt_update_zip_func should return (encrypted_data, iv)
        encrypted_data, iv = encrypt_update_zip_func()
        if len(iv) != 16:
            raise ValueError("IV must be 16 bytes")

        header[0xF00:0xF00+16] = iv

        # The rest is already zero-padded

        # Calculate CRC32 of first 4092 bytes
        import zlib
        crc = zlib.crc32(header) & 0xFFFFFFFF
        crc_bytes = crc.to_bytes(4, byteorder="big")

        # Final output: 4092 bytes header + 4 bytes CRC = 4096 bytes
        output_data = header + crc_bytes

        # Determine output file path
        if output_path:
            output_file = output_path
            output_dir = os.path.dirname(output_file)
            if output_dir:
                os.makedirs(output_dir, exist_ok=True)

        try:
            with open(output_file, "wb") as f:
                f.write(output_data)
            print_info(
                f"Output file written successfully: {output_file} (length={len(output_data)} bytes)"
            )
        except OSError as e:
            print_info("ERROR: Failed to write update.header")
            raise RuntimeError(f"File write failed: {e}")

        print_info("OTA signing completed successfully with no errors")

def get_ota_signing(
    data: bytes,
    key_use_case_id: SigKey_use_case_id,
    mechanism: str = "ECDSA",
    output_path: str = None,
    update_zip_hash: bytes = None,
    encrypt_update_zip_func=None,
) -> None:
    # Create an instance of the wrapper and write the data to the file
    wrapper = EcupkiKmsWrapper(key_use_case_id)
    use_case_str = use_case_to_str(key_use_case_id)
    wrapper.sign_and_fetch_certificate(
        data,
        mechanism,
        output_path,
        update_zip_hash=update_zip_hash,
        encrypt_update_zip_func=encrypt_update_zip_func,
    )
