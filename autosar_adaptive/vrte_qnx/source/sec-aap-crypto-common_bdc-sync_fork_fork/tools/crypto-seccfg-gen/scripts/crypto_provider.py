import os
import flatbuffers

from seccfg_config_schema_generated import (
    CryptoProviderMappings,
    CryptoProviderMappingsT,
)


def encode(out_dir: str, mappings: CryptoProviderMappingsT):
    crypto_provider_dir = os.path.join(out_dir, "crypto_provider")
    os.makedirs(crypto_provider_dir, exist_ok=True)

    fbb = flatbuffers.Builder()
    fbb.Finish(mappings.Pack(fbb))

    file = os.path.join(crypto_provider_dir, "crypto_provider_mappings.bin")
    with open(file, "wb") as f:
        f.write(fbb.Output())


def decode(out_dir: str) -> CryptoProviderMappingsT:
    m = CryptoProviderMappingsT()

    file = os.path.join(out_dir, "crypto_provider", "crypto_provider_mappings.bin")

    with open(file, "rb") as f:
        data = f.read()
        m = CryptoProviderMappingsT.InitFromObj(CryptoProviderMappings.GetRootAs(data))

    return m
