from Crypto.Cipher import AES

key = bytes.fromhex("00000000000000000000000000000000")
data = bytes.fromhex("15c25c146ec7268c216f03d193fce6a4")
cipher = AES.new(key, AES.MODE_ECB)
cipher_text = cipher.encrypt(data)

print(data)
print("加密后的数据:", bytes.hex(cipher_text))
print(bytes.hex(cipher_text)[0:8])
print(bytes.hex(cipher_text)[8:16])
print(key)


# from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes
# from cryptography.hazmat.backends import default_backend

# backend = default_backend()
# cipher = Cipher(algorithms.AES(key), modes.ECB(), backend=backend)
# encryptor = cipher.encryptor()
# ciphertext = encryptor.update(plaintext) + encryptor.finalize()