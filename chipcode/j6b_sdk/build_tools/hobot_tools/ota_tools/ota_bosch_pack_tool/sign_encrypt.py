#!/usr/bin/env python3
import os
import struct
import hashlib
from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric.utils import decode_dss_signature

HEADER_SIZE = 4096

def load_priv(path):
    with open(path, "rb") as f:
        return serialization.load_pem_private_key(f.read(), None)

def load_pub_raw(pub):
    nums = pub.public_numbers()
    return b'\x04' + nums.x.to_bytes(32, 'big') + nums.y.to_bytes(32, 'big')

def ecdsa_sign_raw(priv, data):
    sig = priv.sign(data, ec.ECDSA(hashes.SHA256()))
    r, s = decode_dss_signature(sig)
    return r.to_bytes(32, 'big') + s.to_bytes(32, 'big')

def aes_ctr_encrypt(key, iv, data):
    cipher = Cipher(algorithms.AES(key), modes.CTR(iv))
    return cipher.encryptor().update(data)

def main():
    update_zip = "update.zip"
    out_dir = "out"
    os.makedirs(out_dir, exist_ok=True)

    # load keys
    root_priv = load_priv("keys/root_priv.pem")
    user_priv = load_priv("keys/user_priv.pem")

    with open("keys/aes.key", "rb") as f:
        aes_key = f.read()

    iv = os.urandom(16)

    # read update.zip
    data = open(update_zip, "rb").read()

    # hash plaintext
    plaintext_hash = hashlib.sha256(data).digest()

    # encrypt
    encrypted = aes_ctr_encrypt(aes_key, iv, data)

    open(os.path.join(out_dir, "update_encrypted.zip"), "wb").write(encrypted)

    # hash encrypted
    encrypted_hash = hashlib.sha256(encrypted).digest()

    # ===== build header =====
    header = bytearray(4096)

    # 固定头
    header[0:5] = bytes.fromhex("7F2182011A")

    # public key
    user_pub_raw = load_pub_raw(user_priv.public_key())
    header[67:67+65] = user_pub_raw

    # user cert（简化：直接用pubkey区）
    user_cert = header[5:222]

    # cert签名（root签）
    cert_hash = hashlib.sha256(user_cert).digest()
    cert_sig = ecdsa_sign_raw(root_priv, cert_hash)
    header[223:223+64] = cert_sig

    # container签名（user签 encrypted hash）
    container_sig = ecdsa_sign_raw(user_priv, encrypted_hash)
    header[287:287+64] = container_sig

    # plaintext hash
    header[0xE00:0xE00+32] = plaintext_hash

    # IV
    header[0xF00:0xF00+16] = iv

    # CRC32
    import zlib
    crc = zlib.crc32(header[:4092]) & 0xFFFFFFFF
    header[4092:4096] = struct.pack(">I", crc)

    open(os.path.join(out_dir, "update.header"), "wb").write(header)

    # final container
    with open(os.path.join(out_dir, "update_enc_signed.zip"), "wb") as f:
        f.write(header)
        f.write(encrypted)

    print("Done!")

if __name__ == "__main__":
    main()