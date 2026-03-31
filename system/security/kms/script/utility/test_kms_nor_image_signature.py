#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
test_kms_nor_image_signature.py
───────────────────────────────
Signature verification test for KMS-ON OTA-signed NOR-flash images.

Background
──────────
When PART_BUILD_WITH_KMS_KEYS=y, each NOR image block is signed via the KMS
ECUPKI client (key use case: ota_container_sign, key ID 6506198 for ppj_fvg4).
The signing path in sign_nor_images.py is:

    sha256_hash = SHA-256(block_data)                        # 32 bytes
    raw_sig     = ECUPKI_sign(sha256_hash, "ECDSA")         # raw ECDSA (CKM_ECDSA)
                                                             # → 64 bytes raw R‖S

The output image layout (per block):
    ┌─────────────────────────────────────────┐
    │  block_data   (NOR_IMG_SPLIT_SIZE bytes) │  default: 2 097 152 B (2 MiB)
    ├─────────────────────────────────────────┤
    │  sig_slot     (NOR_SIGN_SIZE bytes)      │  default: 2 048 B
    │  ├── R_bytes  [0:32]                    │
    │  ├── S_bytes  [32:64]                   │
    │  └── zero-pad [64:NOR_SIGN_SIZE]        │
    └─────────────────────────────────────────┘

IMPORTANT — which public key to use
────────────────────────────────────
The signing key is ota_container_sign (key ID 6506198 for ppj_fvg4),
configured in system/security/kms/keys/platform/kms_key.cfg.

The public key for that key must be fetched from the KMS ECUPKI system.
Do NOT use keyimage key files (e.g. 6502244_*_PUB.pem) — those correspond
to a different key ID and will always produce InvalidSignature.

Recommended usage when KMS is available:
    python3 test_kms_nor_image_signature.py --kms-fetch-pubkey

Or provide the correct PEM (fetched previously from KMS):
    python3 test_kms_nor_image_signature.py --pubkey /path/to/6506198_OTA_PUB.pem

Usage
─────
  # Fetch the OTA signing public key from KMS and verify (recommended)
  python3 test_kms_nor_image_signature.py --kms-fetch-pubkey

  # Verify with a known-correct PEM file
  python3 test_kms_nor_image_signature.py --pubkey /path/to/correct_ota_pub.pem

  # Verify a single image
  python3 test_kms_nor_image_signature.py --kms-fetch-pubkey --image MCU_signed.img

  # Verbose per-block output
  python3 test_kms_nor_image_signature.py --kms-fetch-pubkey --verbose

Environment overrides (optional)
─────────────────────────────────
  KMS_NOR_IMG_DIR    override the default ota_signed_img directory
  KMS_NOR_PUBKEY     path to EC public key PEM (alternative to --kms-fetch-pubkey)
  KMS_NOR_BLOCK_SIZE override block size in bytes  (default 2097152)
  KMS_NOR_SIGN_SIZE  override signature slot size in bytes  (default 2048)
"""

import argparse
import hashlib
import os
import sys
import tempfile
from pathlib import Path
from typing import List, NamedTuple, Optional

# ─────────────────────────────────────────────────────────────────────────────
# Optional dependency check
# ─────────────────────────────────────────────────────────────────────────────
try:
    from cryptography.hazmat.primitives import hashes, serialization
    from cryptography.hazmat.primitives.asymmetric import ec
    from cryptography.hazmat.primitives.asymmetric.utils import encode_dss_signature
    from cryptography.exceptions import InvalidSignature
    _CRYPTO_AVAILABLE = True
except ImportError:
    _CRYPTO_AVAILABLE = False

# ─────────────────────────────────────────────────────────────────────────────
# Default paths and parameters
# ─────────────────────────────────────────────────────────────────────────────
_THIS_DIR  = Path(__file__).resolve().parent
_REPO_ROOT = _THIS_DIR.parents[4]   # …/mpu/prj.mpu_qnx

# Default fallback pubkey path (keyimage key — ONLY correct if the OTA signing
# key happens to be the same; for ppj_fvg4 it is NOT: use --kms-fetch-pubkey)
DEFAULT_PUBKEY_PATH = str(
    _THIS_DIR / ".." / ".." / ".." / "keyimage" / "platform" / "keys" / "ecc"
    / "6502244_RBA2FVG4_1_COMMON1_CN_PUB.pem"
)
DEFAULT_IMG_DIR = str(
    _REPO_ROOT / "chipcode" / "j6b_sdk" / "out" / "debug-qnx-64"
    / "target" / "product" / "img_packages" / "ota_signed_img"
)

# NOR image signing parameters (from part_env.json)
DEFAULT_BLOCK_SIZE = 2 * 1024 * 1024   # 2 097 152 bytes
DEFAULT_SIGN_SIZE  = 2048               # bytes per signature slot

# Signature occupies the first 64 bytes of each sig_slot (32-byte R + 32-byte S)
SIG_RAW_BYTES = 64

# KMS OTA signing key use case name (maps to ota_container_sign in kms_key.cfg)
_KMS_OTA_USE_CASE = "PATITION_OTA_SIGN_KEY"

# ─────────────────────────────────────────────────────────────────────────────
# Result containers
# ─────────────────────────────────────────────────────────────────────────────
class BlockResult(NamedTuple):
    block_idx:  int
    data_len:   int
    r_hex:      str
    s_hex:      str
    sha256_hex: str
    passed:     bool
    error:      str


class ImageResult(NamedTuple):
    image_path:     str
    total_blocks:   int
    passed_blocks:  int
    failed_blocks:  int
    block_results:  List[BlockResult]
    error:          str


# ─────────────────────────────────────────────────────────────────────────────
# KMS public key fetch (via ECUPKI certificate)
# ─────────────────────────────────────────────────────────────────────────────
def fetch_ota_pubkey_from_kms() -> "ec.EllipticCurvePublicKey":
    """Fetch the OTA NOR-image signing public key from the KMS ECUPKI service.

    The OTA signing key (ota_container_sign, e.g. key ID 6506198 for ppj_fvg4)
    is an ECUPKI key.  Its corresponding public key is embedded in the CVC/X.509
    certificate returned by escrypt_ecupki_client_retrieveCertificate.

    This is the ONLY reliable way to get the correct public key for verifying
    images produced by sign_nor_images.py (KMS ON path).  Do NOT use keyimage
    PEM files (e.g. 6502244_*) — those are for a different key ID.

    Returns:
        EllipticCurvePublicKey ready for verification.

    Raises:
        RuntimeError: if KMS libs are unavailable or the certificate cannot
                      be parsed.
    """
    try:
        import sys as _sys
        _script_dir = str(Path(__file__).resolve().parents[1])
        if _script_dir not in _sys.path:
            _sys.path.insert(0, _script_dir)
        from kms_sign_mcu import get_cvccertificate_by_ecupkiclient, SigKey_use_case_id
    except ImportError as exc:
        raise RuntimeError(
            "Cannot import kms_sign_mcu.  Ensure KMS libraries are installed "
            "and run from within the KMS build environment."
        ) from exc

    use_case = getattr(SigKey_use_case_id, _KMS_OTA_USE_CASE)
    print(f"  [KMS] Fetching OTA signing certificate "
          f"(use_case={_KMS_OTA_USE_CASE}) …", flush=True)

    cert_hex: bytes = get_cvccertificate_by_ecupkiclient(use_case)
    cert_der: bytes = bytes.fromhex(cert_hex.decode("ascii"))

    if not cert_der:
        raise RuntimeError("ECUPKI returned an empty certificate.")

    # Try X.509 DER first, then fall back to PEM extraction via OpenSSL
    try:
        from cryptography.x509 import load_der_x509_certificate
        cert_obj = load_der_x509_certificate(cert_der)
        pubkey = cert_obj.public_key()
        if not isinstance(pubkey, ec.EllipticCurvePublicKey):
            raise ValueError("Certificate public key is not an EC key.")
        print(f"  [KMS] Certificate loaded (DER X.509, "
              f"subject={cert_obj.subject.rfc4514_string()[:60]})")
        return pubkey
    except Exception as x509_err:
        pass  # Fall through to OpenSSL subprocess extraction

    # Fall back: write DER cert to temp file and extract public key via OpenSSL
    import subprocess
    with tempfile.NamedTemporaryFile(suffix=".der", delete=False) as tf:
        tf.write(cert_der)
        der_path = tf.name
    pem_path = der_path + "_pubkey.pem"
    try:
        subprocess.run(
            ["openssl", "x509", "-inform", "DER", "-in", der_path,
             "-pubkey", "-noout", "-out", pem_path],
            check=True, capture_output=True,
        )
        with open(pem_path, "rb") as f:
            pubkey = serialization.load_pem_public_key(f.read())
        if not isinstance(pubkey, ec.EllipticCurvePublicKey):
            raise ValueError("Extracted key is not an EC key.")
        print("  [KMS] Certificate public key extracted via OpenSSL.")
        return pubkey
    except Exception as ossl_err:
        raise RuntimeError(
            f"Could not parse ECUPKI certificate.\n"
            f"  X.509 DER parse error : {x509_err}\n"
            f"  OpenSSL fallback error: {ossl_err}\n"
            f"  Certificate bytes (first 32): {cert_der[:32].hex()}"
        )
    finally:
        for p in (der_path, pem_path):
            try:
                os.unlink(p)
            except OSError:
                pass


# ─────────────────────────────────────────────────────────────────────────────
# PEM public key loader
# ─────────────────────────────────────────────────────────────────────────────
def load_ec_public_key(pem_path: str) -> "ec.EllipticCurvePublicKey":
    """Load an EC public key from a PEM file."""
    if not _CRYPTO_AVAILABLE:
        raise RuntimeError(
            "The 'cryptography' Python package is required.\n"
            "Install it with:  pip3 install cryptography"
        )
    pem_path = os.path.realpath(pem_path)
    if not os.path.isfile(pem_path):
        raise FileNotFoundError(f"EC public key PEM not found: {pem_path}")
    with open(pem_path, "rb") as f:
        key = serialization.load_pem_public_key(f.read())
    if not isinstance(key, ec.EllipticCurvePublicKey):
        raise ValueError(f"Key at {pem_path} is not an EC public key.")
    return key


def pubkey_fingerprint(pubkey: "ec.EllipticCurvePublicKey") -> str:
    """Return a short SHA-256 fingerprint of the DER-encoded public key."""
    der = pubkey.public_bytes(
        serialization.Encoding.DER,
        serialization.PublicFormat.SubjectPublicKeyInfo,
    )
    return hashlib.sha256(der).hexdigest()[:16]


# ─────────────────────────────────────────────────────────────────────────────
# Signature conversion helper
# ─────────────────────────────────────────────────────────────────────────────
def raw_rs_to_der(raw_sig: bytes) -> bytes:
    """Convert 64-byte raw R‖S to ASN.1 DER for the cryptography library."""
    if len(raw_sig) < SIG_RAW_BYTES:
        raise ValueError(
            f"Raw signature too short: expected {SIG_RAW_BYTES} bytes, "
            f"got {len(raw_sig)}"
        )
    r = int.from_bytes(raw_sig[:32], "big")
    s = int.from_bytes(raw_sig[32:64], "big")
    return encode_dss_signature(r, s)


# ─────────────────────────────────────────────────────────────────────────────
# Per-block verification
# ─────────────────────────────────────────────────────────────────────────────
def verify_block(
    block_idx:  int,
    block_data: bytes,
    raw_sig:    bytes,
    public_key: "ec.EllipticCurvePublicKey",
) -> BlockResult:
    """Verify the ECDSA-P256 signature of one NOR-flash image block.

    sign_nor_images.py computed SHA-256(block_data) and sent the 32-byte hash
    to ECUPKI with mechanism="ECDSA" (raw ECDSA, CKM_ECDSA — no library
    re-hashing).  Verifying with ECDSA(SHA256()) on the original block_data
    is equivalent: the library computes sha256(block_data) internally, matching
    what was signed.
    """
    sha256_digest = hashlib.sha256(block_data).digest()
    r_hex = raw_sig[:32].hex()
    s_hex = raw_sig[32:64].hex()

    try:
        der_sig = raw_rs_to_der(raw_sig)
        public_key.verify(
            der_sig,
            block_data,
            ec.ECDSA(hashes.SHA256()),
        )
        return BlockResult(
            block_idx  = block_idx,
            data_len   = len(block_data),
            r_hex      = r_hex,
            s_hex      = s_hex,
            sha256_hex = sha256_digest.hex(),
            passed     = True,
            error      = "",
        )
    except InvalidSignature:
        return BlockResult(
            block_idx  = block_idx,
            data_len   = len(block_data),
            r_hex      = r_hex,
            s_hex      = s_hex,
            sha256_hex = sha256_digest.hex(),
            passed     = False,
            error      = "InvalidSignature – R/S do not match SHA-256(block_data) "
                         "with the given public key",
        )
    except Exception as exc:
        return BlockResult(
            block_idx  = block_idx,
            data_len   = len(block_data),
            r_hex      = r_hex,
            s_hex      = s_hex,
            sha256_hex = sha256_digest.hex(),
            passed     = False,
            error      = f"{type(exc).__name__}: {exc}",
        )


# ─────────────────────────────────────────────────────────────────────────────
# Full image verification
# ─────────────────────────────────────────────────────────────────────────────
def verify_image(
    image_path: str,
    public_key: "ec.EllipticCurvePublicKey",
    block_size: int = DEFAULT_BLOCK_SIZE,
    sign_size:  int = DEFAULT_SIGN_SIZE,
) -> ImageResult:
    """Parse and verify all signed blocks in a NOR OTA image.

    The sign_to_img path writes each block (at most block_size bytes) followed
    immediately by its sign_size signature slot.  Images smaller than one full
    block produce a single partial stride:

        [image_data (< block_size)][sig_slot (sign_size)]

    Parsing rules:
      - Full block strides:     file_size is a multiple of (block_size + sign_size)
      - Last partial block:     file_size % stride  >  sign_size
      - Anything else:          not a valid signed NOR image
    """
    stride = block_size + sign_size

    if not os.path.isfile(image_path):
        return ImageResult(
            image_path    = image_path,
            total_blocks  = 0,
            passed_blocks = 0,
            failed_blocks = 0,
            block_results = [],
            error         = f"File not found: {image_path}",
        )

    file_size = os.path.getsize(image_path)
    if file_size == 0:
        return ImageResult(
            image_path    = image_path,
            total_blocks  = 0,
            passed_blocks = 0,
            failed_blocks = 0,
            block_results = [],
            error         = "Image file is empty (0 bytes). "
                            "Did the KMS ON build complete successfully?",
        )

    remainder    = file_size % stride
    full_strides = file_size // stride

    if remainder == 0:
        block_sizes = [block_size] * full_strides
    elif remainder > sign_size:
        partial_data_size = remainder - sign_size
        block_sizes = [block_size] * full_strides + [partial_data_size]
    else:
        return ImageResult(
            image_path    = image_path,
            total_blocks  = 0,
            passed_blocks = 0,
            failed_blocks = 0,
            block_results = [],
            error         = (
                f"File size {file_size} B has an invalid trailing region "
                f"({remainder} B ≤ sign_slot size {sign_size} B) — "
                "not a valid signed NOR image, or block/sign-size parameters are wrong."
            ),
        )

    block_results = []
    with open(image_path, "rb") as fh:
        for idx, bsz in enumerate(block_sizes):
            block_data = fh.read(bsz)
            sig_slot   = fh.read(sign_size)
            raw_sig    = sig_slot[:SIG_RAW_BYTES]
            block_results.append(verify_block(idx, block_data, raw_sig, public_key))

    passed = sum(1 for r in block_results if r.passed)
    failed = len(block_results) - passed

    return ImageResult(
        image_path    = image_path,
        total_blocks  = len(block_results),
        passed_blocks = passed,
        failed_blocks = failed,
        block_results = block_results,
        error         = "",
    )


# ─────────────────────────────────────────────────────────────────────────────
# Discovery helpers
# ─────────────────────────────────────────────────────────────────────────────
def find_signed_images(directory: str) -> List[str]:
    """Return all *_signed.img files in a directory (non-recursive)."""
    d = Path(directory)
    if not d.is_dir():
        return []
    return sorted(str(p) for p in d.glob("*_signed.img"))


# ─────────────────────────────────────────────────────────────────────────────
# Output / reporting
# ─────────────────────────────────────────────────────────────────────────────
def _use_color() -> bool:
    return sys.stdout.isatty()


def _colored(text: str, code: str) -> str:
    return f"\033[{code}m{text}\033[0m" if _use_color() else text


def _status(passed: bool) -> str:
    return _colored("PASS", "92") if passed else _colored("FAIL", "91")


def print_image_result(result: ImageResult, verbose: bool = False) -> None:
    name = os.path.basename(result.image_path)
    sep  = "─" * 72
    print(f"\n{sep}")
    print(f"  Image : {name}")
    print(f"  Path  : {result.image_path}")

    if result.error:
        print(f"  Status: {_colored('WARN', '93')}  ← {result.error}")
        print(sep)
        return

    print(f"  Blocks: {result.total_blocks} total  |  "
          f"{result.passed_blocks} passed  |  "
          f"{result.failed_blocks} failed")
    print(f"  Result: {_status(result.failed_blocks == 0)}")

    if verbose or result.failed_blocks > 0:
        print()
        for br in result.block_results:
            print(f"    Block [{br.block_idx:>4}]  {_status(br.passed)}  "
                  f"data={br.data_len // 1024} KiB  "
                  f"sha256={br.sha256_hex[:16]}…  "
                  f"R={br.r_hex[:12]}…  S={br.s_hex[:12]}…")
            if not br.passed:
                print(f"              ERROR: {br.error}")
    print(sep)


def print_summary(image_results: List[ImageResult]) -> None:
    print("\n" + "═" * 72)
    print("  KMS NOR IMAGE SIGNATURE VERIFICATION — SUMMARY")
    print("═" * 72)
    total   = len(image_results)
    passed  = sum(1 for r in image_results if r.error == "" and r.failed_blocks == 0)
    failed  = sum(1 for r in image_results if r.error != "" or r.failed_blocks > 0)

    tb = sum(r.total_blocks  for r in image_results)
    pb = sum(r.passed_blocks for r in image_results)
    fb = sum(r.failed_blocks for r in image_results)

    print(f"  Images : {total} total  |  {passed} all-passed  |  {failed} with failures")
    print(f"  Blocks : {tb} total  |  {pb} passed  |  {fb} failed")

    overall_ok = (failed == 0 and total > 0)
    print(f"\n  Overall: {_status(overall_ok)}")
    print("═" * 72 + "\n")


# ─────────────────────────────────────────────────────────────────────────────
# CLI
# ─────────────────────────────────────────────────────────────────────────────
def build_arg_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(
        prog        = "test_kms_nor_image_signature.py",
        description = "Verify ECDSA-P256 signatures on KMS-ON OTA-signed NOR-flash images.",
        formatter_class = argparse.RawDescriptionHelpFormatter,
        epilog = (
            "Key selection (choose one):\n"
            "  --kms-fetch-pubkey          Fetch actual OTA signing key from KMS ECUPKI\n"
            "                              (recommended; requires KMS build environment)\n"
            "  --pubkey <pem>              Use a PEM file (must match ota_container_sign\n"
            "                              key ID, e.g. 6506198 for ppj_fvg4)\n\n"
            "NOTE: Keyimage PEM files (e.g. 6502244_*_PUB.pem) are for a different\n"
            "      key ID and will always produce InvalidSignature.\n\n"
            "Examples:\n"
            "  python3 test_kms_nor_image_signature.py --kms-fetch-pubkey\n"
            "  python3 test_kms_nor_image_signature.py --kms-fetch-pubkey --verbose\n"
            "  python3 test_kms_nor_image_signature.py --pubkey /path/to/6506198_OTA_PUB.pem\n"
            "  python3 test_kms_nor_image_signature.py --image SBL_signed.img "
            "--kms-fetch-pubkey\n"
        ),
    )
    src = p.add_mutually_exclusive_group()
    src.add_argument(
        "--image", "-i",
        metavar = "IMG",
        help    = "Path to a single *_signed.img file to verify.",
    )
    src.add_argument(
        "--dir", "-d",
        metavar = "DIR",
        default = os.getenv("KMS_NOR_IMG_DIR", DEFAULT_IMG_DIR),
        help    = "Directory containing *_signed.img files.",
    )
    key_src = p.add_mutually_exclusive_group()
    key_src.add_argument(
        "--kms-fetch-pubkey",
        action  = "store_true",
        default = False,
        help    = "Fetch the OTA signing public key live from KMS ECUPKI "
                  "(use_case=PATITION_OTA_SIGN_KEY → ota_container_sign). "
                  "Requires KMS libraries and smartcard/HSM access.",
    )
    key_src.add_argument(
        "--pubkey", "-k",
        metavar = "PEM",
        default = os.getenv("KMS_NOR_PUBKEY", DEFAULT_PUBKEY_PATH),
        help    = "Path to EC public key PEM.  "
                  "Must correspond to the ota_container_sign key ID.  "
                  "Default is the keyimage key (6502244) which is WRONG for "
                  "OTA NOR chunk signing — use --kms-fetch-pubkey instead.",
    )
    p.add_argument(
        "--block-size",
        type    = int,
        default = int(os.getenv("KMS_NOR_BLOCK_SIZE", DEFAULT_BLOCK_SIZE)),
        metavar = "BYTES",
        help    = f"Data block size per signing unit (default {DEFAULT_BLOCK_SIZE} = 2 MiB).",
    )
    p.add_argument(
        "--sign-size",
        type    = int,
        default = int(os.getenv("KMS_NOR_SIGN_SIZE", DEFAULT_SIGN_SIZE)),
        metavar = "BYTES",
        help    = f"Signature slot size per block (default {DEFAULT_SIGN_SIZE}).",
    )
    p.add_argument(
        "--verbose", "-v",
        action  = "store_true",
        help    = "Print per-block details for every image, not only failures.",
    )
    return p


# ─────────────────────────────────────────────────────────────────────────────
# Entry point
# ─────────────────────────────────────────────────────────────────────────────
def main(argv=None) -> int:
    parser = build_arg_parser()
    args   = parser.parse_args(argv)

    print("=" * 72)
    print("  KMS ON — NOR IMAGE ECDSA-P256 SIGNATURE VERIFICATION TEST")
    print("=" * 72)

    if not _CRYPTO_AVAILABLE:
        print("\n[ERROR] Python 'cryptography' package not installed.")
        print("        Install with:  pip3 install cryptography\n")
        return 1

    # ── Load / fetch public key ───────────────────────────────────────────────
    print()
    if args.kms_fetch_pubkey:
        print("  Key source : KMS ECUPKI (live fetch — ota_container_sign)")
        try:
            public_key = fetch_ota_pubkey_from_kms()
        except Exception as exc:
            print(f"\n  [ERROR] Failed to fetch public key from KMS:\n  {exc}\n")
            return 1
    else:
        pubkey_path = os.path.realpath(args.pubkey)
        print(f"  Key source : PEM file")
        print(f"  Key path   : {pubkey_path}")

        # Warn explicitly if the user is using a keyimage key
        basename = os.path.basename(pubkey_path)
        if "keyimage" in pubkey_path.lower() or basename.startswith("6502244"):
            print()
            print(f"  {_colored('WARNING', '93')}: '{basename}' appears to be a keyimage key "
                  f"(ID 6502244).")
            print("           The OTA NOR chunk signing key is ota_container_sign "
                  "(ID 6506198).")
            print("           These are DIFFERENT keys — verification will fail.")
            print("           Use --kms-fetch-pubkey to get the correct key from KMS.")
            print()

        try:
            public_key = load_ec_public_key(pubkey_path)
        except Exception as exc:
            print(f"\n  [ERROR] Failed to load public key: {exc}\n")
            return 1

    curve_name = type(public_key.curve).__name__
    fp         = pubkey_fingerprint(public_key)
    print(f"  Key info   : {curve_name} ({public_key.key_size} bits)  "
          f"fingerprint={fp}")
    print(f"  Block size : {args.block_size:,} bytes  "
          f"({args.block_size // 1024 // 1024} MiB)")
    print(f"  Sign slot  : {args.sign_size} bytes  "
          f"(raw sig = first {SIG_RAW_BYTES} bytes)")
    print()

    # ── Collect images ────────────────────────────────────────────────────────
    if args.image:
        images = [args.image]
    else:
        images = find_signed_images(args.dir)
        if not images:
            print(f"  [WARN] No *_signed.img files found in:\n"
                  f"         {args.dir}\n")
            return 2

    print(f"  Found {len(images)} image(s) to verify.\n")

    # ── Verify ────────────────────────────────────────────────────────────────
    all_results: List[ImageResult] = []
    for img_path in images:
        print(f"  Verifying: {os.path.basename(img_path)} ...", end=" ", flush=True)
        result = verify_image(
            image_path  = img_path,
            public_key  = public_key,
            block_size  = args.block_size,
            sign_size   = args.sign_size,
        )
        all_results.append(result)
        if result.error:
            print(f"SKIP  ({result.error})")
        elif result.failed_blocks == 0:
            print(f"OK    ({result.total_blocks} block(s) verified)")
        else:
            print(f"FAIL  ({result.failed_blocks}/{result.total_blocks} block(s) failed)")

    # ── Detail output ─────────────────────────────────────────────────────────
    any_failure = any(r.error or r.failed_blocks > 0 for r in all_results)
    if args.verbose or any_failure:
        for result in all_results:
            print_image_result(result, verbose=args.verbose)

    # ── If all failed with wrong-key scenario, print actionable hint ──────────
    if any_failure and not args.kms_fetch_pubkey:
        all_invalid_sig = all(
            not r.error
            and r.failed_blocks > 0
            and all("InvalidSignature" in br.error for br in r.block_results)
            for r in all_results
            if not r.error
        )
        if all_invalid_sig:
            print(_colored(
                "\n  HINT: All blocks failed with InvalidSignature.\n"
                "        This typically means the public key does not correspond\n"
                "        to the ota_container_sign key used during signing.\n"
                "        Re-run with --kms-fetch-pubkey to use the correct key:\n\n"
                f"          python3 {os.path.basename(sys.argv[0])} "
                "--kms-fetch-pubkey" + (f" --dir {args.dir}" if not args.image else
                f" --image {args.image}") + "\n",
                "93",
            ))

    # ── Summary ───────────────────────────────────────────────────────────────
    print_summary(all_results)
    return 0 if not any_failure else 1


if __name__ == "__main__":
    sys.exit(main())

───────────────────────────────
Signature verification test for KMS-ON OTA-signed NOR-flash images.

Background
──────────
When PART_BUILD_WITH_KMS_KEYS=y, each NOR image block is signed via the KMS
ECUPKI client (key use case: ota_container_sign, e.g. key ID 6506198 for
ppj_fvg4).  The signing path is:

    sha256_hash = SHA-256(block_data)               # 32 bytes
    raw_sig     = ECUPKI_sign(sha256_hash, "ECDSA") # 64 bytes raw R‖S

The output image layout is (repeated for every block):
    ┌─────────────────────────────────────────┐
    │  block_data   (NOR_IMG_SPLIT_SIZE bytes) │  default: 2 097 152 B (2 MiB)
    ├─────────────────────────────────────────┤
    │  sig_slot     (NOR_SIGN_SIZE bytes)      │  default: 2 048 B
    │  ├── R_bytes  [0:32]                    │
    │  ├── S_bytes  [32:64]                   │
    │  └── zero-pad [64:NOR_SIGN_SIZE]        │
    └─────────────────────────────────────────┘

Signed image location (after a successful KMS build):
    <build_out>/target/product/img_packages/ota_signed_img/<name>_signed.img

Verification uses the EC public key at:
    system/security/keyimage/platform/keys/ecc/6502244_RBA2FVG4_1_COMMON1_CN_PUB.pem

Usage
─────
  # Verify all _signed.img files in the default output folder
  python3 test_kms_nor_image_signature.py

  # Verify a single image
  python3 test_kms_nor_image_signature.py --image /path/to/MCU_signed.img

  # Verify all images in a custom directory
  python3 test_kms_nor_image_signature.py --dir /path/to/ota_signed_img/

  # Override block / signature-slot sizes
  python3 test_kms_nor_image_signature.py --block-size 2097152 --sign-size 2048

Environment overrides (optional)
─────────────────────────────────
  KMS_NOR_IMG_DIR    override the default ota_signed_img directory
  KMS_NOR_PUBKEY     override the EC public key PEM path
  KMS_NOR_BLOCK_SIZE override block size in bytes  (default 2097152)
  KMS_NOR_SIGN_SIZE  override signature slot size in bytes  (default 2048)
"""

import argparse
import hashlib
import os
import sys
from pathlib import Path
from typing import List, NamedTuple, Tuple

# ─────────────────────────────────────────────────────────────────────────────
# Optional dependency check
# ─────────────────────────────────────────────────────────────────────────────
try:
    from cryptography.hazmat.primitives import hashes, serialization
    from cryptography.hazmat.primitives.asymmetric import ec
    from cryptography.hazmat.primitives.asymmetric.utils import encode_dss_signature
    from cryptography.exceptions import InvalidSignature
    _CRYPTO_AVAILABLE = True
except ImportError:
    _CRYPTO_AVAILABLE = False

# ─────────────────────────────────────────────────────────────────────────────
# Default paths and parameters
# ─────────────────────────────────────────────────────────────────────────────
_THIS_DIR    = Path(__file__).resolve().parent
_REPO_ROOT   = _THIS_DIR.parents[4]  # …/mpu/prj.mpu_qnx

DEFAULT_PUBKEY_PATH = str(
    _THIS_DIR / ".." / ".." / ".." / "keyimage" / "platform" / "keys" / "ecc"
    / "6502244_RBA2FVG4_1_COMMON1_CN_PUB.pem"
)
DEFAULT_IMG_DIR = str(
    _REPO_ROOT / "chipcode" / "j6b_sdk" / "out" / "debug-qnx-64"
    / "target" / "product" / "img_packages" / "ota_signed_img"
)

# NOR image signing parameters (from part_env.json)
DEFAULT_BLOCK_SIZE = 2 * 1024 * 1024   # 2 097 152 bytes
DEFAULT_SIGN_SIZE  = 2048               # bytes per signature slot

# Signature occupies the first 64 bytes of each sig_slot (32-byte R + 32-byte S)
SIG_RAW_BYTES = 64

# ─────────────────────────────────────────────────────────────────────────────
# Result container
# ─────────────────────────────────────────────────────────────────────────────
class BlockResult(NamedTuple):
    block_idx:  int
    data_len:   int
    r_hex:      str
    s_hex:      str
    sha256_hex: str
    passed:     bool
    error:      str   # empty string when passed


class ImageResult(NamedTuple):
    image_path:     str
    total_blocks:   int
    passed_blocks:  int
    failed_blocks:  int
    block_results:  List[BlockResult]
    error:          str   # set when the image itself could not be parsed


# ─────────────────────────────────────────────────────────────────────────────
# Public key loader
# ─────────────────────────────────────────────────────────────────────────────
def load_ec_public_key(pem_path: str):
    """Load an EC public key from a PEM file.

    Returns the loaded public key object (cryptography.hazmat.primitives.asymmetric.ec.EllipticCurvePublicKey).
    """
    if not _CRYPTO_AVAILABLE:
        raise RuntimeError(
            "The 'cryptography' Python package is required.\n"
            "Install it with:  pip3 install cryptography"
        )
    pem_path = os.path.realpath(pem_path)
    if not os.path.isfile(pem_path):
        raise FileNotFoundError(f"EC public key PEM not found: {pem_path}")
    with open(pem_path, "rb") as f:
        key = serialization.load_pem_public_key(f.read())
    if not isinstance(key, ec.EllipticCurvePublicKey):
        raise ValueError(f"Key at {pem_path} is not an EC public key.")
    return key


# ─────────────────────────────────────────────────────────────────────────────
# Signature conversion helper
# ─────────────────────────────────────────────────────────────────────────────
def raw_rs_to_der(raw_sig: bytes) -> bytes:
    """Convert a 64-byte raw R‖S ECDSA signature to ASN.1 DER format.

    The KMS ECUPKI client (escrypt_ecupki_client_generateSignature) returns
    raw R‖S bytes.  The Python cryptography library needs DER encoding for
    verify().
    """
    if len(raw_sig) < SIG_RAW_BYTES:
        raise ValueError(
            f"Raw signature too short: expected {SIG_RAW_BYTES} bytes, "
            f"got {len(raw_sig)}"
        )
    r = int.from_bytes(raw_sig[:32], "big")
    s = int.from_bytes(raw_sig[32:64], "big")
    return encode_dss_signature(r, s)


# ─────────────────────────────────────────────────────────────────────────────
# Per-block verification
# ─────────────────────────────────────────────────────────────────────────────
def verify_block(
    block_idx:  int,
    block_data: bytes,
    raw_sig:    bytes,
    public_key,
) -> BlockResult:
    """Verify the ECDSA-P256 signature of one NOR-flash image block.

    The signing path computed SHA-256(block_data) and signed the digest directly
    via ECUPKI.  Verifying with ECDSA(SHA256()) on the original block_data is
    equivalent: the library hashes the data internally before verifying.
    """
    sha256_digest = hashlib.sha256(block_data).digest()
    r_hex = raw_sig[:32].hex()
    s_hex = raw_sig[32:64].hex()

    try:
        der_sig = raw_rs_to_der(raw_sig)
        public_key.verify(
            der_sig,
            block_data,
            ec.ECDSA(hashes.SHA256()),
        )
        return BlockResult(
            block_idx  = block_idx,
            data_len   = len(block_data),
            r_hex      = r_hex,
            s_hex      = s_hex,
            sha256_hex = sha256_digest.hex(),
            passed     = True,
            error      = "",
        )
    except InvalidSignature:
        return BlockResult(
            block_idx  = block_idx,
            data_len   = len(block_data),
            r_hex      = r_hex,
            s_hex      = s_hex,
            sha256_hex = sha256_digest.hex(),
            passed     = False,
            error      = "InvalidSignature – R/S do not match SHA-256(block_data) with the given public key",
        )
    except Exception as exc:
        return BlockResult(
            block_idx  = block_idx,
            data_len   = len(block_data),
            r_hex      = r_hex,
            s_hex      = s_hex,
            sha256_hex = sha256_digest.hex(),
            passed     = False,
            error      = f"{type(exc).__name__}: {exc}",
        )


# ─────────────────────────────────────────────────────────────────────────────
# Full image verification
# ─────────────────────────────────────────────────────────────────────────────
def verify_image(
    image_path: str,
    public_key,
    block_size: int = DEFAULT_BLOCK_SIZE,
    sign_size:  int = DEFAULT_SIGN_SIZE,
) -> ImageResult:
    """Parse and verify all signed blocks in a NOR OTA image.

    The sign_to_img path writes each block (at most block_size bytes) followed
    immediately by its sign_size signature slot.  Images smaller than one full
    block produce a single partial stride:

        [image_data (< block_size)][sig_slot (sign_size)]

    Parsing rules:
      - Full block strides:     file_size is a multiple of (block_size + sign_size)
      - Last partial block:     file_size % stride  >  sign_size
                                 → partial data = (file_size % stride) - sign_size
      - Anything else:          image is not a valid signed NOR image
    """
    stride = block_size + sign_size

    if not os.path.isfile(image_path):
        return ImageResult(
            image_path    = image_path,
            total_blocks  = 0,
            passed_blocks = 0,
            failed_blocks = 0,
            block_results = [],
            error         = f"File not found: {image_path}",
        )

    file_size = os.path.getsize(image_path)
    if file_size == 0:
        return ImageResult(
            image_path    = image_path,
            total_blocks  = 0,
            passed_blocks = 0,
            failed_blocks = 0,
            block_results = [],
            error         = "Image file is empty (0 bytes). "
                            "Did the KMS ON build complete successfully?",
        )

    # Determine block layout ---------------------------------------------------
    remainder    = file_size % stride
    full_strides = file_size // stride

    if remainder == 0:
        # All blocks are exactly block_size bytes
        block_sizes = [block_size] * full_strides
    elif remainder > sign_size:
        # N full blocks + one trailing partial block
        partial_data_size = remainder - sign_size
        block_sizes = [block_size] * full_strides + [partial_data_size]
    else:
        # remainder <= sign_size → there is no room for a valid sig slot
        return ImageResult(
            image_path    = image_path,
            total_blocks  = 0,
            passed_blocks = 0,
            failed_blocks = 0,
            block_results = [],
            error         = (
                f"File size {file_size} B has an invalid trailing region "
                f"({remainder} B < sign_slot size {sign_size} B) — "
                "not a valid signed NOR image, or block/sign-size parameters are wrong."
            ),
        )

    # Verify each block -------------------------------------------------------
    block_results = []
    with open(image_path, "rb") as fh:
        for idx, bsz in enumerate(block_sizes):
            block_data = fh.read(bsz)
            sig_slot   = fh.read(sign_size)
            raw_sig    = sig_slot[:SIG_RAW_BYTES]
            block_results.append(verify_block(idx, block_data, raw_sig, public_key))

    passed = sum(1 for r in block_results if r.passed)
    failed = len(block_results) - passed

    return ImageResult(
        image_path    = image_path,
        total_blocks  = len(block_results),
        passed_blocks = passed,
        failed_blocks = failed,
        block_results = block_results,
        error         = "",
    )


# ─────────────────────────────────────────────────────────────────────────────
# Discovery helpers
# ─────────────────────────────────────────────────────────────────────────────
def find_signed_images(directory: str) -> List[str]:
    """Return all *_signed.img files in a directory (non-recursive)."""
    d = Path(directory)
    if not d.is_dir():
        return []
    return sorted(str(p) for p in d.glob("*_signed.img"))


# ─────────────────────────────────────────────────────────────────────────────
# Output / reporting
# ─────────────────────────────────────────────────────────────────────────────
PASS = "\033[92mPASS\033[0m"
FAIL = "\033[91mFAIL\033[0m"
WARN = "\033[93mWARN\033[0m"


def _use_color() -> bool:
    return sys.stdout.isatty()


def _status(passed: bool) -> str:
    if not _use_color():
        return "PASS" if passed else "FAIL"
    return PASS if passed else FAIL


def print_image_result(result: ImageResult, verbose: bool = False) -> None:
    name = os.path.basename(result.image_path)
    sep  = "─" * 72

    print(f"\n{sep}")
    print(f"  Image : {name}")
    print(f"  Path  : {result.image_path}")

    if result.error:
        print(f"  Status: {'WARN' if _use_color() else 'WARN'}  ← {result.error}")
        print(sep)
        return

    overall = _status(result.failed_blocks == 0)
    print(f"  Blocks: {result.total_blocks} total  |  "
          f"{result.passed_blocks} passed  |  "
          f"{result.failed_blocks} failed")
    print(f"  Result: {overall}")

    if verbose or result.failed_blocks > 0:
        print()
        for br in result.block_results:
            status = _status(br.passed)
            print(f"    Block [{br.block_idx:>4}]  {status}  "
                  f"data={br.data_len // 1024} KiB  "
                  f"sha256={br.sha256_hex[:16]}…  "
                  f"R={br.r_hex[:12]}…  S={br.s_hex[:12]}…")
            if not br.passed:
                print(f"              ERROR: {br.error}")
    print(sep)


def print_summary(image_results: List[ImageResult]) -> None:
    print("\n" + "═" * 72)
    print("  KMS NOR IMAGE SIGNATURE VERIFICATION — SUMMARY")
    print("═" * 72)
    total_images  = len(image_results)
    passed_images = sum(1 for r in image_results if r.error == "" and r.failed_blocks == 0)
    failed_images = sum(1 for r in image_results if r.error != "" or r.failed_blocks > 0)
    warn_images   = sum(1 for r in image_results if r.error != "")

    print(f"  Images  : {total_images} total  |  "
          f"{passed_images} all-blocks-passed  |  "
          f"{failed_images} with failures/warnings")
    total_blocks  = sum(r.total_blocks  for r in image_results)
    passed_blocks = sum(r.passed_blocks for r in image_results)
    failed_blocks = sum(r.failed_blocks for r in image_results)
    print(f"  Blocks  : {total_blocks} total  |  "
          f"{passed_blocks} passed  |  "
          f"{failed_blocks} failed")

    overall_ok = (failed_images == 0 and total_images > 0)
    overall    = _status(overall_ok)
    print(f"\n  Overall : {overall}")
    print("═" * 72 + "\n")


# ─────────────────────────────────────────────────────────────────────────────
# CLI
# ─────────────────────────────────────────────────────────────────────────────
def build_arg_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(
        prog        = "test_kms_nor_image_signature.py",
        description = "Verify ECDSA-P256 signatures on KMS-ON OTA-signed NOR-flash images.",
        formatter_class = argparse.RawDescriptionHelpFormatter,
        epilog = (
            "Examples:\n"
            "  python3 test_kms_nor_image_signature.py\n"
            "  python3 test_kms_nor_image_signature.py --image MCU_signed.img\n"
            "  python3 test_kms_nor_image_signature.py --dir /path/to/ota_signed_img\n"
            "  python3 test_kms_nor_image_signature.py --verbose\n"
        ),
    )
    src = p.add_mutually_exclusive_group()
    src.add_argument(
        "--image", "-i",
        metavar = "IMG",
        help    = "Path to a single *_signed.img file to verify.",
    )
    src.add_argument(
        "--dir", "-d",
        metavar = "DIR",
        default = os.getenv("KMS_NOR_IMG_DIR", DEFAULT_IMG_DIR),
        help    = "Directory containing *_signed.img files "
                  "(default: build output ota_signed_img folder, "
                  "or $KMS_NOR_IMG_DIR).",
    )
    p.add_argument(
        "--pubkey", "-k",
        metavar = "PEM",
        default = os.getenv("KMS_NOR_PUBKEY", DEFAULT_PUBKEY_PATH),
        help    = "Path to EC public key PEM "
                  "(default: 6502244_RBA2FVG4_1_COMMON1_CN_PUB.pem, "
                  "or $KMS_NOR_PUBKEY).",
    )
    p.add_argument(
        "--block-size",
        type    = int,
        default = int(os.getenv("KMS_NOR_BLOCK_SIZE", DEFAULT_BLOCK_SIZE)),
        metavar = "BYTES",
        help    = f"Data block size per signing unit (default {DEFAULT_BLOCK_SIZE} = 2 MiB).",
    )
    p.add_argument(
        "--sign-size",
        type    = int,
        default = int(os.getenv("KMS_NOR_SIGN_SIZE", DEFAULT_SIGN_SIZE)),
        metavar = "BYTES",
        help    = f"Signature slot size per block (default {DEFAULT_SIGN_SIZE}).",
    )
    p.add_argument(
        "--verbose", "-v",
        action  = "store_true",
        help    = "Print per-block details for every image, not only failures.",
    )
    return p


# ─────────────────────────────────────────────────────────────────────────────
# Entry point
# ─────────────────────────────────────────────────────────────────────────────
def main(argv=None) -> int:
    parser = build_arg_parser()
    args   = parser.parse_args(argv)

    print("=" * 72)
    print("  KMS ON — NOR IMAGE ECDSA-P256 SIGNATURE VERIFICATION TEST")
    print("=" * 72)

    # ── Dependency check ─────────────────────────────────────────────────────
    if not _CRYPTO_AVAILABLE:
        print("\n[ERROR] Python 'cryptography' package not installed.")
        print("        Install with:  pip3 install cryptography\n")
        return 1

    # ── Load public key ───────────────────────────────────────────────────────
    pubkey_path = os.path.realpath(args.pubkey)
    print(f"\n  Public key : {pubkey_path}")
    print(f"  Block size : {args.block_size:,} bytes ({args.block_size // 1024 // 1024} MiB)")
    print(f"  Sign slot  : {args.sign_size} bytes  (raw sig = first {SIG_RAW_BYTES} bytes)")
    print()

    try:
        public_key = load_ec_public_key(pubkey_path)
        curve_name = type(public_key.curve).__name__
        print(f"  Key loaded : {curve_name}  "
              f"(key size {public_key.key_size} bits)")
    except Exception as exc:
        print(f"  [ERROR] Failed to load public key: {exc}")
        return 1

    # ── Collect images to verify ──────────────────────────────────────────────
    if args.image:
        images = [args.image]
    else:
        images = find_signed_images(args.dir)
        if not images:
            print(f"\n  [WARN] No *_signed.img files found in:\n"
                  f"         {args.dir}\n"
                  f"\n  Make sure the KMS ON build completed successfully and the\n"
                  f"  ota_signed_img directory is populated.  You can also pass\n"
                  f"  a specific image with --image <path>.\n")
            return 2

    print(f"\n  Found {len(images)} image(s) to verify.\n")

    # ── Verify each image ─────────────────────────────────────────────────────
    all_results: List[ImageResult] = []
    for img_path in images:
        print(f"  Verifying: {os.path.basename(img_path)} ...", end=" ", flush=True)
        result = verify_image(
            image_path  = img_path,
            public_key  = public_key,
            block_size  = args.block_size,
            sign_size   = args.sign_size,
        )
        all_results.append(result)

        if result.error:
            print(f"SKIP  ({result.error})")
        elif result.failed_blocks == 0:
            print(f"OK    ({result.total_blocks} block(s) verified)")
        else:
            print(f"FAIL  ({result.failed_blocks}/{result.total_blocks} block(s) failed)")

    # ── Detailed output ───────────────────────────────────────────────────────
    any_failure = any(r.error or r.failed_blocks > 0 for r in all_results)
    if args.verbose or any_failure:
        for result in all_results:
            print_image_result(result, verbose=args.verbose)

    # ── Summary ───────────────────────────────────────────────────────────────
    print_summary(all_results)

    # ── Exit code: 0 = all passed, 1 = failures, 2 = no images ───────────────
    return 0 if not any_failure else 1


if __name__ == "__main__":
    sys.exit(main())
