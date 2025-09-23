import os
import sys
from fastecdsa import curve, ecdsa
from cryptography.hazmat.primitives import serialization
from cryptography.hazmat.backends import default_backend
from fastecdsa.encoding.util import int_to_bytes


def find_files(directory, pattern):
    file_list = []
    for root, dirs, files in os.walk(directory):
        for filename in files:
            if filename.startswith(pattern):
                file_list.append(os.path.join(root, filename))
    return file_list


def load_private_key_from_pem(file_path):
    with open(file_path, "rb") as pem_file:
        pem_data = pem_file.read()

    private_key = serialization.load_pem_private_key(pem_data, password=None,
                                                     backend=default_backend())
    private_numbers = private_key.private_numbers()
    private_value = private_numbers.private_value
    return private_value


def sign_files(file_list, private_key):
    for file_path in file_list:
        with open(file_path, "rb") as f:
            file_data = f.read()

            r, s = ecdsa.sign(file_data, private_key, curve=curve.P256)
            r_byte = int_to_bytes(r)
            s_byte = int_to_bytes(s)
            if len(r_byte) < 32:
                r_byte = b'\x00' * (32 - len(r_byte)) + r_byte
            if len(s_byte) < 32:
                s_byte = b'\x00' * (32 - len(s_byte)) + s_byte

        with open(file_path, "ab") as f:
            f.write(r_byte)
            f.write(s_byte)


def main(args):
    directory = args
    prefix = "hsm"
    pem_path = "./images/in/ecdsa-private-key.pem"

    file_list = find_files(directory, prefix)
#    for item in file_list:
#        print(item)

    private_key = load_private_key_from_pem(pem_path)
    sign_files(file_list, private_key)


if __name__ == "__main__":
    main(sys.argv[1])
