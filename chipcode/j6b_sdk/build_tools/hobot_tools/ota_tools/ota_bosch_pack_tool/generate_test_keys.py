#!/usr/bin/env python3
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.hazmat.primitives import serialization
import os

def save_pem(obj, path, is_private=False):
    with open(path, "wb") as f:
        if is_private:
            f.write(obj.private_bytes(
                encoding=serialization.Encoding.PEM,
                format=serialization.PrivateFormat.TraditionalOpenSSL,
                encryption_algorithm=serialization.NoEncryption()
            ))
        else:
            f.write(obj.public_bytes(
                encoding=serialization.Encoding.PEM,
                format=serialization.PublicFormat.SubjectPublicKeyInfo
            ))

def main():
    os.makedirs("keys", exist_ok=True)

    # Root key
    root_priv = ec.generate_private_key(ec.SECP256R1())
    root_pub = root_priv.public_key()

    save_pem(root_priv, "keys/root_priv.pem", True)
    save_pem(root_pub, "keys/root_pub.pem")

    # User key
    user_priv = ec.generate_private_key(ec.SECP256R1())
    user_pub = user_priv.public_key()

    save_pem(user_priv, "keys/user_priv.pem", True)
    save_pem(user_pub, "keys/user_pub.pem")

    # AES key
    with open("keys/aes.key", "wb") as f:
        f.write(os.urandom(32))

    print("Keys generated in ./keys")

if __name__ == "__main__":
    main()