#!/usr/bin/env python3
"""
KMS Signing and Image Package Verification
===========================================

Part 1 — KMS Library Signing Test  (requires smartcard + KMS)
  Signs a test payload with escrypt_sw_signing_client and cryptographically
  verifies the returned signature against avb_root_pub_key.pem.
  Proves: key_id 100044666 ↔ avb_root_pub_key.pem (b0ad1173…)

Part 2 — Image Package Verification  (public-key only, no KMS needed)
  Verifies every signed image in img_packages against the KMS RSA-4096 public key.
  Mirrors MPU_secureboot_validation_scripts/validate_acore_signature.py:
    Task A – PKCS#1 v1.5 padding  (sig^e mod n → 00 01 FF…FF 00 DER HASH)
    Task B – SHA-256 hash match   (DigestInfo hash == SHA-256 of data[0x200:])
    Task C – acore_cfg hash table (stored bl31/optee/uboot SHA-256 @ 0x21C)
    Task D – vbmeta AVB integrity + boot.img digest

Image layout (acore_cfg / bl31 / optee / uboot):
  0x000 – 0x1FF  RSA-4096 signature (512 bytes)
  0x200 – end    Signed data (header fields + image payload)

Usage:
  # Full test (KMS signing + image verification):
  python3 test_sw_signing_client_boot_sign.py

  # Point at specific img_packages folder:
  python3 test_sw_signing_client_boot_sign.py --img_dir /path/to/img_packages

  # Skip Part 1 (no smartcard needed — only verify pre-built images):
  python3 test_sw_signing_client_boot_sign.py --skip_kms_signing
"""

import argparse
import os
import sys
import hashlib
import struct
import binascii
from pathlib import Path

# ── Path setup ────────────────────────────────────────────────────────────────
_SCRIPT_DIR   = Path(__file__).resolve().parent          # utility/
_KMS_SCRIPT   = _SCRIPT_DIR.parent                       # kms/script/
_KMS_DIR      = _KMS_SCRIPT.parent                       # kms/
_SECURITY_DIR = _KMS_DIR.parent                          # security/
_PRJ_DIR      = _KMS_DIR.parents[2]                      # prj.mpu_qnx/

# KMS RSA-4096 public key (key_id 100044666 / sec_boot_sign).
# Modulus prefix: b0ad1173 — same bytes embedded in SPL as avb_root_pub[].
# Primary location: keyimage/platform/keys/rsa/RSA_4096_pub_for_kms.pem
# Fallback legacy name: kms/keys/platform/avb_root_pub_key.pem
def _find_kms_pubkey() -> str:
    candidates = [
        _SECURITY_DIR / "keyimage" / "platform" / "keys" / "rsa" / "RSA_4096_pub_for_kms.pem",
        _KMS_DIR / "keys" / "platform" / "avb_root_pub_key.pem",
    ]
    for p in candidates:
        if p.is_file():
            return str(p)
    # Return first candidate path for a meaningful error message
    return str(candidates[0])

KMS_PUBKEY_PEM = _find_kms_pubkey()

# Common build-output locations searched when --img_dir is not given.
# All candidates are scoped to prj.mpu_qnx/ (never goes above the project root).
_IMG_PACKAGES_CANDIDATES = [
    _PRJ_DIR / "chipcode" / "j6b_sdk" / "out"
    / "debug-qnx-64" / "target" / "product" / "img_packages",
    _PRJ_DIR / "out" / "debug-qnx-64"
    / "target" / "product" / "img_packages",
]

# ── Image layout constants ─────────────────────────────────────────────────────
SIG_OFFSET   = 0x000   # RSA-4096 signature (512 bytes)
SIG_LEN      = 512
DATA_OFFSET  = 0x200   # signed region start  (= after signature)
# acore_cfg.img hash table: 3 × SHA-256 values back-to-back at 0x21C
# layout: 0x200 + 7 uint32 fields (0x1C) = 0x21C
HASH_TBL_OFF = 0x21C
SHA256_LEN   = 32
RSA_E        = 65537
SHA256_DER   = bytes.fromhex("3031300d060960864801650304020105000420")

sys.path.insert(0, str(_KMS_SCRIPT))


# ─────────────────────────────────────────────────────────────────────────────
# RSA / PKCS#1 helpers
# ─────────────────────────────────────────────────────────────────────────────

def load_rsa_pubkey(pem_path: str):
    """Return (n, e, key_len_bytes) from a PEM RSA public key."""
    from cryptography.hazmat.primitives.serialization import load_pem_public_key
    with open(pem_path, "rb") as f:
        key = load_pem_public_key(f.read())
    nums = key.public_numbers()
    k = (nums.n.bit_length() + 7) // 8
    return nums.n, nums.e, k


def rsa_recover_em(sig_bytes: bytes, n: int, e: int, k: int) -> bytes:
    """Perform sig^e mod n and return the k-byte EM block."""
    return pow(int.from_bytes(sig_bytes, "big"), e, n).to_bytes(k, "big")


def pkcs1v15_parse(em: bytes):
    """
    Parse PKCS#1 v1.5 EM block.
    Returns (ok, padding_len, embedded_sha256_hash, errors[]).
    embedded_sha256_hash is None on any structural failure.
    """
    errors = []
    if em[0] != 0x00:
        errors.append(f"em[0]=0x{em[0]:02x}, expected 0x00")
    if em[1] != 0x01:
        errors.append(f"em[1]=0x{em[1]:02x}, expected 0x01 (block type)")
    i = 2
    while i < len(em) and em[i] == 0xFF:
        i += 1
    padding_len = i - 2
    if padding_len == 0:
        errors.append("No 0xFF padding bytes found")
    if padding_len < 8:
        errors.append(f"Padding too short: {padding_len} bytes (need ≥ 8)")
    if i >= len(em):
        errors.append("No 0x00 separator byte found")
        return False, padding_len, None, errors
    if em[i] != 0x00:
        errors.append(f"Expected 0x00 separator, got 0x{em[i]:02x}")
    if errors:
        return False, padding_len, None, errors
    digest_info = em[i + 1:]
    if not digest_info.startswith(SHA256_DER):
        errors.append(
            f"Unknown DigestInfo prefix: {digest_info[:19].hex()}\n"
            f"     expected (SHA-256):   {SHA256_DER.hex()}"
        )
        return False, padding_len, None, errors
    embedded_hash = digest_info[len(SHA256_DER): len(SHA256_DER) + SHA256_LEN]
    if len(embedded_hash) != SHA256_LEN:
        errors.append("Truncated SHA-256 hash in DigestInfo")
        return False, padding_len, None, errors
    return True, padding_len, embedded_hash, []


# ─────────────────────────────────────────────────────────────────────────────
# Image verification
# ─────────────────────────────────────────────────────────────────────────────

def _hdr(title: str):
    print(f"\n  {'─'*60}")
    print(f"  {title}")
    print(f"  {'─'*60}")


def _result(label: str, ok: bool, detail: str = ""):
    mark = "✅  PASS" if ok else "❌  FAIL"
    print(f"\n  {label}: {mark}")
    if detail:
        for line in detail.splitlines():
            print(f"    {line}")


def verify_image_pkcs1(img_path: str, n: int, e: int, k: int,
                       img_label: str) -> bool:
    """
    Verify one image (bl31 / optee / uboot / acore_cfg):
      - Extract 512-byte signature at offset 0x000
      - Compute SHA-256 of data[0x200:]
      - Recover EM via sig^e mod n
      - Check PKCS#1 v1.5 structure
      - Compare embedded hash against computed hash
    Returns True only if ALL checks pass.
    """
    _hdr(f"{img_label}  —  RSA PKCS#1 v1.5 Verification")

    if not os.path.isfile(img_path):
        print(f"  [SKIP] File not found: {img_path}")
        return None   # None = skipped, not failed

    with open(img_path, "rb") as f:
        img = f.read()

    img_size = len(img)
    print(f"  File          : {img_path}")
    print(f"  Size          : {img_size} bytes  (0x{img_size:X})")

    if img_size < SIG_LEN or img_size <= DATA_OFFSET:
        print(f"  [ERROR] File too small for expected layout")
        _result(img_label, False, "File too small")
        return False

    sig         = img[SIG_OFFSET: SIG_OFFSET + SIG_LEN]
    data_region = img[DATA_OFFSET:]
    computed    = hashlib.sha256(data_region).digest()

    print(f"  Sig (first 8B): {sig[:8].hex()}")
    print(f"  Data range    : 0x{DATA_OFFSET:X} → end  ({len(data_region)} bytes)")
    print(f"  SHA-256       : {computed.hex()}")

    em = rsa_recover_em(sig, n, e, k)
    print(f"  EM (first 8B) : {em[:8].hex()}")

    ok, pad_len, embedded, errors = pkcs1v15_parse(em)

    # ── Padding structure report ──────────────────────────────────────────
    print()
    print("  PKCS#1 v1.5 structure:")
    print(f"    em[0]       = 0x{em[0]:02x}  (expect 0x00)")
    print(f"    em[1]       = 0x{em[1]:02x}  (expect 0x01)")
    print(f"    0xFF count  = {pad_len}")
    if embedded:
        print(f"    AlgoID      = SHA-256 (DER matched)")
        print(f"    Embedded h  = {embedded.hex()}")

    if not ok:
        print()
        print("  Errors:")
        for err in errors:
            print(f"    • {err}")
        if em[0] != 0x00:
            print()
            print("  *** em[0] ≠ 0x00 means the 512 bytes stored at offset 0x000")
            print("  *** of this image were NOT produced by RSA with the KMS key.")
            print("  *** Most likely cause: image is from SDK chipcode build (SDK test")
            print("  *** key), NOT from the KMS signing pipeline.  Re-run the KMS ON")
            print("  *** build and copy img_packages output here.")
        _result(img_label, False, "PKCS#1 v1.5 padding invalid")
        return False

    # ── Hash comparison ───────────────────────────────────────────────────
    hash_ok = (embedded == computed)
    if hash_ok:
        print(f"    Hash match  = ✓  ({embedded.hex()})")
    else:
        print(f"    Hash MISMATCH!")
        print(f"    embedded  : {embedded.hex()}")
        print(f"    computed  : {computed.hex()}")
        print()
        print("  This means the signature covers DIFFERENT data than what is")
        print("  currently in the file.  Check whether the correct img_packages")
        print("  images were used (bl31/optee/uboot must match what acore_cfg")
        print("  was signed with).")

    _result(img_label, hash_ok,
            f"sig@0x{SIG_OFFSET:03X}  data@0x{DATA_OFFSET:03X}→end  alg:SHA-256  key:avb_root_pub")
    return hash_ok


def verify_acore_hash_table(acore_path: str,
                             bl31_path: str,
                             optee_path: str,
                             uboot_path: str) -> bool:
    """
    Task C: verify the three 32-byte SHA-256 values stored in acore_cfg.img
    at offsets 0x21C / 0x23C / 0x25C match SHA-256 of the full sub-image files.
    """
    _hdr("acore_cfg.img  —  Hash Table Verification  (bl31 / optee / uboot)")
    print(f"  Hash table base: 0x{HASH_TBL_OFF:04X}  (3 × {SHA256_LEN} bytes)")

    if not os.path.isfile(acore_path):
        print(f"  [SKIP] acore_cfg.img not found: {acore_path}")
        return None

    with open(acore_path, "rb") as f:
        acore = f.read()

    all_ok = True
    sub_images = [
        ("bl31.img",  bl31_path,  HASH_TBL_OFF + 0 * SHA256_LEN),
        ("optee.img", optee_path, HASH_TBL_OFF + 1 * SHA256_LEN),
        ("uboot.img", uboot_path, HASH_TBL_OFF + 2 * SHA256_LEN),
    ]

    for name, path, off in sub_images:
        print()
        print(f"  {name}")
        print(f"    Stored hash offset: 0x{off:04X}–0x{off+SHA256_LEN:04X} in acore_cfg.img")

        if off + SHA256_LEN > len(acore):
            print(f"    [ERROR] acore_cfg.img too small")
            all_ok = False
            continue

        stored = acore[off: off + SHA256_LEN]

        if not os.path.isfile(path):
            print(f"    [SKIP] {name} not found: {path}")
            continue

        with open(path, "rb") as f:
            computed = hashlib.sha256(f.read()).digest()

        match = (stored == computed)
        mark  = "✅" if match else "❌"
        print(f"    Stored   hash : {stored.hex()}")
        print(f"    Computed hash : {computed.hex()}")
        print(f"    Result        : {mark}  {'MATCH' if match else 'MISMATCH'}")
        if not match:
            all_ok = False

    _result("acore_cfg  Hash Table", all_ok,
            f"stored SHA-256 @ 0x{HASH_TBL_OFF:04X} vs SHA-256 of full sub-image files")
    return all_ok


def verify_vbmeta(vbmeta_path: str, boot_img_path: str) -> bool:
    """
    Task D: AVB native integrity check for vbmeta.img.
      1. SHA-256(AVB header[0:256] + aux_block) == stored hash in auth block
      2. SHA-256(salt + boot.img) == stored partition digest in vbmeta
    """
    _hdr("vbmeta.img  —  AVB Native Integrity Verification")

    if not os.path.isfile(vbmeta_path):
        print(f"  [SKIP] vbmeta.img not found: {vbmeta_path}")
        return None

    with open(vbmeta_path, "rb") as f:
        vb = f.read()

    if vb[:4] != b"AVB0":
        print(f"  [ERROR] Not an AVB image (magic = {vb[:4]})")
        return False

    HDR = 256
    auth_size = struct.unpack(">Q", vb[12:20])[0]
    aux_size  = struct.unpack(">Q", vb[20:28])[0]
    hash_off  = struct.unpack(">Q", vb[32:40])[0]
    hash_size = struct.unpack(">Q", vb[40:48])[0]
    AUX_START = HDR + auth_size

    print(f"  Auth block : 0x{HDR:X}–0x{HDR+auth_size:X} ({auth_size} B)")
    print(f"  Aux  block : 0x{AUX_START:X}–0x{AUX_START+aux_size:X} ({aux_size} B)")

    # Step 1: hash of (header + aux block)
    signed_data   = vb[:HDR] + vb[AUX_START: AUX_START + aux_size]
    comp_hash     = hashlib.sha256(signed_data).digest()
    abs_hash_off  = HDR + hash_off
    stored_hash   = vb[abs_hash_off: abs_hash_off + hash_size]

    h1_ok = (comp_hash == stored_hash)
    print(f"\n  AVB header+aux hash:")
    print(f"    Stored   : {stored_hash.hex()}")
    print(f"    Computed : {comp_hash.hex()}")
    print(f"    Result   : {'✅ MATCH' if h1_ok else '❌ MISMATCH'}")

    if not h1_ok:
        _result("vbmeta  AVB Integrity", False, "Header+aux hash mismatch")
        return False

    # Step 2: boot.img partition digest
    d = AUX_START
    part_name_len = struct.unpack(">I", vb[d+56:d+60])[0]
    salt_len      = struct.unpack(">I", vb[d+60:d+64])[0]
    digest_len    = struct.unpack(">I", vb[d+64:d+68])[0]
    hash_algo_raw = vb[d+24:d+56].rstrip(b"\x00").decode("ascii", errors="replace")
    image_size    = struct.unpack(">Q", vb[d+16:d+24])[0]
    var_start     = d + 132
    part_name     = vb[var_start: var_start+part_name_len].decode("ascii", "replace")
    salt          = vb[var_start+part_name_len: var_start+part_name_len+salt_len]
    stored_digest = vb[var_start+part_name_len+salt_len:
                       var_start+part_name_len+salt_len+digest_len]

    print(f"\n  Partition digest:")
    print(f"    Partition : {part_name}")
    print(f"    Algorithm : {hash_algo_raw}")
    print(f"    Salt      : {salt.hex()}")

    if not os.path.isfile(boot_img_path):
        print(f"    [SKIP] boot.img not found: {boot_img_path}")
        _result("vbmeta  AVB Integrity", h1_ok, "(boot.img missing — step 2 skipped)")
        return h1_ok

    with open(boot_img_path, "rb") as f:
        boot_data = f.read(image_size)

    fn = hashlib.sha256 if "sha256" in hash_algo_raw.lower() else hashlib.sha512
    comp_digest = fn(salt + boot_data).digest()
    d2_ok = (comp_digest == stored_digest)
    print(f"    Stored    : {stored_digest.hex()}")
    print(f"    Computed  : {comp_digest.hex()}")
    print(f"    Result    : {'✅ MATCH' if d2_ok else '❌ MISMATCH'}")

    overall = h1_ok and d2_ok
    _result("vbmeta  AVB Integrity", overall,
            "Header+aux hash ✓  |  boot.img partition digest " + ("✓" if d2_ok else "✗"))
    return overall


# ─────────────────────────────────────────────────────────────────────────────
# Part 1 — KMS signing test
# ─────────────────────────────────────────────────────────────────────────────

TEST_PAYLOAD = b"Test payload for SW signing client"


def part1_kms_signing_test(n: int, e: int, k: int) -> bool:
    """
    Sign TEST_PAYLOAD with KMS (sec_boot_sign key) then cryptographically
    verify the returned signature against avb_root_pub_key.pem.
    """
    from kms_sign_mcu import get_signature_by_swsigningclient, SigKey_use_case_id

    print("\n" + "═"*70)
    print("PART 1 — KMS LIBRARY SIGNING TEST")
    print("  Verifies: get_signature_by_swsigningclient() produces a valid")
    print("  PKCS#1 v1.5 signature under key_id 100044666 ↔ avb_root_pub_key.pem")
    print("═"*70)

    digest = hashlib.sha256(TEST_PAYLOAD).digest()
    print(f"\n  Payload    : {TEST_PAYLOAD}")
    print(f"  SHA-256    : {digest.hex()}")

    try:
        print("\n  [INFO] Calling get_signature_by_swsigningclient() …")
        sig = get_signature_by_swsigningclient(
            data=digest,
            key_use_case_id=SigKey_use_case_id.SECURE_BOOT_SIGN_KEY,
            hash_algo="SHA2_256",
            padding_algo="PKCS_V1_5",
        )
        print(f"  [OK]  Signature returned: {len(sig)} bytes")
        print(f"        First 16B: {sig[:16].hex()}")
        print(f"        Last  16B: {sig[-16:].hex()}")
    except Exception as exc:
        print(f"\n  [ERROR] KMS signing failed: {exc}")
        import traceback; traceback.print_exc()
        _result("Part 1  KMS Signing Test", False, str(exc))
        return False

    em = rsa_recover_em(sig, n, e, k)
    ok, pad_len, embedded, errors = pkcs1v15_parse(em)

    print(f"\n  Recovered EM (first 8B): {em[:8].hex()}")

    if not ok:
        print("  Errors:")
        for err in errors:
            print(f"    • {err}")
        _result("Part 1  KMS Signing Test", False,
                "PKCS#1 v1.5 structure invalid — key mismatch?")
        return False

    hash_ok = (embedded == digest)
    print(f"  Padding length : {pad_len} bytes of 0xFF  ✓")
    print(f"  DigestInfo algo: SHA-256 (DER matched)  ✓")
    print(f"  Embedded hash  : {embedded.hex()}")
    print(f"  Expected hash  : {digest.hex()}")
    print(f"  Hash match     : {'✓' if hash_ok else '✗ MISMATCH'}")

    _result("Part 1  KMS Signing Test", hash_ok,
            "KMS key_id 100044666 ↔ avb_root_pub_key.pem  |  PKCS#1 v1.5 verified")
    return hash_ok


# ─────────────────────────────────────────────────────────────────────────────
# Part 2 — Image package verification
# ─────────────────────────────────────────────────────────────────────────────

def find_img_packages(override: str = None) -> Path:
    """Return path to img_packages directory or None if not found."""
    if override:
        p = Path(override)
        if p.is_dir():
            return p
        print(f"  [WARN] --img_dir not found: {p}")
        return None
    for candidate in _IMG_PACKAGES_CANDIDATES:
        if candidate.is_dir():
            return candidate
    return None


def part2_image_verification(img_dir: Path, n: int, e: int, k: int) -> bool:
    """
    Verify all images in img_dir against the KMS RSA-4096 public key.
    Returns True only if every present image passes all checks.
    """
    print("\n" + "═"*70)
    print("PART 2 — IMAGE PACKAGE VERIFICATION")
    print(f"  img_packages : {img_dir}")
    print(f"  Public key   : {KMS_PUBKEY_PEM}")
    print(f"  Modulus      : {n.to_bytes((n.bit_length()+7)//8, 'big')[:8].hex()}…")
    print("═"*70)

    def p(name): return str(img_dir / name)

    results = {}

    # ── Task A+B: PKCS#1 v1.5 + hash for each signed image ──────────────
    for label, fname in [("acore_cfg.img", "acore_cfg.img"),
                         ("bl31.img",      "bl31.img"),
                         ("optee.img",     "optee.img"),
                         ("uboot.img",     "uboot.img")]:
        r = verify_image_pkcs1(p(fname), n, e, k, label)
        if r is not None:
            results[label] = r

    # ── Task C: hash table in acore_cfg.img ──────────────────────────────
    r = verify_acore_hash_table(p("acore_cfg.img"),
                                p("bl31.img"), p("optee.img"), p("uboot.img"))
    if r is not None:
        results["acore_cfg  Hash Table"] = r

    # ── Task D: vbmeta AVB integrity ─────────────────────────────────────
    r = verify_vbmeta(p("vbmeta.img"), p("boot.img"))
    if r is not None:
        results["vbmeta  AVB Integrity"] = r

    # ── Summary ───────────────────────────────────────────────────────────
    print("\n" + "═"*70)
    print("PART 2 — SUMMARY")
    print("═"*70)
    all_pass = all(results.values())
    for label, ok in results.items():
        mark = "✅ PASS" if ok else "❌ FAIL"
        print(f"  {label:<45} {mark}")

    if not results:
        print("  (no image files found — run KMS ON build first)")
        print(f"  Expected images in: {img_dir}")

    print("═"*70)
    overall_mark = "✅  ALL PASS" if all_pass else "❌  ONE OR MORE FAILED"
    print(f"  OVERALL: {overall_mark}")
    print("═"*70)
    return all_pass


# ─────────────────────────────────────────────────────────────────────────────
# Main
# ─────────────────────────────────────────────────────────────────────────────

def parse_args():
    ap = argparse.ArgumentParser(
        description="KMS signing test + img_packages verification",
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    ap.add_argument(
        "--img_dir", default=None,
        help="Path to img_packages directory (auto-detected if omitted)",
    )
    ap.add_argument(
        "--skip_kms_signing", action="store_true",
        help="Skip Part 1 (no smartcard needed — only run Part 2 image verification)",
    )
    return ap.parse_args()


def main():
    args = parse_args()

    print("\n" + "★"*70)
    print("  KMS Secure Boot — Signing + Image Package Verification")
    print("★"*70)
    print(f"\n  Public key PEM : {KMS_PUBKEY_PEM}")

    # Load RSA public key (needed for both parts)
    try:
        n, e, k = load_rsa_pubkey(KMS_PUBKEY_PEM)
        print(f"  Key size       : {k*8} bits ({k} bytes)")
        print(f"  Modulus        : {n.to_bytes(k,'big')[:8].hex()}…")
    except Exception as exc:
        print(f"\n[ERROR] Cannot load public key: {exc}")
        sys.exit(1)

    results_p1 = None
    results_p2 = None

    # ── Part 1 ───────────────────────────────────────────────────────────
    if not args.skip_kms_signing:
        results_p1 = part1_kms_signing_test(n, e, k)
    else:
        print("\n[INFO] Part 1 (KMS signing test) skipped by --skip_kms_signing")

    # ── Part 2 ───────────────────────────────────────────────────────────
    img_dir = find_img_packages(args.img_dir)
    if img_dir:
        results_p2 = part2_image_verification(img_dir, n, e, k)
    else:
        print("\n[WARN] img_packages directory not found.")
        print("       Use --img_dir to specify the path, or run the KMS ON build first.")
        print("       Searched:")
        for c in _IMG_PACKAGES_CANDIDATES:
            print(f"         {c}")

    # ── Exit code ─────────────────────────────────────────────────────────
    ok = (results_p1 is not False) and (results_p2 is not False)
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()

TEST_PAYLOAD = b"Test payload for SW signing client"
