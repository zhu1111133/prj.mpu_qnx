from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes
from cryptography.hazmat.backends import default_backend
import sys
import hashlib

def calculate_sha256(file_path):
    sha256 = hashlib.sha256()
    with open(file_path, 'rb') as f:
        while chunk := f.read(8192):
            sha256.update(chunk)
    return sha256.digest()

def append_hash_to_file(file_path, hash_value):
    with open(file_path, 'ab') as f:
        f.write(hash_value)

def encrypt(data, key, iv):
    cipher = Cipher(algorithms.AES(key), modes.CBC(iv), backend=default_backend())
    encryptor = cipher.encryptor()

    ciphertext = encryptor.update(data) + encryptor.finalize()
    return ciphertext

def decrypt(ciphertext, key, iv):
    cipher = Cipher(algorithms.AES(key), modes.CBC(iv), backend=default_backend())
    decryptor = cipher.decryptor()

    plaintext = decryptor.update(ciphertext) + decryptor.finalize()
    return plaintext


def main(efusemap_path):
    file_hash = calculate_sha256(efusemap_path)
    print(f"SHA-256 Hash: {file_hash.hex()}")
    append_hash_to_file(efusemap_path, file_hash)

    # The key must same as "build_tools/hobot_tools/keyimage_tools/sym/AES_256_for_efusemap_in_keyimage.txt"
    key = "7e6ef65edb4f5ef665f47f78d957d772618876118ed5d536d2edecc3e6de22f8"

    # Note: don't change IV
    iv = "50faa2625cc7d9124e0804e539c50d53"
    byte_key = bytes.fromhex(key)
    byte_iv = bytes.fromhex(iv)
    print(byte_key.hex())
    print(byte_iv.hex())

    with open(efusemap_path, 'rb') as f:
        plaintext = f.read()

    ciphertext = encrypt(plaintext, byte_key, byte_iv)
    with open("./efuse_map.bin.enc", 'wb') as f:
        f.write(ciphertext)
#    print(f"Ciphertext: {ciphertext.hex()}")

#    decrypted_plaintext = decrypt(ciphertext, key, iv)
#    with open("./efuse_map.bin.dec", 'wb') as f:
#        f.write(decrypted_plaintext)
#    try:
#        print(f"Decrypted Plaintext: {decrypted_plaintext.decode()}")
#    except UnicodeDecodeError:
#        print("Decrypted data is not valid UTF-8. Here is the raw data:")
#        print(decrypted_plaintext)


if __name__ == '__main__':
    main(sys.argv[1])

