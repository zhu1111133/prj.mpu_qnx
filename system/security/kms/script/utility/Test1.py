import base64
import os
import logging
import argparse
import configparser
from kms_lib.kms.kms_exceptions import KmsError, KmsLoginError, KmsKeyDerivationError
from lib_ecupki_client import EcupkiClient
from ecupki_proxy import EcupkiProxy, Mechanism

logging.basicConfig(level=logging.DEBUG)
current_file_path = os.path.abspath(__file__)
for _ in range(6):
    current_file_path = os.path.dirname(current_file_path)
prj_root_dir=current_file_path
file_path = os.path.join(prj_root_dir, "ws", "system", "security", "kms","platform", "keys", "kms_key.cfg")
def load_kms_config(section_name, cfg_path=file_path):
    """Load key information from kms_key.cfg"""
    config = configparser.ConfigParser()
    config.read(cfg_path)

    if section_name not in config:
        raise KeyError(f"Section '{section_name}' not found in {cfg_path}")

    section = config[section_name]

    kms_service = section["kms_service"]
    key_id = int(section["key_id"])
    label_hex = section["label"]
    context_base64 = section["context"]

    return kms_service, key_id, label_hex, context_base64


def test_ecupki_derive_key(pin):
    try:
        # ---------------------------------------------------------
        # 1. Load values from kms_keys.cfg
        # ---------------------------------------------------------
        section_name = "keystore_keyinfo"
        kms_service, key_id, label_hex, context_b64 = load_kms_config(section_name)

        print("\n[*] Loaded from kms_key.cfg")
        print("kms_service:", kms_service)
        print("key_id:", key_id)
        print("label_hex:", label_hex)
        print("context_base64:", context_b64)

        label_bytes = bytes.fromhex(label_hex)             # Hex → bytes
        context_bytes = base64.b64decode(context_b64)      # Base64 → bytes

        # ---------------------------------------------------------
        # 2. Initialize ECUPKI + PIN
        # ---------------------------------------------------------
        client = EcupkiClient()
        proxy = EcupkiProxy()

        print("\n[*] Setting PIN...")
        client.set_pin(pin)
        print("[+] PIN successfully set.")

        # ---------------------------------------------------------
        # 3. Derive Key
        # ---------------------------------------------------------
        print("\n[*] Calling derive_key_from_keyid() ...")

        derived_key = proxy.derive_key_from_keyid(
            key_id=key_id,
            label=label_bytes,
            context=context_b64,
            mechanism=Mechanism.ECUPKI_MECH_KDF_CM_HMAC_SHA256_,
            derivedkey_len=16
        )

        # ---------------------------------------------------------
        # 4. Print Results
        # ---------------------------------------------------------
        derived_hex = derived_key.hex()
        print("\n[+] Derived Key (HEX):", derived_hex)

        expected_sha256 = "C6B1DC39451E7D3B160296F0A367DA58"
        print("[+] Matches Expected?:", derived_hex == expected_sha256)

        client.clear_pin()

    except (KmsError, KmsLoginError, KmsKeyDerivationError) as e:
        print("\n[!] ERROR:", e)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="ECUPKI Key Derivation")
    parser.add_argument("--pin", required=True, help="Smartcard PIN")
    args = parser.parse_args()

    test_ecupki_derive_key(args.pin)
