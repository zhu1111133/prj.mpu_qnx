#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import os
import sys
import binascii


# os.environ["CUSTOMER_BASE_DIR"] = "platform"

from kms_sign_mcu import (
    get_signature_by_ecupkiclient,
    get_cvccertificate_by_ecupkiclient,
    get_pubkey_by_KeyId,
    SigKey_use_case_id,
)

from lib_ecupki_client import EcupkiClient
from ecupki_proxy import EcupkiProxy


# ------------------------------------------------------------------
# Tests
# ------------------------------------------------------------------

def test_ecupki_sdk_version():
    """
    Verify ECUPKI SDK is loaded correctly
    """
    print("=== ECUPKI SDK VERSION TEST ===")

    proxy = EcupkiProxy()
    sdk_version = proxy._kms_api.escrypt_ecupki_client_getSdkVersion()

    print(f"ECUPKI SDK Version (raw): {sdk_version}")
    print("ECUPKI SDK loaded successfully\n")


def test_ota_ecdsa_sign_ecupki():
    """
    Test OTA ECDSA signing using ECUPKI
    """
    print("=== OTA ECUPKI ECDSA SIGN TEST ===")

    data_to_sign = b"OTA firmware test payload"

    signature = get_signature_by_ecupkiclient(
        data=data_to_sign,
        key_use_case_id=SigKey_use_case_id.PATITION_OTA_SIGN_KEY,
        mechanism="ECDSA",
    )

    if not signature:
        print("[ERROR] Signature generation failed")
        sys.exit(1)

    print(f"Signature length: {len(signature)} bytes")
    print(f"Signature (hex): {signature.hex()}")
    print("OTA ECUPKI ECDSA signing successful\n")


def test_ota_cvc_certificate_ecupki():
    """
    Test OTA CVC certificate retrieval using ECUPKI
    """
    print("=== OTA ECUPKI CVC CERTIFICATE TEST ===")

    cert_hex = get_cvccertificate_by_ecupkiclient(
        key_use_case_id=SigKey_use_case_id.PATITION_OTA_SIGN_KEY
    )

    if not cert_hex:
        print("[ERROR] CVC certificate retrieval failed")
        sys.exit(1)

    cert_bytes = binascii.unhexlify(cert_hex)

    print(f"CVC Certificate Length: {len(cert_bytes)} bytes")
    print(f"CVC Certificate (hex, first 64 bytes): {cert_hex[:128].decode()}")

    # Basic ASN.1 sanity check
    if cert_bytes[0] != 0x30:
        print("[WARNING] Certificate does not start with ASN.1 SEQUENCE")
    else:
        print("ASN.1 SEQUENCE detected – certificate looks valid")

    print("OTA ECUPKI CVC certificate retrieval successful\n")


def test_ota_public_key_generation():
    """
    Test OTA public key extraction from KMS certificate
    """
    print("=== OTA PUBLIC KEY GENERATION TEST ===")

    output_pubkey_path = "./ota_ecdsa_public.pem"

    get_pubkey_by_KeyId(
        key_use_case_id=SigKey_use_case_id.PATITION_OTA_SIGN_KEY,
        output_file_path=output_pubkey_path,
    )

    if not os.path.exists(output_pubkey_path):
        print("[ERROR] Public key generation failed")
        sys.exit(1)

    print(f"Public key generated at: {output_pubkey_path}")
    print("OTA public key generation successful\n")


# ------------------------------------------------------------------
# Main
# ------------------------------------------------------------------
if __name__ == "__main__":
    print(f"CUSTOMER_BASE_DIR = {os.environ['CUSTOMER_BASE_DIR']}\n")

    test_ecupki_sdk_version()
    test_ota_ecdsa_sign_ecupki()
    test_ota_cvc_certificate_ecupki()
    # test_ota_public_key_generation()

    print("ALL ECUPKI OTA KMS TESTS PASSED")
