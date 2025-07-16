#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import os
import sys
import json
import binascii
import struct
import hashlib
import random
import subprocess
from cryptography.hazmat.primitives import hashes
from fastecdsa import curve, ecdsa, keys
from cryptography.hazmat.backends import default_backend
from cryptography.hazmat.primitives.serialization import load_pem_private_key
from cryptography.hazmat.primitives.asymmetric import ec, utils
from cryptography.hazmat.primitives.ciphers.aead import AESGCM

from fastecdsa.encoding.util import int_to_bytes

# from Crypto.Hash import CMAC
import secrets
import argparse
import logging

from parse_env import env_setup

g_env = env_setup()
g_sec_env = env_setup("ENV_SECURE_CONFIG_FILE")
current_file_path = os.path.abspath(__file__)
for _ in range(6):
    current_file_path = os.path.dirname(current_file_path)
prj_root_dir=current_file_path
#print("QNX_prj_root_dir:", prj_root_dir)
target_directory = os.path.join(prj_root_dir, 'system/security/platform/kms_sign/script/')
target_directory = os.path.realpath(target_directory)
sys.path.append(target_directory)
from kms_sign_mcu import do_ecdsa_sign_kms
from kms_keyderive_mcu import do_key_deriving_kms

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

    def to_img(self, header, code, key_file,is_kms_enabled):
        ia_skip_flag = "n"# set ia_skip_flag to y to skip ia signautre if hsm not support Pub key
        #if is_kms_enabled == "y":
        if is_kms_enabled == "y" and ia_skip_flag == "n":
             logging.info("kms start signing IA")
             header_s=do_ecdsa_sign_kms(header,"sha256","ia_sign") #487083 is the ia key
             code_s=do_ecdsa_sign_kms(code,"sha256","ia_sign")
        elif key_file:
            self.private_key, _ = keys.import_key(key_file)

            r, s = ecdsa.sign(header, self.private_key, curve=curve.P256)
            r_byte = int_to_bytes(r)
            s_byte = int_to_bytes(s)
            if len(r_byte) < 32:
                r_byte = b'\x00' * (32 - len(r_byte)) + r_byte
            if len(s_byte) < 32:
                s_byte = b'\x00' * (32 - len(s_byte)) + s_byte
            header_s = r_byte + s_byte

            r, s = ecdsa.sign(code, self.private_key, curve=curve.P256)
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
    RESERVED = 51
    HEADER_FOTMAT = ('<B'    # tag, 1 bytes
                     'B'    # reserved, 1 bytes
                     'H'    # antirollback version 2 bytes
                     'I'    # code offset 4 bytes
                     'I'    # code length 4 bytes
                     'I'    # Image exec addr 4 bytes
                     'I'    # code entry addr 4 bytes
                     'I'    # code CRC32
                     '32s'  # aes/sm4 key of code
                     '16s'  # aes/sm4 iv of code
                     '16s'  # gmac of code
                     '51s'  # reserved 51 bytes
                     'B'    # code_crc_check
                     "4s"   # image magic
                     'I'    # IA offset 4 bytes
                     'I'    # IA length 4 bytes
                     'I')   # configuration word 4 bytes

    def __init__(self, tag, magic_num, antirollback_ver=0,
                 load_address=0, entry_address=0, crypt_mode=0,
                 header_key_file=None, key_type="SM4-GCM",is_kms_enabled="y") -> None:
        self.tag = tag
        self.secret = secrets.token_bytes(16)    # 需要替换秘钥
        self.antirollback_ver = antirollback_ver
        self.code_offset = IMAGE_HEADER.SIZE + IMAGE_IA.SIZE
        self.ia_offset = IMAGE_HEADER.SIZE
        self.ia_size = IMAGE_IA.SIZE
        self.img_exec_addr = load_address
        self.code_entry_addr = entry_address
        self.crypt_mode = crypt_mode
        self.key_type = key_type
        self.is_kms_enabled = is_kms_enabled
        self.magic = magic_num.encode('utf-8') if magic_num else b'\0'

        if header_key_file is not None:
            if self.is_kms_enabled == "y":
                if(self.tag == g_sec_env["tag"]["SBL"]):
                    logging.info("start to geting sbl encrypt key from kms")
                    if "header_sbl_r_" in os.path.basename(header_key_file):
                        self.header_key = do_key_deriving_kms("sbl_r_encrypt")
                        print("sbl_r encrypt key:", self.header_key)
                    else:
                        self.header_key = do_key_deriving_kms("sbl_encrypt") #replace with kms key, get the header encrypt key by partition id from kms
                        print("sbl encrypt key:", self.header_key)
                    logging.info("got encrypt sbl key form kms")
                elif(self.tag == g_sec_env["tag"]["keyimage"]):
                    #use the series key from kms to replace horizon ohp key
                    if "keyimage_aes128_ohp" in os.path.basename(header_key_file):
                        logging.info("start to geting key_img encrypt key from kms")
                        self.header_key = do_key_deriving_kms("keyimg_encrypt")
                        print("keyimg encrypt key:", self.header_key)
                        logging.info("got encrypt key_img key from kms")
                    else:
                        with open(header_key_file, "r") as f:
                            self.header_key = f.read()
            else:
                with open(header_key_file, "r") as f:
                    self.header_key = f.read()
        # with open(part_key_file, "rb") as f:
        #     part_key = f.read()
        #     self.part_key = \
        #         serialization.load_pem_private_key(part_key, password=None)

    def encrypt_img(self, input_file,
                    file_len, algorithm,
                    key, iv=None, cmac_file=None) -> bytes:
        if str.lower(algorithm) == "sm4-gcm":
            try:
                enc_file = input_file + "_enc"
                cmd = [
                    f"hbcrypto {algorithm} enc {input_file} {file_len} \
                    {enc_file} {key} {iv} {cmac_file}"]
                run_shell(cmd)
                with open(enc_file, "rb") as f:
                    enc_date = f.read()
            finally:
                logging.info("encrypt img exit")
                if os.path.exists(enc_file):
                    os.remove(enc_file)
        elif str.lower(algorithm) == "aes256" or \
                str.lower(algorithm) == "aes128":
            try:
                with open(input_file, "rb") as f:
                    data = f.read()
                aesgcm = AESGCM(bytes.fromhex(key))
                enc_date_and_tag = aesgcm.encrypt(bytes.fromhex(iv),
                                                  data, None)
                with open(cmac_file, "wb") as f:
                    f.write(enc_date_and_tag[-16:])
                enc_date = enc_date_and_tag[:-16]
            finally:
                logging.info("encrypt img exit")
        else:
            logging.error("Unsupported algorithm:{}".format(algorithm))
            sys.exit(-1)
        return enc_date

    def decrypt_img(self, input_file,
                    file_len, algorithm,
                    key, iv=None, cmac_file=None) -> bytes:
        if str.lower(algorithm) == "sm4-gcm":
            try:
                dec_file = input_file + "_dec"
                cmd = [
                    f"hbcrypto {algorithm} dec {input_file} {file_len} \
                    {dec_file} {key} {iv} {cmac_file}"]
                run_shell(cmd)
                with open(dec_file, "rb") as f:
                    dec_date = f.read()
            finally:
                if os.path.exists(dec_file):
                    os.remove(dec_file)
        else:
            logging.error("Unsupported algorithm:{}".format(algorithm))
            sys.exit(-1)
        return dec_date

    def to_img(self, img_name):
        with open(img_name, 'rb') as f:
            code = f.read()
        img_size = os.path.getsize(img_name)
        img_crc32 = binascii.crc32(code) & 0xFFFFFFFF

        # code encrypt
        if hasattr(self, 'header_key'):
            keylen = 32
            if str.lower(self.key_type) == "aes256" or \
                    str.lower(self.key_type) == "aes128":
                keylen = 64
            code_key = ''.join(str(random.randint(0, 9))
                               for _ in range(keylen))
            code_iv = ''.join(str(random.randint(0, 9)) for _ in range(24))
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

        header_to_mode = struct.pack(self.HEADER_FOTMAT,
                                     self.tag,
                                     0,
                                     self.antirollback_ver,
                                     self.code_offset,
                                     img_size,
                                     self.img_exec_addr,
                                     self.code_entry_addr,
                                     img_crc32,
                                     code_key,
                                     code_iv,
                                     code_gmac,
                                     b'\0' * self.RESERVED,
                                     1,
                                     self.magic,
                                     self.ia_offset,
                                     self.ia_size,
                                     self.crypt_mode)

        header_crc32 = binascii.crc32(header_to_mode) & 0xFFFFFFFF

        _header = struct.pack(f'<{struct.calcsize(self.HEADER_FOTMAT)}sI',
                              header_to_mode,
                              header_crc32)

        # header encrypt
        if hasattr(self, 'header_key'):
            header_key = self.header_key
            header_iv = ''.join(str(random.randint(0, 9)) for _ in range(24))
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
            struct.pack(f'<{struct.calcsize(self.HEADER_FOTMAT) + 4}s16s16s',
                        _header,
                        header_iv,
                        header_cmac)
        return header


class IMAGE_SIGN(object):

    # Split img and add signatures at the end of each split img.
    def sign_to_img(self, img_name, key, img_split_size, sign_size, is_kms_enabled):
        with open(key, "rb") as key_file:
            self.private_key = load_pem_private_key(key_file.read(), 
                                                    password=None,
                                                    backend=default_backend())
        with open(img_name, 'rb+') as f:
            data = b''

            while True:
                block_data = f.read(img_split_size)
                if not block_data:
                    break
                if is_kms_enabled == "y":
                    logging.info("kms start signing ota flash")
                    sign = do_ecdsa_sign_kms(block_data,"sha256","ota_sign")
                    logging.info("kms signed ota flash")
                else:

                    hashed_data = hashlib.sha256(block_data).digest()

                    sign = self.private_key.sign(
                        hashed_data,
                        ec.ECDSA(utils.Prehashed(hashes.SHA256()))
                    )
                    r, s = utils.decode_dss_signature(sign)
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

    def add_header(self, img_name,is_kms_enabled="y"):
        if self.conf["base_name"] in g_env["nor_header_blacklist"]:
            return
        self.align_img(img_name, 16)
        image_size = os.path.getsize(img_name)

        max_part_size = image_size + IMAGE_HEADER.SIZE + IMAGE_IA.SIZE
        if self.conf["size"] < max_part_size:
            raise HBImgError('Partition size of {} is too small. '
                             'Needs to be at least {}'.format(
                                 self.conf["size"], max_part_size))

        tag = 0x0
        if self.conf["base_name"] in g_sec_env["tag"].keys():
            tag = g_sec_env["tag"][self.conf["base_name"]]

        if g_sec_env.get(self.conf["base_name"], None) and self.conf["secure"]:
            part_sec = g_sec_env[self.conf["base_name"]]
            key_type = part_sec[self.conf["keys"][0]] # value is aes128,aes128-ohp or sm4-gcm
            header_key_file = part_sec["keys"][key_type] # file path
            encrypt_type = g_sec_env["type"][key_type]
        else:
            header_key_file = None
            encrypt_type = None

        load_addr = int(self.conf["load_addr"], 16) if self.conf['load_addr']\
            else 0
        entry_addr = int(self.conf["entry_addr"], 16) \
            if self.conf["entry_addr"] else 0
        header_obj = IMAGE_HEADER(tag, self.conf["magic"],
                                  g_env["antirollback_ver"],
                                  load_addr, entry_addr,
                                  int(g_env["crypt_ia_mode"]),
                                  header_key_file, encrypt_type,is_kms_enabled)
        header = header_obj.to_img(img_name)

        with open(img_name, 'rb') as f:
            image = f.read()

        ia_obj = IMAGE_IA()
        ia = ia_obj.to_img(header, image, g_sec_env["ia"]["sign"],is_kms_enabled)

        with open(img_name, 'wb') as f:
            f.write(header + ia + image)

    def add_sign(self, img_name,is_kms_enabled):
        img_sign = IMAGE_SIGN()
        key = g_sec_env["ota"]["sign-img"]
        img_sign.sign_to_img(img_name, key,
                             g_env["nor_img_split_size"],
                             g_env["nor_sign_size"],is_kms_enabled)


class HBImgTool(object):
    def _add_common_args(self, sub_parser):
        sub_parser.add_argument('--part_file',
                                help='Path to part config file',
                                required=True)
        sub_parser.add_argument('--image',
                                help='Image path',
                                required=True)

    def __call__(self, argv):
        parser = argparse.ArgumentParser(description='HB image generate')
        subparsers = parser.add_subparsers(title='subcommands')

        sub_parser = subparsers.add_parser('add_header',
                                           help='add header for image')
        sub_parser.add_argument('--is_kms_enabled',
                                help='y or n')
        self._add_common_args(sub_parser)
        sub_parser.set_defaults(func=self.add_header)

        sub_parser = subparsers.add_parser('add_sign',
                                           help="add signature at the bottom \
of the image")
        sub_parser.add_argument('--is_kms_enabled',
                                help='y or n')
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

        try:
            self.hb_img = HBImg(args.part_file)
            args.func(args)
        except HBImgError as e:
            sys.stderr.write('{}: {}\n'.format(argv[0], e.message))
            sys.exit(1)

    def add_header(self, args):
        if g_env["nor_img_header_support"]:
            self.hb_img.add_header(args.image, args.is_kms_enabled)
        self.hb_img.align_img(args.image, g_env["erase_size"]["nor"])

    def add_sign(self, args):
        self.hb_img.add_sign(args.image, args.is_kms_enabled)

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
