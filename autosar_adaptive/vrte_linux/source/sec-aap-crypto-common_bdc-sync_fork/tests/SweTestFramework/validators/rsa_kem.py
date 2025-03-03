from cryptography.hazmat.primitives import serialization, hashes, keywrap
from cryptography.hazmat.primitives.kdf import pbkdf2


def decapsulate(
    private_key_der: bytes,
    encrypted_keying_data: bytes,
    kdf_salt: bytes,
    kdf_iter: int,
    kdf_key_len: int,
    kdf_hash_fn: str,
) -> bytes:
    priv_key = serialization.load_der_private_key(private_key_der, password=None)
    priv_numbers = priv_key.private_numbers()
    pub_numbers = priv_numbers.public_numbers

    nLen = priv_key.key_size // 8

    if len(encrypted_keying_data) < nLen:
        raise RuntimeError("decryption error")

    # C || WK = EK
    C = encrypted_keying_data[:nLen]
    WK = encrypted_keying_data[nLen:]

    print("C=", C.hex())
    print("WK=", WK.hex())

    # c = StringToInteger (C)
    c = int.from_bytes(C, byteorder="big")
    if c == 0:
        raise RuntimeError("decryption error")
    if c >= pub_numbers.n:
        raise RuntimeError("decryption error")

    # z = c^d mod n
    z = pow(c, priv_numbers.d, pub_numbers.n)

    # Z = IntegerToString (z, nLen)
    Z = z.to_bytes(nLen, byteorder="big")

    print("Z=", Z.hex())

    hash_fn = None
    if kdf_hash_fn == "SHA-1":
        hash_fn = hashes.SHA1()
    elif kdf_hash_fn == "SHA-224":
        hash_fn = hashes.SHA224()
    elif kdf_hash_fn == "SHA-256":
        hash_fn = hashes.SHA256()
    elif kdf_hash_fn == "SHA-384":
        hash_fn = hashes.SHA384()
    elif kdf_hash_fn == "SHA-512":
        hash_fn = hashes.SHA512()
    else:
        raise RuntimeError("unknown hash function")

    print("kdf_salt=", kdf_salt.hex())
    print("kdf_iter=", kdf_iter)
    print("kdf_key_len=", kdf_key_len)
    print("kdf_hash=", kdf_hash_fn)

    # KEK = KDF (Z, kekLen)
    kdf = pbkdf2.PBKDF2HMAC(
        algorithm=hash_fn,
        length=kdf_key_len,
        salt=kdf_salt,
        iterations=kdf_iter,
    )
    kek = kdf.derive(Z)

    print(kek.hex())

    K = keywrap.aes_key_unwrap(kek, WK)

    return K
