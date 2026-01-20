#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import os
import sys
import binascii

os.environ["CUSTOMER_BASE_DIR"] = "platform"
from kms_logging import setup_logging
setup_logging()

from kms_sign_mcu import (
    do_ecdsa_sign_kms,
    get_pubkey_by_KeyId,
    SigKey_use_case_id
)
from lib_ecupki_client import EcupkiClient
from ecupki_proxy import EcupkiProxy

print(EcupkiClient.KMSclient.escrypt_ecupki_client_getSdkVersion.restype)

def test_ota_ecdsa_sign():
    """
    Test OTA ECDSA signing using KMS
    """
    data_to_sign = b"OTA firmware test payload"

    signature = do_ecdsa_sign_kms(
        buf=data_to_sign,
        sha_str="sha256",
        key_use_case_id=SigKey_use_case_id.PATITION_OTA_SIGN_KEY
    )

    print(f"Signature length: {len(signature)} bytes")
    print(f"Signature (hex): {signature.hex()}")
    print("OTA ECDSA signing successful\n")


def test_ota_certificate_generation():
    """
    Test OTA public key / certificate generation
    """
    print("=== OTA CERTIFICATE GENERATION TEST ===")

    output_pubkey_path = "./ota_ecdsa_public.pem"

    get_pubkey_by_KeyId(
        key_use_case_id=SigKey_use_case_id.PATITION_OTA_SIGN_KEY,
        output_file_path=output_pubkey_path
    )

    if os.path.exists(output_pubkey_path):
        print(f"Public key generated at: {output_pubkey_path}")
    else:
        print("Public key generation failed")
        sys.exit(1)

    print("OTA certificate/public-key generation successful\n")


if __name__ == "__main__":
    print(f"CUSTOMER_BASE_DIR = {os.environ['CUSTOMER_BASE_DIR']}\n")

    test_ota_ecdsa_sign()
    test_ota_certificate_generation()

    print("ALL OTA KMS TESTS PASSED")
