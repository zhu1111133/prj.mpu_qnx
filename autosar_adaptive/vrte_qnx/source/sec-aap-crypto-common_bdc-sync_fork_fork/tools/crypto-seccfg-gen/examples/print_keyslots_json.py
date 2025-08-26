def run(crypto_providers, keyslots):
    for ks in keyslots.values():
        print(ks.to_json())
