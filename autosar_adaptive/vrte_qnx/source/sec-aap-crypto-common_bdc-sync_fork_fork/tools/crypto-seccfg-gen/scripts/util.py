from typing import List

from seccfg_config_schema_generated import (
    CryptoObjectType,
    KeySlotType,
    KeyType,
)

import gen_algid


# based on TPS_Manifest
crypto_object_type_mapping = {
    "UNDEFINED": CryptoObjectType.kUndefined,
    "SYMMETRIC-KEY": CryptoObjectType.kSymmetricKey,
    "PRIVATE-KEY": CryptoObjectType.kPrivateKey,
    "PUBLIC-KEY": CryptoObjectType.kPublicKey,
    "SIGNATURE": CryptoObjectType.kSignature,
    "SECRET-SEED": CryptoObjectType.kSecretSeed,
}


# based on TPS_Manifest
slot_type_mapping = {
    "UNDEFINED": KeySlotType.kUnknown,
    "MACHINE": KeySlotType.kMachine,
    "APPLICATION": KeySlotType.kApplication,
}


# must be kept in sync with consts from ara/crypto/common/base_id_types.h
class AllowedUsageFlags:
    kAllowPrototypedOnly = 0
    kAllowDataEncryption = 0x0001
    kAllowDataDecryption = 0x0002
    kAllowSignature = 0x0004
    kAllowVerification = 0x0008
    kAllowKeyAgreement = 0x0010
    kAllowKeyDiversify = 0x0020
    kAllowRngInit = 0x0040
    kAllowKdfMaterial = 0x0080
    kAllowKeyExporting = 0x0100
    kAllowKeyImporting = 0x0200
    kAllowExport = 0x0400
    kAllowExactModeOnly = 0x8000

    kAllowDerivedDataEncryption = kAllowDataEncryption << 16
    kAllowDerivedDataDecryption = kAllowDataDecryption << 16
    kAllowDerivedSignature = kAllowSignature << 16
    kAllowDerivedVerification = kAllowVerification << 16
    kAllowDerivedKeyDiversify = kAllowKeyDiversify << 16
    kAllowDerivedRngInit = kAllowRngInit << 16
    kAllowDerivedKdfMaterial = kAllowKdfMaterial << 16
    kAllowDerivedKeyExporting = kAllowKeyExporting << 16
    kAllowDerivedKeyImporting = kAllowKeyImporting << 16
    kAllowDerivedExactModeOnly = kAllowExactModeOnly << 16


# based on TPS_Manifest
allowed_usage_mapping = {
    "ALLOW-DATA-ENCRYPTION": AllowedUsageFlags.kAllowDataEncryption,
    "ALLOW-DATA-DECRYPTION": AllowedUsageFlags.kAllowDataDecryption,
    "ALLOW-SIGNATURE": AllowedUsageFlags.kAllowSignature,
    "ALLOW-VERIFICATION": AllowedUsageFlags.kAllowVerification,
    "ALLOW-KEY-AGREEMENT": AllowedUsageFlags.kAllowKeyAgreement,
    "ALLOW-KEY-DIVERSIFY": AllowedUsageFlags.kAllowKeyDiversify,
    "ALLOW-DRNG-INIT": AllowedUsageFlags.kAllowRngInit,
    "ALLOW-KDF-MATERIAL": AllowedUsageFlags.kAllowKdfMaterial,
    "ALLOW-KEY-EXPORTING": AllowedUsageFlags.kAllowKeyExporting,
    "ALLOW-KEY-IMPORTING": AllowedUsageFlags.kAllowKeyImporting,
    "ALLOW-EXPORT": AllowedUsageFlags.kAllowExport,
    "ALLOW-EXACT-MODE-ONLY": AllowedUsageFlags.kAllowExactModeOnly,
    "ALLOW-DERIVED-DATA-ENCRYPTION": AllowedUsageFlags.kAllowDerivedDataEncryption,
    "ALLOW-DERIVED-DATA-DECRYPTION": AllowedUsageFlags.kAllowDerivedDataDecryption,
    "ALLOW-DERIVED-SIGNATURE": AllowedUsageFlags.kAllowDerivedSignature,
    "ALLOW-DERIVED-VERIFICATION": AllowedUsageFlags.kAllowDerivedVerification,
    "ALLOW-DERIVED-DIVERSIFY": AllowedUsageFlags.kAllowDerivedKeyDiversify,
    "ALLOW-DERIVED-DRNG-INIT": AllowedUsageFlags.kAllowDerivedRngInit,
    "ALLOW-DERIVED-KDF-MATERIAL": AllowedUsageFlags.kAllowDerivedKdfMaterial,
    "ALLOW-DERIVED-KEY-EXPORTING": AllowedUsageFlags.kAllowDerivedKeyExporting,
    "ALLOW-DERIVED-KEY-IMPORTING": AllowedUsageFlags.kAllowDerivedKeyImporting,
    "ALLOW-DERIVED-EXACT-MODE-ONLY": AllowedUsageFlags.kAllowDerivedExactModeOnly,
}


key_type_mapping = {
    "HSM": KeyType.HSM,
    "LOCAL": KeyType.LOCAL,
}


def crypto_object_type_from_str(v: str) -> CryptoObjectType:
    if v not in crypto_object_type_mapping:
        raise ValueError(f"unexpected value '{v}' for CryptoObjectTypeEnum")
    return crypto_object_type_mapping[v]


def crypto_object_type_to_str(v: CryptoObjectType) -> str:
    for key, val in crypto_object_type_mapping.items():
        if val == v:
            return key
    raise ValueError(f"unexpected value '{v}' for CryptoObjectTypeEnum")


def algid_to_str(v: int) -> str:
    if v == 0:
        return "UNDEFINED"
    for entry in gen_algid.algid_for_keys:
        if entry["value"] == v:
            return entry["name"]
    raise ValueError(f"unexpected value '{v}' for CryptoAlgId")


def algid_from_str(v: str) -> int:
    if v == "UNDEFINED":
        return 0
    for entry in gen_algid.algid_for_keys:
        if entry["name"] == v:
            return entry["value"]
    raise ValueError(f"unexpected name '{v}' for CryptoAlgId")


def slot_type_from_str(v: KeySlotType) -> str:
    if v not in slot_type_mapping:
        raise ValueError(f"unexpected value '{v}' for CryptoKeySlotTypeEnum")
    return slot_type_mapping[v]


def slot_type_to_str(v: CryptoObjectType) -> str:
    for key, val in slot_type_mapping.items():
        if val == v:
            return key
    raise ValueError(f"unexpected value '{v}' for CryptoKeySlotTypeEnum")


def allowed_usage_from_str(v: List[str]) -> int:
    result = 0
    for e in v:
        if e not in allowed_usage_mapping:
            raise RuntimeError(
                f"unexpected value '{e}' for CryptoKeySlotContentAllowedUsage"
            )
        result |= allowed_usage_mapping[e]
    return result


def allowed_usage_to_str(v: int) -> List[str]:
    result: List[str] = []
    for key, val in allowed_usage_mapping.items():
        if (v & val) != 0:
            result.append(key)
    return result


def key_type_to_str(v: KeyType) -> str:
    for key, val in key_type_mapping.items():
        if val == v:
            return key
    return None


def key_type_from_str(v: str) -> KeyType:
    if v not in key_type_mapping:
        return None
    return key_type_mapping[v]
