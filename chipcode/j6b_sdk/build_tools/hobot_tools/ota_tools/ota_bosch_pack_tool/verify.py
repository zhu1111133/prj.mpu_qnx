#!/usr/bin/env python3
import hashlib
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.hazmat.primitives import hashes, serialization

def verify():
    data = open("out/update_enc_signed.zip", "rb").read()

    header = data[:4096]
    encrypted = data[4096:]

    # extract
    iv = header[0xF00:0xF00+16]
    plaintext_hash = header[0xE00:0xE00+32]

    print("IV:", iv.hex())
    print("Hash:", plaintext_hash.hex())

if __name__ == "__main__":
    verify()