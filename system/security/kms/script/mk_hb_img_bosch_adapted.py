#!/usr/bin/env python3
# -*- coding: utf-8 -*-
#
#   mk_hb_img.py --- Description
#
#   Copyright (C) 2021, Schspa, all rights reserved.
#
#   This program is free software; you can redistribute it and/or modify
#   it under the terms of the GNU General Public License as published by
#   the Free Software Foundation; either version 2 of the License, or
#   (at your option) any later version.
#
#   This program is distributed in the hope that it will be useful,
#   but WITHOUT ANY WARRANTY; without even the implied warranty of
#   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#   GNU General Public License for more details.
#
#   You should have received a copy of the GNU General Public License
#   along with this program.  If not, see <http://www.gnu.org/licenses/>.
#
import os
from struct import unpack, pack
import OpenSSL
from OpenSSL import crypto
import warnings
from kms_sign_mcu import get_signature_by_swsigningclient, SigKey_use_case_id
import hashlib
import sys
## Debug prints removed; use logger if needed

warnings.filterwarnings("ignore", category=DeprecationWarning)

RSA4096_PUB_KEY_LEN = 550
RSA4096_PEM_PUB_KEY_LEN = 800
RSA2048_PUB_KEY_LEN = 294

def calculate_sha256(file_path):
    # Hash the entire signed image from byte 0 - matches KMS OFF (mk_hb_img.py)
    # and matches SPL hb_auth_post_hash() which also hashes from byte 0.
    sha256_hash = hashlib.sha256()
    with open(file_path, "rb") as f:
        for byte_block in iter(lambda: f.read(4096), b""):
            sha256_hash.update(byte_block)
    hex_hash = sha256_hash.hexdigest()
    return bytes.fromhex(hex_hash)

class HbBaseImage(object):
    RSA_SIGN_SIZE = 256
    SHA_256_SIZE = 32
    HB_MAGIC = 0x544f4248  # HBOT little endian
    HB_HEAD_SIZE = 576
    HB_HEAD_SIZE_V4 = 4096
    HB_PADDING_SIZE = 3224

    count = 0
    hb_image_graph_fmt = """
    +---------------------------+
    +     Header Signature      + 256B
    +---------------------------+ ----> 0x100 256
    +     Image Signature       + 256B
    +---------------------------+ ----> 0x200 512
    +       Image Header        + 64B
    +---------------------------+ ----> 0x240 576
    +                           +
    +          Image            +
    +                           +
    +---------------------------+ ----> 0x{image_end:x} ({image_end:d})
"""


    hb_image_graph_fmt_v2 = """
    +---------------------------+
    +       PK Signature        + 256B
    +---------------------------+ ----> 0x100 256
    +        Signature          + 256B
    +---------------------------+ ----> 0x200 512
    +       Image Header        + 64B
    +---------------------------+ ----> 0x240 576
    +        Public Key         + 296B
    +---------------------------+ ----> 0x368 872
    +                           +
    +          Image            +
    +                           +
    +---------------------------+ ----> 0x{image_end:x} ({image_end:d})
"""

    hb_image_graph_fmt_v3 = """
    +---------------------------+ ----> 0
    +        Signature          + 512B
    +---------------------------+ ----> 0x200 512
    +       Image Header        + 64B
    +---------------------------+ ----> 0x240 576
    +                           +
    +          Image            +
    +                           +
    +---------------------------+ ----> 0x{image_end:x} ({image_end:d})
"""

    hb_image_graph_fmt_v4 = """
    +---------------------------+ ----> 0
    +        Signature          + 512B
    +---------------------------+ ----> 0x200 512
    +       Image Header        + 3584B
    +---------------------------+ ----> 0x1000 4096
    +                           +
    +          Image            +
    +                           +
    +---------------------------+ ----> 0x{image_end:x} ({image_end:d})
"""

    @staticmethod
    def to_graph(image_file):
        with open(image_file, "rb") as f:
            out_file = f.read()
            params = unpack('<IIIIIII%ds' % (HBIMG_V3.HB_RESERVE_SIZE),
                            out_file[HbBaseImage.RSA_SIGN_SIZE *
                                     2:HbBaseImage.HB_HEAD_SIZE])
            if params[0] != HbBaseImage.HB_MAGIC:
                return "Not a supported image"
            if params[4] >= 1 :
                return HbBaseImage.hb_image_graph_fmt_v3.format(
                    image_end = len(out_file))
            else:
                return HbBaseImage.hb_image_graph_fmt.format(
                    image_end = len(out_file))

class HBIMG(HbBaseImage):
    """Hobot image representation"""
    HB_RESERVE_SIZE = (HbBaseImage.HB_HEAD_SIZE -
                       (2 * HbBaseImage.RSA_SIGN_SIZE) - (4 * 4))
    def __init__(self, raw_img, key_file, version = 0,
                 image_load_addr = 0x80000000):
        """Init FDT object with version and boot values"""
        self.header = {'signature_h': bytes(HbBaseImage.RSA_SIGN_SIZE),
                       'signature_i': bytes(HbBaseImage.RSA_SIGN_SIZE),
                       'magic': self.HB_MAGIC,
                       'image_load_addr': image_load_addr,
                       'image_len': 0,
                       'antirollback_version': version,
                       'reserved': bytes(self.HB_RESERVE_SIZE)}
        self.rawimg = raw_img
        print(self.rawimg)
        image_len = os.path.getsize(self.rawimg)
        self.header['image_len'] = image_len + (32 - (image_len % 32))
        self.key_file = key_file
        with open(self.key_file, "r") as f:
            key = f.read().encode('UTF-8')
            # pkey = crypto.load_privatekey(crypto.FILETYPE_PEM, key)
            self.pkey = pkey
            pass

        with open(self.rawimg, "rb") as f:
            self.blob_file = f.read()
            sign = OpenSSL.crypto.sign(self.pkey,
                                       self.blob_file + self.pad_blob,
                                       "sha256")
            self.header['signature_i'] = sign
            pass

    def to_img(self):
        """Export to Image format"""
        blob_header_sign = pack('<%dsIIII%ds' % (self.RSA_SIGN_SIZE,
                                                 self.HB_RESERVE_SIZE),
                           self.header['signature_i'],
                           self.header['magic'],
                           self.header['image_load_addr'],
                           self.header['image_len'],
                           self.header['antirollback_version'],
                           self.header['reserved'])

        sign = OpenSSL.crypto.sign(self.pkey, blob_header_sign, "sha256")
        self.header['signature_h'] = sign

        blob_header = pack('<%ds%dsIIII%ds' % (self.RSA_SIGN_SIZE,
                                               self.RSA_SIGN_SIZE,
                                               self.HB_RESERVE_SIZE),
                           self.header['signature_h'],
                           self.header['signature_i'],
                           self.header['magic'],
                           self.header['image_load_addr'],
                           self.header['image_len'],
                           self.header['antirollback_version'],
                           self.header['reserved'])

        return blob_header + self.blob_file + self.pad_blob

    def __str__ (self):
        return 'HBIMG(load_addr= 0x%08x, antirollback_version=%d)' \
                % (self.header['image_load_addr'],
                   self.header['antirollback_version'])

class HBIMG_V2(HbBaseImage):
    """Hobot image representation"""

    HB_RESERVE_SIZE = (HbBaseImage.HB_HEAD_SIZE - 
                       (2 * HbBaseImage.RSA_SIGN_SIZE) - (7 * 4))

    def __init__(self, raw_img, key_file, version = 0,
                 image_load_addr = 0x80000000, pks_filename = None, 
                 sign_type = 1, spl_av_ver = 0):
        """Init FDT object with version and boot values"""
        self.header = {'signature_h': bytes(self.RSA_SIGN_SIZE),
                       'signature_i': bytes(self.RSA_SIGN_SIZE),
                       'magic': self.HB_MAGIC,
                       'image_load_addr': image_load_addr,
                       'image_len': 0,
                       'antirollback_version': version,
                       'fmt_ver' : 3, # for image format version
                       'spl_antirollback_ver' : spl_av_ver,
                       'sign_type' : sign_type, # PK signature verify type, 1. spl key, 2. fuse hash
                       'reserved': bytes(self.HB_RESERVE_SIZE)}

        with open(pks_filename, "rb") as f:
            self.header['signature_h'] = f.read()
            pass

        self.key_file = key_file
        with open(self.key_file, "r") as f:
            key = f.read().encode('UTF-8')
            pkey = crypto.load_privatekey(crypto.FILETYPE_PEM, key)
            self.pkey = pkey
            pass

        self.pks_blob = crypto.dump_publickey(crypto.FILETYPE_ASN1, self.pkey)
        if len(self.pks_blob) != 294:
            raise BaseException("public key length not supported\n")

        # Align to 8 bypte
        self.pks_pad = bytes(2)

        self.rawimg = raw_img
        image_len = os.path.getsize(self.rawimg)
        image_len = image_len + len(self.pks_blob) + 2;
        self.pad_blob = bytes(32 - (image_len % 32))
        self.header['image_len'] = image_len + (32 - (image_len % 32));

    def to_img(self):
        """Export to Image format"""
        blob_header_sign = pack('<IIIIIII%ds' % (self.HB_RESERVE_SIZE),
                           self.header['magic'],
                           self.header['image_load_addr'],
                           self.header['image_len'],
                           self.header['antirollback_version'],
                           self.header['fmt_ver'],
                           self.header['spl_antirollback_ver'],
                           self.header['sign_type'],
                           self.header['reserved'])

        with open(self.rawimg, "rb") as f:
            self.blob_file = f.read()
            sign = OpenSSL.crypto.sign(self.pkey, 
                                       blob_header_sign + self.pks_blob +
                                       self.pks_pad + self.blob_file +
                                       self.pad_blob, "sha256")
            self.header['signature_i'] = sign
            pass

        pks_pad = b'\xff' + b'\x00';
        return self.header['signature_h'] + self.header['signature_i'] \
                    + blob_header_sign + self.pks_blob + pks_pad \
                    + self.blob_file + self.pad_blob

    def __str__ (self):
        return 'HBIMG_V2(load_addr= 0x%08x, antirollback_version=%d)' \
                % (self.header['image_load_addr'],
                   self.header['antirollback_version'])


class HBIMG_V3(HbBaseImage):
    """Hobot image representation"""

    HB_RESERVE_SIZE = (HbBaseImage.HB_HEAD_SIZE -
                       (2 * HbBaseImage.RSA_SIGN_SIZE) - (7 * 4))

    def __init__(self, raw_img, version = 0,
                 image_load_addr = 0x80000000,
                 sign_type=1, spl_av_ver=0, img_magic="HBOT", pincode=0, key_id=0):
        """Init FDT object with version and boot values"""
        self.header = {'signature_i': bytes(self.RSA_SIGN_SIZE),
                       'magic': self.HB_MAGIC,
                       'image_load_addr': image_load_addr,
                       'image_len': 0,
                       'antirollback_version': version,
                       'fmt_ver' : 3, # for image format version
                       'spl_antirollback_ver' : spl_av_ver,
                       'sign_type' : sign_type,
                       'reserved': bytes(self.HB_RESERVE_SIZE)}

        self.pincode = pincode
        self.key_id = key_id
        self.rawimg = raw_img
        image_len = os.path.getsize(self.rawimg)
        self.pad_blob = bytes(32 - (image_len % 32))
        self.header['image_len'] = image_len + (32 - (image_len % 32));

        # img_magic to ascaii
        ascii_values = 0
        for index, char in enumerate(img_magic):
            print("Index:", index, "Character:", char)
            ascii_values += (ord(char) & 0xff) << index*8
        self.header['magic'] = ascii_values

    def to_img(self):
        """Export to Image format"""
        blob_header_sign = pack('<IIIIIII%ds' % (self.HB_RESERVE_SIZE),
                                self.header['magic'],
                                self.header['image_load_addr'],
                                self.header['image_len'],
                                self.header['antirollback_version'],
                                self.header['fmt_ver'],
                                self.header['spl_antirollback_ver'],
                                self.header['sign_type'],
                                self.header['reserved'])
        print("[DEBUG] blob_header_sign length:", len(blob_header_sign))

        with open(self.rawimg, "rb") as f:
            self.blob_file = f.read()

        print("[DEBUG] PIN:", self.pincode)
        print("[DEBUG] key_id:", self.key_id)
        print("[DEBUG] Calling do_rsa_pss_hsm with:")
        print("  Data length:", len(blob_header_sign + self.blob_file + self.pad_blob))
        print("  Hash type: sha256")
        # Use KMS SW Signing Client for RSA PKCS#1 v1.5 (matches SPL verifier)
        data_to_sign = blob_header_sign + self.blob_file + self.pad_blob
        # Compute SHA-256 digest as required by KMS API
        digest = hashlib.sha256(data_to_sign).digest()
        # Use sec_boot_sign as use case for BL31
        sign = get_signature_by_swsigningclient(
            digest,
            SigKey_use_case_id.SECURE_BOOT_SIGN_KEY,
            hash_algo="SHA2_256",
            padding_algo="PKCS_V1_5"
        )
        self.header['signature_i'] = sign
        print("[DEBUG] Signature length:", len(sign))
        print("[DEBUG] BL31 signing complete. Proceeding to next image signing step.")

        # ── Post-signing diagnostics ──────────────────────────────────────────
        # These values allow manual off-board verification:
        #   python3 -c "from cryptography.hazmat.primitives.serialization import ..."
        #   or: openssl rsautl -verify -pubin -inkey avb_root_pub_key.pem -raw -in sig.bin
        print("[SIGN_DIAG] ── HBIMG_V3 signing summary ──")
        print(f"[SIGN_DIAG] data_to_sign length : {len(data_to_sign)} bytes")
        print(f"[SIGN_DIAG] SHA-256 digest      : {digest.hex()}")
        print(f"[SIGN_DIAG] signature length    : {len(sign)} bytes")
        print(f"[SIGN_DIAG] signature (first 16B): {sign[:16].hex()}")
        print(f"[SIGN_DIAG] signature (last  16B): {sign[-16:].hex()}")
        img_out = self.header['signature_i'] + blob_header_sign + \
            self.blob_file + self.pad_blob
        print(f"[SIGN_DIAG] image layout:")
        print(f"[SIGN_DIAG]   0x000–0x{len(self.header['signature_i'])-1:03X}  "
              f"signature ({len(self.header['signature_i'])} B)")
        print(f"[SIGN_DIAG]   0x{len(self.header['signature_i']):03X}–0x{len(self.header['signature_i'])+len(blob_header_sign)-1:03X}  "
              f"header ({len(blob_header_sign)} B)  ← signed data starts here")
        print(f"[SIGN_DIAG]   0x{len(self.header['signature_i'])+len(blob_header_sign):03X}–end  "
              f"image+pad ({len(self.blob_file)+len(self.pad_blob)} B)")
        print(f"[SIGN_DIAG]   total image size  : {len(img_out)} bytes (0x{len(img_out):X})")
        print(f"[SIGN_DIAG] Verifier must read: SHA-256(file[0x{len(self.header['signature_i']):03X}:]) == digest above")
        return img_out

    def __str__ (self):
        return 'HBIMG_V3(load_addr= 0x%08x, antirollback_version=%d)' % \
                (self.header['image_load_addr'],
                 self.header['antirollback_version'])

class HBIMG_V4_POST_HASH(HbBaseImage):
    """Hobot image representation"""

    HB_RESERVE_SIZE = (HbBaseImage.HB_HEAD_SIZE_V4 -
                       (2 * HbBaseImage.RSA_SIGN_SIZE) - (7 * 4) -
                       (HbBaseImage.SHA_256_SIZE * 3))

    def __init__(self, raw_img, version=0,
                 image_load_addr=0x80000000,
                 sign_type=1, spl_av_ver=0, img_magic="HBOT",
                 pincode=0, key_id=0,
                 bl31_post_img="bl31.img", 
                 optee_post_img="optee.img", 
                 uboot_post_img="uboot.img"):
        """Init FDT object with version and boot values"""
        self.header = {'signature_i': bytes(self.RSA_SIGN_SIZE),
                       'magic': self.HB_MAGIC,
                       'image_load_addr': image_load_addr,
                       'image_len': 0,
                       'antirollback_version': version,
                       'fmt_ver' : 4,  # for image format version
                       'spl_antirollback_ver' : spl_av_ver,
                       'sign_type' : sign_type,
                       'bl31_sha256_d' : bytes(HbBaseImage.SHA_256_SIZE),
                       'optee_sha256_d' : bytes(HbBaseImage.SHA_256_SIZE),
                       'uboot_sha256_d' : bytes(HbBaseImage.SHA_256_SIZE),
                       'reserved': bytes(self.HB_RESERVE_SIZE)}
        if os.path.exists(bl31_post_img) and os.path.exists(optee_post_img) \
                and os.path.exists(uboot_post_img):
            self.header['bl31_sha256_d'] = calculate_sha256(bl31_post_img)
            self.header['optee_sha256_d'] = calculate_sha256(optee_post_img)
            self.header['uboot_sha256_d'] = calculate_sha256(uboot_post_img)

        self.pincode = pincode
        self.key_id = key_id
        self.rawimg = raw_img
        image_len = os.path.getsize(self.rawimg)
        self.pad_blob = bytes(32 - (image_len % 32))
        self.header['image_len'] = image_len + (32 - (image_len % 32))

        # img_magic to ascaii
        ascii_values = 0
        for index, char in enumerate(img_magic):
            print("Index:", index, "Character:", char)
            ascii_values += (ord(char) & 0xff) << index*8
        self.header['magic'] = ascii_values

    def to_img(self):
        """Export to Image format"""
        blob_header_sign = pack('<IIIIIII%ds%ds%ds%ds' % 
                    (HbBaseImage.SHA_256_SIZE, HbBaseImage.SHA_256_SIZE,
                    HbBaseImage.SHA_256_SIZE, self.HB_RESERVE_SIZE),
                                self.header['magic'],
                                self.header['image_load_addr'],
                                self.header['image_len'],
                                self.header['antirollback_version'],
                                self.header['fmt_ver'],
                                self.header['spl_antirollback_ver'],
                                self.header['sign_type'],
                                self.header['bl31_sha256_d'],
                                self.header['optee_sha256_d'],
                                self.header['uboot_sha256_d'],
                                self.header['reserved'])
        print("[DEBUG] blob_header_sign length:", len(blob_header_sign))

        with open(self.rawimg, "rb") as f:
            self.blob_file = f.read()

        print("[DEBUG] PIN:", self.pincode)
        print("[DEBUG] key_id:", self.key_id)
        print("[DEBUG] Calling do_rsa_pss_hsm with:")
        print("  Data length:", len(blob_header_sign + self.blob_file + self.pad_blob))
        print("  Hash type: sha256")
        # Use KMS SW Signing Client for RSA PKCS#1 v1.5 (matches SPL verifier)
        data_to_sign = blob_header_sign + self.blob_file + self.pad_blob
        # Compute SHA-256 digest as required by KMS API
        digest = hashlib.sha256(data_to_sign).digest()
        sign = get_signature_by_swsigningclient(
            digest,
            SigKey_use_case_id.SECURE_BOOT_SIGN_KEY,
            hash_algo="SHA2_256",
            padding_algo="PKCS_V1_5"
        )
        self.header['signature_i'] = sign
        print("[DEBUG] Signature length:", len(sign))
        print("[DEBUG] ACFG signing complete.")

        # ── Post-signing diagnostics ──────────────────────────────────────────
        print("[SIGN_DIAG] ── HBIMG_V4_POST_HASH (acore_cfg) signing summary ──")
        print(f"[SIGN_DIAG] data_to_sign length : {len(data_to_sign)} bytes")
        print(f"[SIGN_DIAG] SHA-256 digest      : {digest.hex()}")
        print(f"[SIGN_DIAG] signature length    : {len(sign)} bytes")
        print(f"[SIGN_DIAG] signature (first 16B): {sign[:16].hex()}")
        print(f"[SIGN_DIAG] signature (last  16B): {sign[-16:].hex()}")
        img_out = self.header['signature_i'] + blob_header_sign + \
            self.blob_file + self.pad_blob
        print(f"[SIGN_DIAG] image layout:")
        print(f"[SIGN_DIAG]   0x000–0x{len(self.header['signature_i'])-1:03X}  "
              f"signature ({len(self.header['signature_i'])} B)")
        print(f"[SIGN_DIAG]   0x{len(self.header['signature_i']):03X}–0x{len(self.header['signature_i'])+len(blob_header_sign)-1:03X}  "
              f"header ({len(blob_header_sign)} B)  ← signed data starts here")
        print(f"[SIGN_DIAG]     0x{len(self.header['signature_i'])+28:03X}  bl31  SHA-256: "
              f"{self.header['bl31_sha256_d'].hex()}")
        print(f"[SIGN_DIAG]     0x{len(self.header['signature_i'])+60:03X}  optee SHA-256: "
              f"{self.header['optee_sha256_d'].hex()}")
        print(f"[SIGN_DIAG]     0x{len(self.header['signature_i'])+92:03X}  uboot SHA-256: "
              f"{self.header['uboot_sha256_d'].hex()}")
        print(f"[SIGN_DIAG]   0x{len(self.header['signature_i'])+len(blob_header_sign):04X}–end  "
              f"image+pad ({len(self.blob_file)+len(self.pad_blob)} B)")
        print(f"[SIGN_DIAG]   total image size  : {len(img_out)} bytes (0x{len(img_out):X})")
        print(f"[SIGN_DIAG] Verifier must read: SHA-256(file[0x{len(self.header['signature_i']):03X}:]) == digest above")
        return img_out

    def __str__(self):
        return 'HBIMG_V4(load_addr= 0x%08x, antirollback_version=%d)' % \
                (self.header['image_load_addr'],
                 self.header['antirollback_version'])


if __name__ == '__main__':
    import argparse
    parser = argparse.ArgumentParser(description='HB image generate')
    parser.add_argument('in_filename', help="input filename")
    parser.add_argument('out_filename', help="output filename", nargs='?')
    # parser.add_argument('key_filename', help="private keyfile", nargs='?')
    parser.add_argument('load_address', help="Image load address", nargs='?',
                        default=0x80000000, type=lambda x: int(x,16))
    parser.add_argument('rollback_version', help="Antirollback version",
                        nargs='?', default=0x0, type=lambda x: int(x,16))
    # parser.add_argument('pks_filename', help="publick key signature file",
    #                     default=None, nargs="?")
    parser.add_argument('sign_type', help="Sign type", default=1, nargs="?",
                        type=lambda x: int(x,16))
    parser.add_argument('spl_av_ver', 
                        help="Spl Antirollback version requirement",
                        default=0, nargs="?", type=lambda x: int(x,16))
    parser.add_argument('hbimg_ver', help="The version of hbimg", 
                        default=None, nargs="?")
    parser.add_argument('img_magic', help="",
                        default="HBOT", nargs="?")
    parser.add_argument('pincode', help="",
                        default=None, nargs="?")
    parser.add_argument('key_id', help="",
                        default=None, nargs="?")
    parser.add_argument('bl31_post_img', help="",
                        default="bl31.img", nargs="?")
    parser.add_argument('optee_post_img', help="",
                        default="optee.img", nargs="?")
    parser.add_argument('uboot_post_img', help="",
                        default="uboot.img", nargs="?")
    args = parser.parse_args()

    hbimg = None
    if args.out_filename is None:
        print(HBIMG_V3.to_graph(args.in_filename))
    elif args.hbimg_ver == "3":
        hbimg = HBIMG_V3(args.in_filename, 
                         args.rollback_version, args.load_address,
                          args.sign_type, args.spl_av_ver,
                         args.img_magic, args.pincode, args.key_id)
        pass
    elif args.hbimg_ver == "4":
        hbimg = HBIMG_V4_POST_HASH(args.in_filename,
                    args.rollback_version,
                    args.load_address,
                    args.sign_type,
                    args.spl_av_ver,
                    args.img_magic,
                    args.pincode,
                    args.key_id,
                    args.bl31_post_img,
                    args.optee_post_img,
                    args.uboot_post_img)
    else:
        parser.print_help()
        exit(-1)

    if hbimg is not None:
        print(hbimg)
    if args.out_filename is not None:
        with open(args.out_filename, 'wb') as outfile:
            outfile.write(hbimg.to_img())
