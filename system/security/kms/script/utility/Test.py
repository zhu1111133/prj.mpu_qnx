import base64
import logging
import argparse
from kms_lib.kms.kms_exceptions import KmsError, KmsLoginError, KmsKeyDerivationError
from lib_ecupki_client import EcupkiClient
from ecupki_proxy import EcupkiProxy, Mechanism
from kms_keyderive_mcu import get_key_values

def test_ecupki_derive_key(pin):
    try:
        # 1. Load values from kms_keys.cfg
        # ---------------------------------------------------------
        section_name = "keystore_keyinfo"

        # Load values from kms_key.cfg using existing function
        cfg = get_key_values(section_name)

        kms_service = cfg["kms_service"]
        key_id = int(cfg["key_id"])
        label_hex = cfg["label"]
        context_b64 = cfg["context"]

        print(f"[CONFIG] {kms_service=} {key_id=}")

        client = EcupkiClient()
        proxy = EcupkiProxy()

        print("[*] Setting PIN...")
        client.set_pin(pin)

        # Decode label + context
        #label_bytes = bytes.fromhex(label_hex)
        #context_bytes = base64.b64decode(context_b64)

       # print(f"label_bytes  = {label_bytes.hex()}")
       # print(f"context_bytes = {context_bytes.hex()}")

        # ---- 2. Prepare label & context ----
        # HEX strings → bytes
        #context_base64 ="Q1NXX0VuY3J5cHRpb25fSFNN"
        #context = "CSW_Encryption_HSM"
       # label_hex ="424f5343485f46564733" # "BOSCH_FVG3"
        #context_bytes = context_base64.encode("utf-8")  # Encode the string as bytes
        #context_base64 = base64.b64encode(context).decode("utf-8")
       # context_base64 = context.b64encode("utf-8")
       # label_hex = label_string.encode('utf-8').hex()  
        #context_hex = "51314E585830567559334A35634852706232356653464E4E"  # "CSW_Encryption_HSM" Q1NXX0VuY3J5cHRpb25fSFNN
        # Convert the string to bytes, then base64 encode it
       # context_hex = base64.b64encode(context_string.encode('utf-8')).decode("utf-8")

        #label_bytes = bytes.fromhex(label_hex)  # Convert hex string to bytes
        #context_bytes = base64.b64decode(context)  # Decode base64 string to bytes
        #context_hex = base64.b64encode(context_base64.encode('utf-8')).decode("utf-8")   # Decode the base64-encoded context string back to bytes

        # ---- 3. Derive Key ----

        print("[*] Calling derive_key_from_keyid() ...")

        derived_key = proxy.derive_key_from_keyid(
        key_id=int(key_id),
        label=label_hex.encode(),
        context=context_b64.encode(),  
        mechanism=Mechanism.ECUPKI_MECH_KDF_CM_HMAC_SHA256_,
        derivedkey_len=16  # SHA256 = 32 bytes
        )

        print("[+] Derived Key:", derived_key.hex())

        client.clear_pin()

    except Exception as e:
        print("[ERROR]", e)

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="ECUPKI Key Derivation")
    parser.add_argument("--pin", required=True, help="Smartcard PIN")

    args = parser.parse_args()
    test_ecupki_derive_key(args.pin)
