import binascii
import sys


def read_binary_file(file_path):
    with open(file_path, 'rb') as file:
        binary_data = file.read()
    hex_data = binascii.hexlify(binary_data)
    hex_string = hex_data.decode('utf-8')
    formatted_hex = ', '.join([f'0x{hex_string[i:i+2]}' for i in range(0, len(hex_string), 2)])
    return formatted_hex

file_path = sys.argv[1]
rsa_file_path = sys.argv[2]
print("file_path is ",file_path)
print("rsa_file_path is ",rsa_file_path)
binary_data = read_binary_file(file_path)
with open(rsa_file_path, 'w') as file:
    file.write(binary_data)
print("rsa file generated,file name ", rsa_file_path)
