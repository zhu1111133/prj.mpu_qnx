"""
sign_nor_images.py – KMS-based per-chunk ECDSA signing for NOR-flash OTA images.

This module replaces the local-key signing path in:
    pack_flash_img.py::IMAGE_SIGN.sign_to_img()

when PART_BUILD_WITH_KMS_KEYS=y.

Signing modes
─────────────
KMS ON  (PART_BUILD_WITH_KMS_KEYS=y)
    Each 2 MB image block is SHA-256 hashed and signed via the KMS ECUPKI client
    using the ECDSA key resolved from [ota_sign_keyinfo] → ota_container_sign
    in the customer's kms_key.cfg.
    key ID example (ppj_fvg4): 6506198

KMS OFF (PART_BUILD_WITH_KMS_KEYS=n  or  unset)
    The caller (pack_flash_img.py) continues to use the existing local
    ota_p256_private.pem path via nor_img_sec.sign_ota() – no change.

Output format (per block, identical to local-key path)
───────────────────────────────────────────────────────
    [ block_data (img_split_size bytes) ][ sig_slot (sign_size bytes) ]
    sig_slot = [ 32-byte R ][ 32-byte S ][ zero-padding to sign_size ]

Usage (called from pack_flash_img.py::HBImg.add_sign)
──────────────────────────────────────────────────────
    from wrapper.sign_nor_images import sign_to_img_kms, is_kms_mode

    if is_kms_mode():
        sign_to_img_kms(img_path, img_split_size, sign_size)
    else:
        img_sign = IMAGE_SIGN()
        img_sign.sign_to_img(local_key, img_path, img_split_size, sign_size)
"""

import hashlib
import logging
import os
from typing import Tuple

logger = logging.getLogger(__name__)

# ─────────────────────────────────────────────────────────────────────────────
# KMS mode guard
# ─────────────────────────────────────────────────────────────────────────────

def is_kms_mode() -> bool:
    """Return True when the build is running in KMS ON mode."""
    return os.getenv("PART_BUILD_WITH_KMS_KEYS", "n").strip().lower() == "y"


# ─────────────────────────────────────────────────────────────────────────────
# Lazy KMS library import (avoids hard dependency when KMS libs not installed)
# ─────────────────────────────────────────────────────────────────────────────

_kms_sign_mcu_mod = None


def _get_kms_sign_mcu():
    global _kms_sign_mcu_mod
    if _kms_sign_mcu_mod is None:
        try:
            import kms_sign_mcu as _mod  # noqa: PLC0415
            _kms_sign_mcu_mod = _mod
        except ImportError as exc:
            raise RuntimeError(
                "kms_sign_mcu module not available. "
                "Ensure KMS libraries are installed in the Docker build environment."
            ) from exc
    return _kms_sign_mcu_mod


# ─────────────────────────────────────────────────────────────────────────────
# Per-chunk KMS ECDSA signing
# ─────────────────────────────────────────────────────────────────────────────

def sign_chunk_kms(chunk_data: bytes) -> bytes:
    """Sign one NOR-flash image block with KMS ECDSA (ota_container_sign key).

    The function:
      1. Computes SHA-256 of chunk_data.
      2. Sends the hash to the KMS ECUPKI client using
         SigKey_use_case_id.PATITION_OTA_SIGN_KEY  →  [ota_sign_keyinfo] →
         ota_container_sign (e.g. key ID 6506198 for ppj_fvg4).
         NOTE: This key is an ECUPKI key and MUST be accessed via
         get_signature_by_ecupkiclient(), not do_ecdsa_sign_kms() /
         KmsEcdsaSigner (SigningProxy), which does not have visibility of it.
      3. Returns the raw R‖S bytes produced by escrypt_ecupki_client_generateSignature.
         The C library returns raw bytes (NOT ASN.1 DER), so parse_ecdsa_signature()
         must NOT be called on the result.

    Args:
        chunk_data: Raw block bytes (typically 2 MB = 2 * 1024 * 1024 bytes).

    Returns:
        64-byte raw ECDSA signature: 32-byte R ‖ 32-byte S (big-endian, zero-padded).

    Raises:
        RuntimeError: If KMS signing fails or the returned signature is malformed.
    """
    mod = _get_kms_sign_mcu()
    use_case = mod.SigKey_use_case_id.PATITION_OTA_SIGN_KEY

    sha256_hash = hashlib.sha256(chunk_data).digest()   # 32 bytes
    logger.debug(
        "sign_chunk_kms: signing SHA-256 hash of %d-byte chunk, use_case=%s",
        len(chunk_data), use_case,
    )

    # ota_container_sign (key 6506198) is an ECUPKI key — must use
    # get_signature_by_ecupkiclient (ECUPKI path), NOT do_ecdsa_sign_kms
    # (KmsEcdsaSigner/SigningProxy path, which does not have access to this key).
    # IMPORTANT: get_signature_by_ecupkiclient returns raw R‖S bytes directly
    # from escrypt_ecupki_client_generateSignature (not ASN.1 DER).
    # Do NOT call parse_ecdsa_signature() on the result — that would fail with
    # "Expected SEQUENCE" because the first byte is not the DER tag 0x30.
    raw_sig: bytes = mod.get_signature_by_ecupkiclient(
        data=sha256_hash,
        key_use_case_id=use_case,
        mechanism="ECDSA",
    )

    if len(raw_sig) < 64:
        raise RuntimeError(
            f"KMS ECDSA signature is too short: expected 64 bytes, got {len(raw_sig)}. "
            "Verify the KMS key type is P-256 ECDSA."
        )

    # Normalise to exactly 32 + 32 bytes (P-256 raw format, big-endian, zero-padded)
    r_bytes = raw_sig[:32].rjust(32, b'\x00')
    s_bytes = raw_sig[32:64].rjust(32, b'\x00')

    logger.debug(
        "sign_chunk_kms: signature OK – R=%s... S=%s...",
        r_bytes[:4].hex(), s_bytes[:4].hex(),
    )
    return r_bytes + s_bytes   # 64 bytes total


# ─────────────────────────────────────────────────────────────────────────────
# Full image in-place signing (KMS ON replacement for IMAGE_SIGN.sign_to_img)
# ─────────────────────────────────────────────────────────────────────────────

def sign_to_img_kms(img_path: str, img_split_size: int, sign_size: int) -> None:
    """Sign a NOR-flash image in-place using KMS ECDSA (KMS ON replacement).

    This is the KMS-ON equivalent of:
        pack_flash_img.py::IMAGE_SIGN.sign_to_img(key, img_name, img_split_size, sign_size)

    It reads the image in blocks of img_split_size bytes, appends a KMS ECDSA
    signature (zero-padded to sign_size bytes) after each block, and writes the
    modified data back to the same file.

    The output format is byte-for-byte identical to the local-key path so that
    the OTA client / mk_otapackage.py can process both KMS and non-KMS images
    without any changes.

    Args:
        img_path:       Path to the image file to sign in-place.
        img_split_size: Block size (bytes) per signing unit, e.g. 2 * 1024 * 1024.
        sign_size:      Signature slot size per block, e.g. 2048.
                        The 64-byte R‖S is zero-padded to fill the full slot.

    Raises:
        FileNotFoundError: If img_path does not exist.
        RuntimeError:      If KMS signing fails for any block.
    """
    if not os.path.isfile(img_path):
        raise FileNotFoundError(f"NOR image not found: {img_path}")

    logger.info(
        "sign_to_img_kms: signing '%s'  (block=%d B, sign_slot=%d B) via KMS ota_container_sign",
        img_path, img_split_size, sign_size,
    )

    signed_data = bytearray()
    block_count = 0

    with open(img_path, "rb") as fh:
        while True:
            block = fh.read(img_split_size)
            if not block:
                break

            raw_sig = sign_chunk_kms(block)          # 64 bytes R‖S

            # Pad signature slot to sign_size (same as local-key path)
            if len(raw_sig) > sign_size:
                raise RuntimeError(
                    f"Signature length ({len(raw_sig)}) exceeds sign_size ({sign_size}). "
                    "Increase sign_size or check key type."
                )
            padded_sig = raw_sig + b'\x00' * (sign_size - len(raw_sig))

            signed_data += block + padded_sig
            block_count += 1
            logger.debug(
                "sign_to_img_kms: block %d signed (%d B data + %d B sig slot)",
                block_count, len(block), len(padded_sig),
            )

    # Write back in-place
    with open(img_path, "rb+") as fh:
        fh.seek(0)
        fh.write(signed_data)
        fh.truncate()   # remove any tail from original file if new content is shorter

    logger.info(
        "sign_to_img_kms: completed – %d blocks signed, %d bytes written to '%s'",
        block_count, len(signed_data), img_path,
    )
    print(
        f"[INFO] sign_to_img_kms: {block_count} blocks signed via KMS "
        f"(ota_container_sign) → '{img_path}'"
    )
