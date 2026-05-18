#!/usr/bin/env python3
"""KMS HCK Key Derivation Helper for HSM_FW/fpt/IVF pre-encryption.

Used by hbbin/build.sh when PART_BUILD_WITH_KMS_KEYS=y to derive the
16-byte AES-128 HCK root key from KMS PBDP and write it as a raw binary
file into a mktemp directory.  hb_pack.py reads it via
${HPACK_KEY_PATH}/keys/efusekey/efuse_hck.key and performs the same
internal CMAC-KDF chain as KMS OFF:

  HCK (16-byte AES-128) via use_case_id "hsm_fw_encrypt":
    -> [hsmfwencrypt_keyinfo] -> PBDP slot AES_FVG4_TESTING_1_HCK_V01,
       context HSM_GEN_ENCRYPTION_KEY
    -> hb_pack.py KDF: KMS HCK root -> hck4 (fpt/ivf MAC L2)
                       KMS HCK root -> hck6 (HSM_FW NOR header L2/L4)
    -> L0 zero-key variants (hck4_0/hck6_0) ALWAYS derived from all-zero
       root key -- unaffected, matching hardware zero-key (L0) path.

NOTE: hb_pack.py also reads efuse_hrk.key and derives hrk1-4 internally,
but hrk1-4 are NOT referenced in any hsm/fpt/ivf image key config.  A
32-byte zero dummy file is written by build.sh to satisfy the file read
without any security impact (the derived values are never used).

The HCK key is written ONLY to a mktemp directory (not project folders)
and is deleted by mk_kms_cleanup() immediately after hb_pack.py completes.

Usage:
  python3 kms_hck_derive.py <kms_script_dir> <key_use_case_id> <output_bin_file>

  kms_script_dir  : absolute path to system/security/kms/script/
  key_use_case_id : "hsm_fw_encrypt" -> 16-byte HCK root key (efuse_hck.key)
  output_bin_file : destination path inside a mktemp directory
"""

import sys
import os
import importlib


def main():
    if len(sys.argv) != 4:
        print("Usage: {} <kms_script_dir> <key_use_case_id> <output_bin_file>".format(
            sys.argv[0]))
        print("  key_use_case_id: e.g. 'hsm_fw_encrypt'")
        sys.exit(1)

    kms_script_dir = sys.argv[1]
    key_use_case_id = sys.argv[2]
    output_file = sys.argv[3]
    key_variant = None

    if kms_script_dir not in sys.path:
        sys.path.insert(0, kms_script_dir)
    kms_mod = importlib.import_module("kms_keyderive_mcu")
    do_key_deriving_kms = kms_mod.do_key_deriving_kms

    key_hex = do_key_deriving_kms(key_use_case_id, key_variant)
    key_bytes = bytes.fromhex(key_hex)

    out_dir = os.path.dirname(os.path.abspath(output_file))
    os.makedirs(out_dir, exist_ok=True)

    with open(output_file, 'wb') as f:
        f.write(key_bytes)

    print("[KMS] {}: {}-bit key derived and written to {}".format(
        key_use_case_id, len(key_bytes) * 8, output_file))


if __name__ == '__main__':
    main()
