import os

import secrets
from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes
from cryptography.hazmat.backends import default_backend
from kms_keyderive_mcu import do_key_deriving_kms

def encrypt_update_zip(update_zip_path, output_encrypted_zip_path):
    """
    Encrypts the given update_zip_path using AES-CTR and writes ciphertext to output_encrypted_zip_path.
    Returns (ciphertext, iv) as a tuple for secure wrapper use. IV is never exposed to callers outside the wrapper flow.
    """
    if not os.path.exists(update_zip_path):
        raise FileNotFoundError(f"Input file not found: {update_zip_path}")

    # Derive AES-256 key using KMS logic
    key_hex = do_key_deriving_kms("ota_container_encrypt")
    
    key = bytes.fromhex(key_hex)
    if len(key) != 32:
        raise ValueError("Derived key is not 32 bytes (AES-256)")

    # Generate a random 16-byte IV (CTR nonce)
    iv = secrets.token_bytes(16)

    # logger.info(f"Generated random IV for AES-CTR: {iv.hex()}")
    # Read the input file
    with open(update_zip_path, "rb") as f:
        plaintext = f.read()

    # Encrypt using AES-CTR (cryptography)
    cipher = Cipher(
        algorithms.AES(key),
        modes.CTR(iv),
        backend=default_backend()
    )
    encryptor = cipher.encryptor()
    ciphertext = encryptor.update(plaintext) + encryptor.finalize()
    # logger.info(f"Output file: {output_encrypted_zip_path}")
    # Store only ciphertext in output file (no IV)
    with open(output_encrypted_zip_path, "wb") as f:
        f.write(ciphertext)

    # For new secure flow: always return (ciphertext, iv)
    return (ciphertext, iv)
