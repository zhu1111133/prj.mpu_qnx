def run(crypto_providers, keyslots):
    for name, cp in crypto_providers.items():
        print(name, cp)

    assert "WOLFCRYPT_PROVIDER" in crypto_providers, "expected provider not found"
