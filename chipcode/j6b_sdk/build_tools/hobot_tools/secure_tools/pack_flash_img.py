def debug_log(msg):
    print(f"[DEBUG] {msg}", file=sys.stderr)
#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import os
import sys
import json
import binascii
import struct
import hashlib
import subprocess

from fastecdsa.encoding.util import int_to_bytes

# from Crypto.Hash import CMAC
import secrets
import argparse
import logging

from parse_env import env_setup
from hb_sec import nor_img_sec

# KMS integration imports (only if KMS is enabled)
KMS_AVAILABLE = False
if os.getenv('PART_BUILD_WITH_KMS_KEYS', 'n').lower() == 'y':
    try:
        # Add KMS script path to Python path
        kms_script_path = os.path.join(os.getenv('SRC_BUILD_TOOLS_DIR', ''), '../system/security/kms/script')
        if os.path.exists(kms_script_path):
            sys.path.insert(0, kms_script_path)
        from kms_keyderive_mcu import do_key_deriving_kms
        KMS_AVAILABLE = True
    except ImportError as e:
        logging.warning("KMS module not available: %s", e)
g_env = env_setup()
g_sec_env = env_setup("ENV_SECURE_CONFIG_FILE")



def parse_number(string):
    """Parse a string as a number.

    This is just a short-hand for int(string, 0) suitable for use in the
    |type| parameter of |ArgumentParser|'s add_argument() function. An
    improvement to just using type=int is that this function supports
    numbers in other bases, e.g. "0x1234".

    Arguments:
      string: The string to parse.

    Returns:
      The parsed integer.

    Raises:
      ValueError: If the number could not be parsed.
    """
    return int(string, 0)


class HBImgError(Exception):
    """Application-specific errors.

    These errors represent issues for which a stack-trace should not be
    presented.

    Attributes:
      message: Error message.
    """

    def __init__(self, message):
        Exception.__init__(self, message)


def run_shell(cmdline):
    logging.info(' '.join(cmdline))
    done_proc = subprocess.run(
        cmdline, shell=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if done_proc.returncode != 0:
        logging.error(f"{' '.join(cmdline)} run failed")
        logging.info("\n" + done_proc.stdout.decode('utf-8'))
        raise ValueError(
            f"\"{' '.join(cmdline)}\" run failed, returncode \
                {done_proc.returncode}".replace('\t', '    ')
            .replace('  ', ''))
    logging.info("\n" + done_proc.stdout.decode('utf-8'))
    return done_proc


class IMAGE_IA(object):
    SIZE = 1024
    IA_FORMAT = ('<512s'       # header signature
                 '512s')       # code signature

    def __init__(self):
        self.imgsec = nor_img_sec()

    def to_img(self, header, code, key_file):
        if key_file:
            r, s = self.imgsec.sign(header, key_file)
            r_byte = int_to_bytes(r)
            s_byte = int_to_bytes(s)
            if len(r_byte) < 32:
                r_byte = b'\x00' * (32 - len(r_byte)) + r_byte
            if len(s_byte) < 32:
                s_byte = b'\x00' * (32 - len(s_byte)) + s_byte
            header_s = r_byte + s_byte

            r, s = self.imgsec.sign(code, key_file)
            r_byte = int_to_bytes(r)
            s_byte = int_to_bytes(s)
            if len(r_byte) < 32:
                r_byte = b'\x00' * (32 - len(r_byte)) + r_byte
            if len(s_byte) < 32:
                s_byte = b'\x00' * (32 - len(s_byte)) + s_byte
            code_s = r_byte + s_byte

        else:
            header_s = b'\x00' * 512
            code_s = b'\x00' * 512

        image = struct.pack(self.IA_FORMAT,
                            header_s,
                            code_s)
        return image


class IMAGE_HEADER(object):
    SIZE = 192

    def __init__(self, conf, antirollback_ver=0,
                 load_address=0, entry_address=0, crypt_mode=0,
                 header_key_file=None, key_type="SM4-GCM", key_variant=None) -> None:
        self.soc = g_sec_env["soc"]
        self.reserved = g_sec_env["format"][self.soc]["reserved"]
        self.header_format = g_sec_env["format"][self.soc]["header"]
        if conf["base_name"] in g_sec_env["tag"].keys():
            self.tag = g_sec_env["tag"][conf["base_name"]]
        else:
            self.tag = 0x0

        self.secret = secrets.token_bytes(16)    # 需要替换秘钥
        self.antirollback_ver = antirollback_ver
        self.code_offset = IMAGE_HEADER.SIZE
        if conf["base_name"] in g_sec_env["norimg_IA_white_list"]:
            self.code_offset += IMAGE_IA.SIZE

        self.ia_offset = IMAGE_HEADER.SIZE
        self.ia_size = IMAGE_IA.SIZE
        self.img_exec_addr = load_address
        self.code_entry_addr = entry_address
        self.crypt_mode = crypt_mode
        self.key_type = key_type
        magic_num = conf["magic"]
        self.magic = magic_num.encode('utf-8') if magic_num else b'\0'

        self.imgsec = nor_img_sec()

        # Check if KMS mode is enabled
        is_kms_enabled = os.getenv("PART_BUILD_WITH_KMS_KEYS", "n").lower() == "y"
        debug_log(f"[KMS CHECK] PART_BUILD_WITH_KMS_KEYS={os.getenv('PART_BUILD_WITH_KMS_KEYS', 'n')}, KMS_AVAILABLE={KMS_AVAILABLE}")
        if header_key_file is not None:
            self.encryption_status = None
            # fips variant = L0 (pre-provisioning) lifecycle: device KTK is all-zero.
            # Use the local zero key file regardless of KMS ON/OFF so the device
            # can decrypt the image with its zero eFuse KTK.
            # Only ohp variant uses the real KMS-derived KTK.
            is_fips_variant = (key_variant == "fips")
            if is_kms_enabled and not is_fips_variant:
                if KMS_AVAILABLE:
                    debug_log(f"[KMS ON] Using KMS for encryption: partition={conf['base_name']}, variant={key_variant}")
                    partition_to_kms_key = {
                        "sbl": "sbl_encrypt",
                        "sbl_r": "sbl_r_encrypt",
                        "spl": "spl_encrypt",
                        "mcu": "mcu_encrypt",
                        "mcuos": "mcu_encrypt",
                        "keyimage": "keyimg_encrypt",
                        "fpt": "fpt_encrypt",
                        "hsm": "hsm_fw_encrypt",
                        "ivf": "ivf_encrypt",
                        "keystorage": "keystore_encrypt",
                        # Uppercase variants
                        "SBL": "sbl_encrypt",
                        "SPL": "spl_encrypt",
                        "MCU": "mcu_encrypt",
                        "HSM_FW": "hsm_fw_encrypt",
                        "IVF": "ivf_encrypt",
                    }
                    kms_key_id = partition_to_kms_key.get(conf["base_name"])
                    if kms_key_id:
                        debug_log(f"[KMS] Deriving key for {conf['base_name']} with kms_key_id={kms_key_id}")
                        try:
                            self.header_key = do_key_deriving_kms(kms_key_id, key_variant)
                            debug_log(f"[KMS] Key derived for {conf['base_name']} (kms_key_id={kms_key_id}, variant={key_variant})")
                        except Exception as e:
                            debug_log(f"[KMS ERROR] Failed to derive key for {conf['base_name']}: {e}")
                            raise HBImgError(f"KMS key derivation failed for {conf['base_name']}: {e}")
                    else:
                        debug_log(f"[KMS ERROR] No KMS key mapping for partition: {conf['base_name']}")
                        raise HBImgError(f"No KMS key mapping for partition: {conf['base_name']}")
                else:
                    debug_log(f"[KMS ON] KMS Python module not available! Failing build.")
                    raise HBImgError("KMS mode enabled but KMS Python module not available. Check kms_keyderive_mcu import and environment.")
            else:
                # KMS OFF path, OR KMS ON + fips variant (L0 zero-key path).
                # fips = L0 lifecycle: device KTK is zero, so always use local zero key file.
                if is_kms_enabled and is_fips_variant:
                    debug_log(f"[KMS ON] fips/L0 variant: using zero local key (not KMS) for partition={conf['base_name']}")
                else:
                    debug_log(f"[KMS OFF] Using local key for partition: {conf['base_name']}")
                try:
                    with open(header_key_file, "r") as f:
                        self.header_key = f.read().strip()
                    debug_log(f"[KMS OFF/fips] Local key loaded from {header_key_file}")
                except Exception as e:
                    debug_log(f"[KMS ERROR] Failed to load local key from {header_key_file}: {e}")
                    raise HBImgError(f"Local key loading failed for {conf['base_name']}: {e}")
        # with open(part_key_file, "rb") as f:
        #     part_key = f.read()
        #     self.part_key = \
        #         serialization.load_pem_private_key(part_key, password=None)

    def encrypt_img(self, input_file,
                    file_len, algorithm,
                    key, iv=None, cmac_file=None) -> bytes:
        enc_data = self.imgsec.encrypt(input_file, file_len, algorithm,
                                       key, iv, cmac_file)
        return enc_data

    def decrypt_img(self, input_file,
                    file_len, algorithm,
                    key, iv=None, cmac_file=None) -> bytes:
        dec_data = self.imgsec.decrypt(input_file, file_len, algorithm,
                                       key, iv, cmac_file)
        return dec_data

    def to_img(self, img_name):
        with open(img_name, 'rb') as f:
            code = f.read()
        img_size = os.path.getsize(img_name)
        img_crc32 = binascii.crc32(code) & 0xFFFFFFFF

        # code encrypt
        if hasattr(self, 'header_key'):
            keylen = 16
            if str.lower(self.key_type) == "aes256" or \
                    str.lower(self.key_type) == "aes128":
                keylen = 32
            code_key = secrets.token_hex(keylen)
            code_iv = secrets.token_hex(12)
            code_file = img_name
            code_cmac_file = img_name + "_code_cmac"

            try:
                self.e_code = self.encrypt_img(code_file,
                                               len(code),
                                               self.key_type,
                                               code_key,
                                               code_iv,
                                               code_cmac_file)
                with open(code_cmac_file, "rb") as f:
                    code_gmac = f.read()
            finally:
                logging.info("encrpty code finish")
                if os.path.exists(code_cmac_file):
                    os.remove(code_cmac_file)

            with open(img_name, 'wb') as f:
                f.write(self.e_code)

            # code_dec = self.decrypt_img(code_file,
            #                            len(code),
            #                            "SM4-GCM",
            #                            code_key,
            #                            code_iv,
            #                            code_cmac_file)

            code_key = bytes.fromhex(code_key)
            code_iv = bytes.fromhex(code_iv)
        else:
            code_key = b'\0' * 16
            code_iv = b'\0' * 16
            code_gmac = b'\0' * 16

        format_array = [self.tag,
                        0,
                        self.antirollback_ver,
                        self.code_offset,
                        img_size,
                        self.img_exec_addr,
                        self.code_entry_addr,
                        img_crc32,
                        code_key,
                        code_iv,
                        code_gmac]

        if self.soc in ["j6p", "j6b"]:
            format_array += [self.code_offset + img_size,
                             0,
                             self.code_offset + img_size,
                             0,
                             self.code_offset + img_size,
                             0,
                             self.code_offset + img_size,
                             0]
        format_array += [b'\0' * self.reserved,
                         self.magic,
                         self.ia_offset,
                         self.ia_size,
                         self.crypt_mode]
        header_to_mode = struct.pack(self.header_format, *format_array)

        header_crc32 = binascii.crc32(header_to_mode) & 0xFFFFFFFF

        _header = struct.pack(f'<{struct.calcsize(self.header_format)}sI',
                              header_to_mode,
                              header_crc32)

        # header encrypt
        if hasattr(self, 'header_key'):
            header_key = self.header_key
            header_iv = secrets.token_hex(12)
            header_file = img_name + "_header"
            header_cmac_file = img_name + "_header_cmac"

            try:
                with open(header_file, "wb") as f:
                    f.write(_header)
                _header = self.encrypt_img(header_file,
                                           len(_header),
                                           self.key_type,
                                           header_key,
                                           header_iv,
                                           header_cmac_file)
                with open(header_cmac_file, "rb") as f:
                    header_cmac = f.read()
            finally:
                if os.path.exists(header_file):
                    os.remove(header_file)
                if os.path.exists(header_cmac_file):
                    os.remove(header_cmac_file)
            # _header_dec = self.decrypt_img(header_file + "_enc",
            #                            len(_header),
            #                            "SM4-GCM",
            #                            header_key,
            #                            header_iv,
            #                            header_cmac_file)
            header_iv = bytes.fromhex(header_iv)
        else:
            header_iv = b'\0' * 16
            header_cmac = b'\0' * 16

        header = \
            struct.pack(f'<{struct.calcsize(self.header_format) + 4}s16s16s',
                        _header,
                        header_iv,
                        header_cmac)
        return header


class IMAGE_SIGN(object):
    # Split img and add signatures at the end of each split img.
    def sign_to_img(self, key, img_name, img_split_size, sign_size):
        self.imgsg = nor_img_sec()

        with open(img_name, 'rb+') as f:
            data = b''

            while True:
                block_data = f.read(img_split_size)
                if not block_data:
                    break

                hashed_data = hashlib.sha256(block_data).digest()

                r, s = self.imgsg.sign_ota(hashed_data, key)
                r_byte = int_to_bytes(r)
                s_byte = int_to_bytes(s)
                if len(r_byte) < 32:
                    r_byte = b'\x00' * (32 - len(r_byte)) + r_byte
                if len(s_byte) < 32:
                    s_byte = b'\x00' * (32 - len(s_byte)) + s_byte
                sign = r_byte + s_byte

                sign += b'\0' * (sign_size - len(sign))
                block_data += sign
                data += block_data

            f.seek(0)
            f.write(data)
            f.close()


class HBImg(object):
    def __init__(self, part_conf_file):
        with open(part_conf_file, "r") as f:
            self.conf = json.load(f)
        self.align_size = g_env["erase_size"][self.conf["medium"]]

    def align_img(self, img_name, align_size=0):
        # align_img
        if align_size == 0:
            align_size = self.align_size
        image_size = os.path.getsize(img_name)

        padding_size = align_size - (image_size % align_size)

        if (padding_size != align_size):
            with open(img_name, 'ab') as f:
                f.write(b'\0' * padding_size)

    def add_header(self, img_name):
        if self.conf["base_name"] in g_env["nor_header_blacklist"]:
            return
        self.align_img(img_name, 16)
        image_size = os.path.getsize(img_name)

        max_part_size = image_size + IMAGE_HEADER.SIZE + IMAGE_IA.SIZE
        if self.conf["size"] < max_part_size:
            raise HBImgError('Partition size of {} is too small. '
                             'Needs to be at least {}'.format(
                                 self.conf["size"], max_part_size))

        if g_sec_env.get(self.conf["base_name"], None) and self.conf["secure"] \
                and self.conf.get("keys"):
            part_sec = g_sec_env[self.conf["base_name"]]
            key_variant = self.conf["keys"][0]  # e.g. "fips" or "ohp" or "sm4-gcm"
            key_type = part_sec[key_variant]
            header_key_file = part_sec["keys"][key_type]
            encrypt_type = g_sec_env["type"][key_type]
        else:
            key_variant = None
            header_key_file = None
            encrypt_type = None

        load_addr = int(self.conf["load_addr"], 16) if self.conf['load_addr']\
            else 0
        entry_addr = int(self.conf["entry_addr"], 16) \
            if self.conf["entry_addr"] else 0
        header_obj = IMAGE_HEADER(self.conf,
                                  g_env["antirollback_ver"],
                                  load_addr, entry_addr,
                                  int(g_env["crypt_ia_mode"]),
                                  header_key_file, encrypt_type,
                                  key_variant=key_variant)
        header = header_obj.to_img(img_name)

        with open(img_name, 'rb') as f:
            image = f.read()

        img_data = header
        if self.conf["base_name"] in g_sec_env["norimg_IA_white_list"]:
            ia_obj = IMAGE_IA()
            ia = ia_obj.to_img(header, image, g_sec_env["ia"]["sign"])
            img_data += ia
        img_data += image

        with open(img_name, 'wb') as f:
            f.write(img_data)

    def add_sign(self, img_name):
        import sys
        import os

        # KMS ON: sign each NOR image chunk via KMS ECDSA (ota_container_sign key)
        # KMS OFF: use the local ota_p256_private.pem key (original develop path)
        _kms_mode = os.getenv("PART_BUILD_WITH_KMS_KEYS", "n").strip().lower() == "y"

        if _kms_mode:
            # Locate wrapper module relative to this SDK tree.
            # Expected path: <prj_root>/system/security/kms/script/wrapper/
            _this_dir = os.path.dirname(os.path.abspath(__file__))
            for _lvl in range(8):   # walk up from secure_tools/ to prj root
                _candidate = os.path.join(_this_dir, "system", "security", "kms", "script")
                if os.path.isdir(_candidate):
                    if _candidate not in sys.path:
                        sys.path.insert(0, _candidate)
                    break
                _this_dir = os.path.dirname(_this_dir)

            try:
                from wrapper.sign_nor_images import sign_to_img_kms  # noqa: PLC0415
            except ImportError as _exc:
                raise RuntimeError(
                    "KMS ON but wrapper.sign_nor_images could not be imported. "
                    "Ensure system/security/kms/script is on PYTHONPATH."
                ) from _exc

            sign_to_img_kms(
                img_path=img_name,
                img_split_size=g_env["nor_img_split_size"],
                sign_size=g_env["nor_sign_size"],
            )
        else:
            # KMS OFF: original local-key path (unchanged)
            key = g_sec_env["ota"]["sign-img"]
            img_sign = IMAGE_SIGN()
            img_sign.sign_to_img(key, img_name,
                                 g_env["nor_img_split_size"],
                                 g_env["nor_sign_size"])


class HBImgTool(object):
    def _add_common_args(self, sub_parser):
        sub_parser.add_argument('--part_file',
                                help='Path to part config file',
                                required=True)
        sub_parser.add_argument('--image',
                                help='Image path',
                                required=True)

    def __call__(self, argv):
        debug_log("pack_flash_img.py: Script started")
        parser = argparse.ArgumentParser(description='HB image generate')
        subparsers = parser.add_subparsers(title='subcommands')

        sub_parser = subparsers.add_parser('add_header',
                                           help='add header for image')
        self._add_common_args(sub_parser)
        sub_parser.set_defaults(func=self.add_header)

        sub_parser = subparsers.add_parser('add_sign',
                                           help="add signature at the bottom \
of the image")
        self._add_common_args(sub_parser)

        sub_parser.set_defaults(func=self.add_sign)

        sub_parser = subparsers.add_parser('align_img',
                                           help="align img")
        sub_parser.add_argument('--align_size',
                                help='Img align size',
                                type=parse_number,
                                default=0)

        self._add_common_args(sub_parser)
        sub_parser.set_defaults(func=self.align_img)
        args = parser.parse_args(argv[1:])
        debug_log(f"Arguments: {argv}")
        debug_log(f"Parsed args: {args}")

        try:
            self.hb_img = HBImg(args.part_file)
            debug_log("HBImg object created")
            args.func(args)
            debug_log("Subcommand executed successfully")
        except HBImgError as e:
            sys.stderr.write('{}: {}\n'.format(argv[0], e.message))
            sys.exit(1)
        debug_log("Script finished without error")

    def add_header(self, args):
        if g_env["nor_img_header_support"]:
            self.hb_img.add_header(args.image)
        self.hb_img.align_img(args.image, g_env["erase_size"]["nor"])

    def add_sign(self, args):
        self.hb_img.add_sign(args.image)

    def align_img(self, args):
        self.hb_img.align_img(args.image, args.align_size)


LOG_FORMAT = "%(asctime)s - %(filename)s - %(funcName)s \
- %(levelname)s - %(message)s"
if __name__ == '__main__':
    formatter = logging.Formatter(LOG_FORMAT)
    stdout_handler = logging.StreamHandler(sys.stdout)
    stdout_handler.setLevel(logging.INFO)
    stdout_handler.setFormatter(formatter)

    stderr_handler = logging.StreamHandler(sys.stderr)
    stderr_handler.setLevel(logging.ERROR)
    stderr_handler.setFormatter(formatter)
    logging.basicConfig(level=logging.INFO,
                        handlers=[stdout_handler, stderr_handler])
    tool = HBImgTool()
    tool(sys.argv)
