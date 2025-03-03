#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import os
import sys
import binascii
import struct
import hashlib
import random
import subprocess
from enum import Enum, unique
from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives import serialization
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

from GPTParse import parse_conf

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


class VECTOR_ADDR():
    HSM_IVT_SIZE = 128
    XSPI_SIZE = 512
    OTA_KEY_SIZE = 256
    HOST_IVT_SIZE = 512

    def __init__(self) -> None:
        self.hsm_ivt = 0
        self.hsm_ivt_bak = self.hsm_ivt + self.HSM_IVT_SIZE

        self.xspi_a = self.hsm_ivt_bak + self.HSM_IVT_SIZE
        self.xspi_b = self.xspi_a + self.XSPI_SIZE

        self.ota_key_a = self.xspi_b + self.XSPI_SIZE
        self.ota_key_b = self.ota_key_a + self.OTA_KEY_SIZE

        self.host_ivt_a = self.ota_key_b + self.OTA_KEY_SIZE
        self.host_ivt_b = self.host_ivt_a + self.HOST_IVT_SIZE
        self.host_ivt_r = self.host_ivt_b + self.HOST_IVT_SIZE
        self.hsm_ivt_nose = self.host_ivt_r + self.HOST_IVT_SIZE
        self.hsm_ivt_nose_bak = self.host_ivt_r + self.HSM_IVT_SIZE


@unique
class IMAGE_TAG(Enum):
    TAG_IVT = 0xD0
    TAG_XSPICP = 0xD1
    TAG_HSMFW = 0xD2
    TAG_HSMRCA = 0xD3
    TAG_KIMG = 0xD4
    TAG_SBL = 0xD5
    # TAG_MISC = 0xD7
    # TAG_CMD = 0xD8
    # TAG_INVALID = 0xD9


@unique
class PART_NAME(Enum):
    FPT = "fpt"
    MISC = "misc"
    HB_APDP = "HB_APDP"
    KEYSTORAGE = "keystorage"
    HSM_FW = "HSM_FW"
    HSM_RCA = "HSM_RCA"
    KEYIMAGE = "keyimage"
    SBL = "SBL"
    SCP = "scp"
    SPL = "spl"
    MCU = "MCU"
    RECOVERY = "recovery"
    KEYIMAGE_R = "keyimage_r"
    SBL_R = "SBL_r"
    SCP_R = "scp_r"
    SPL_R = "spl_r"
    MCU_R = "MCU_r"
    RESERVED1 = "reserved1"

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


class HOST_IVT_IMAGE(object):
    RESERVED = 32
    HOST_IVT_BODY_FOTMAT = ('<B'    # tag, 1 bytes
                            'B'    # reserved, 1 bytes
                            'H'    # IVT version 2 bytes
                            'I'    # IVT length 4 bytes
                            '320s'  # image size and name, 20*16
                            'H'     # spl load image bit map, 2bytes
                            'H'    # mcu os load image bit map, 2bytes
                            'I'    # config, 4bytes
                            '60s'  # spl misc and apdp info, 20*3
                            '64s'  # part name in HSM_IVT
                            '32s')  # reserved

    HOST_BLACK_IMG_L = [PART_NAME.FPT.value, PART_NAME.MISC.value,
                        PART_NAME.HSM_FW.value, PART_NAME.HSM_RCA.value,
                        PART_NAME.KEYIMAGE.value, PART_NAME.SBL.value,
                        PART_NAME.KEYIMAGE_R.value, PART_NAME.SBL_R.value]
    HOST_IMG_PERMANENT = [PART_NAME.KEYSTORAGE.value,
                          PART_NAME.RECOVERY.value, PART_NAME.RESERVED1.value]
    SPL_LOAD_L = [PART_NAME.SPL.value,
                  PART_NAME.MCU.value,
                  PART_NAME.SPL_R.value,
                  PART_NAME.MCU_R.value]
    MCU_LOAD_L = []

    def __init__(self, nor_part_conf, nor_part_recovery_conf,
                 recovery_part_offset, cmac_key, partition_mode) -> None:
        self.tag = IMAGE_TAG.TAG_IVT.value
        self.ivt_size = VECTOR_ADDR.HOST_IVT_SIZE   # Bytes
        self.ivt_ver = 1
        self.recovery_offset = recovery_part_offset
        self.normal_part_conf = nor_part_conf
        self.recovery_part_conf = nor_part_recovery_conf
        self.part_conf = None
        self.suffix = ""
        self.partition_mode = partition_mode
        # with open(cmac_key, 'rb') as f:
        #     self.cmac_key = f.read()
        self.sbl_load_map = 0x0
        self.mcuos_load_map = 0x0
        self.crc32 = None
        self.cmac = None

    def get_host_part_info(self) -> bytes:
        info = bytes()
        index = 0
        self.sbl_load_map = 0
        self.mcuos_load_map = 0

        for part_name, attr in self.part_conf.items():
            if attr['base_name'] in self.HOST_BLACK_IMG_L:
                continue
            if not part_name.endswith(self.suffix) and \
               attr['base_name'] not in self.HOST_IMG_PERMANENT:
                continue

            if self.suffix == "_r":
                part_offset_mid = attr['start'] + self.recovery_offset
                part_offset = part_offset_mid.to_bytes(4, byteorder='little')
            else:
                part_offset = (attr['start']).to_bytes(4, byteorder='little')

            name_byte = part_name.encode('utf-8').ljust(16, b'\x00')
            info += part_offset + name_byte

            if attr['base_name'] in self.SPL_LOAD_L:
                self.sbl_load_map += 0x1 << index
            elif attr['base_name'] in self.MCU_LOAD_L:
                self.mcuos_load_map += 0x1 << index
            index += 1

        if (self.sbl_load_map.bit_length() > 16 or
                self.mcuos_load_map.bit_length() > 16):
            logging.error("The number of partition addr should be \
                          less than 16")
            sys.exit(-1)
        return info

    def get_boot_load_part_info(self) -> bytes:
        if self.suffix == "_a":
            sbl_part = PART_NAME.SBL.value
        else:
            sbl_part = PART_NAME.SBL.value + "_bak"
        misc_part = PART_NAME.MISC.value
        apdp_part = PART_NAME.HB_APDP.value
        if not self.part_conf.get(sbl_part, None):
            logging.error(f"{sbl_part} is not in part table")
            sys.exit(-1)
        if not self.part_conf.get(misc_part, None):
            logging.error(f"{misc_part} is not in part table")
            sys.exit(-1)
        if not self.part_conf.get(apdp_part, None):
            logging.error(f"{apdp_part} is not in part table")
            sys.exit(-1)
        info = struct.pack('<I16sI16sI16s',
                           self.part_conf[sbl_part]['start'],
                           sbl_part.encode('utf-8'),
                           self.part_conf[misc_part]['start'],
                           misc_part.encode('utf-8'),
                           self.part_conf[apdp_part]['start'],
                           apdp_part.encode('utf-8')
                           )
        return info

    def get_boot_load_recovery_part_info(self) -> bytes:
        sbl_part = PART_NAME.SBL_R.value
        if not self.part_conf.get(sbl_part, None):
            logging.error(f"{sbl_part} is not in part table")
            sys.exit(-1)
        info = struct.pack('<I16sI16sI16s',
                           (self.part_conf[sbl_part]['start'] +
                            self.recovery_offset),
                           sbl_part.encode('utf-8'),
                           0,
                           b'\0' * 16,
                           0,
                           b'\0' * 16
                           )
        return info

    def get_hsm_load_part_name(self) -> bytes:
        fpt_part = PART_NAME.FPT.value
        if self.suffix == "_a":
            hsmrca_part = PART_NAME.HSM_RCA.value
            keyimage_part = PART_NAME.KEYIMAGE.value
            hsmfw_part = PART_NAME.HSM_FW.value
        else:
            hsmrca_part = PART_NAME.HSM_RCA.value + "_bak"
            keyimage_part = PART_NAME.KEYIMAGE.value + "_bak"
            hsmfw_part = PART_NAME.HSM_FW.value + "_bak"

        info = struct.pack('<16s16s16s16s',
                           fpt_part.encode('utf-8'),
                           hsmfw_part.encode('utf-8'),
                           hsmrca_part.encode('utf-8'),
                           keyimage_part.encode('utf-8'))
        return info

    def get_hsm_load_recovery_part_name(self) -> bytes:
        fpt_part = PART_NAME.FPT.value
        keyimage_part = PART_NAME.KEYIMAGE_R.value
        hsmrca_part = PART_NAME.HSM_RCA.value

        info = struct.pack('<16s16s16s16s',
                           fpt_part.encode('utf-8'),
                           b'\0' * 16,
                           hsmrca_part.encode('utf-8'),
                           keyimage_part.encode('utf-8'))
        return info

    def to_img(self, suffix) -> bytes:
        self.suffix = suffix
        if suffix == "_r":
            self.part_conf = self.recovery_part_conf
            boot_load_part_info = self.get_boot_load_recovery_part_info()
            hsm_load_part_name = self.get_hsm_load_recovery_part_name()
        else:
            self.part_conf = self.normal_part_conf
            boot_load_part_info = self.get_boot_load_part_info()
            hsm_load_part_name = self.get_hsm_load_part_name()

        host_info = self.get_host_part_info()

        ivt_body = struct.pack(self.HOST_IVT_BODY_FOTMAT,
                               self.tag,
                               0,
                               self.ivt_ver,
                               self.ivt_size,
                               host_info,
                               self.sbl_load_map,
                               self.mcuos_load_map,
                               self.partition_mode,
                               boot_load_part_info,
                               hsm_load_part_name,
                               b'\0' * self.RESERVED,)

        self.crc32 = binascii.crc32(ivt_body) & 0xFFFFFFFF
        # self.cmac = CMAC.new(self.cmac_key, ivt_body, ciphermod=AES)
        body_size = struct.calcsize(self.HOST_IVT_BODY_FOTMAT)
        image = struct.pack(f'<{body_size}sI16s',
                            ivt_body,
                            self.crc32,
                            # self.cmac.digest(),
                            b'\0' * 16)
        return image


class IMAGE_FPT():
    FPT_FORMAT = (f'<{VECTOR_ADDR.HSM_IVT_SIZE}s'   # hsm ivt A
                  f'{VECTOR_ADDR.HSM_IVT_SIZE}s'    # hsm ivt B
                  f'{VECTOR_ADDR.XSPI_SIZE}s'       # xspi A
                  f'{VECTOR_ADDR.XSPI_SIZE}s'       # xspi B
                  f'{VECTOR_ADDR.OTA_KEY_SIZE}s'    # ota key A
                  f'{VECTOR_ADDR.OTA_KEY_SIZE}s'    # ota key B
                  f'{VECTOR_ADDR.HOST_IVT_SIZE}s'   # host ivt A
                  f'{VECTOR_ADDR.HOST_IVT_SIZE}s'   # host ivt B
                  f'{VECTOR_ADDR.HOST_IVT_SIZE}s'  # host ivt R
                  f'{VECTOR_ADDR.HSM_IVT_SIZE}s'    # hsm ivt nose A
                  f'{VECTOR_ADDR.HSM_IVT_SIZE}s')   # hsm ivt nose B

    def __init__(self, part_conf, gpt_recovery_conf, cmac_key, partition_mode,
                 f_ivt_hsm=None, f_xspicp=None, f_ota_key=None,
                 f_ivt_nose_hsm=None) -> None:
        self.f_ivt_hsm = f_ivt_hsm
        self.f_xspicp = f_xspicp
        self.f_ota_key = f_ota_key
        self.f_ivt_nose_hsm = f_ivt_nose_hsm

        flash_part_conf = part_conf['nor']
        flash_part_recovery_conf = gpt_recovery_conf['nor']
        if part_conf['nor']['recovery']:
            recovery_part_offset = part_conf['nor']['recovery']['start']
        self.host_ivt = HOST_IVT_IMAGE(
            flash_part_conf, flash_part_recovery_conf,
            recovery_part_offset, cmac_key, partition_mode)

    def to_image(self) -> bytes:
        with open(self.f_ivt_hsm, 'rb') as f:
            ivt_hsm_data = f.read()
        with open(self.f_xspicp, 'rb') as f:
            xspicp_data = f.read()
        with open(self.f_ota_key, 'rb') as f:
            ota_key_data = f.read()

        ivt_nose_hsm_data = b''
        if self.f_ivt_nose_hsm is not None:
            with open(self.f_ivt_nose_hsm, 'rb') as f:
                ivt_nose_hsm_data = f.read()


            # f_key = f.read()
            # public_raw_key = serialization.load_pem_public_key(f_key)
            # ota_key_data = public_raw_key.public_bytes(
            #     encoding=serialization.Encoding.DER,
            #     format=serialization.PublicFormat.SubjectPublicKeyInfo
            # )
            # ota_key_data = ota_key_data[27:]

        ivt_host_a_data = self.host_ivt.to_img("_a")
        ivt_host_b_data = self.host_ivt.to_img("_b")
        ivt_host_r_data = self.host_ivt.to_img("_r")

        image = struct.pack(self.FPT_FORMAT,
                            ivt_hsm_data,
                            ivt_hsm_data,
                            xspicp_data,
                            xspicp_data,
                            ota_key_data,
                            ota_key_data,
                            ivt_host_a_data,
                            ivt_host_b_data,
                            ivt_host_r_data,
                            ivt_nose_hsm_data,
                            ivt_nose_hsm_data)
        return image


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
    RESERVED = 52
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
                     '52s'  # reserved 52 bytes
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
                if(self.tag == IMAGE_TAG.TAG_SBL.value):
                    logging.info("start to geting sbl encrypt key from kms")
                    if "header_sbl_r_" in os.path.basename(header_key_file):
                        self.header_key = do_key_deriving_kms("sbl_r_encrypt")
                        #print("sbl_r encrypt key:", self.header_key)
                    else:
                        self.header_key = do_key_deriving_kms("sbl_encrypt") #replace with kms key, get the header encrypt key by partition id from kms
                        #print("sbl encrypt key:", self.header_key)
                    logging.info("got encrypt sbl key form kms")
                elif(self.tag == IMAGE_TAG.TAG_KIMG.value):
                    #use the series key from kms to replace horizon ohp key
                    if "keyimage_aes128_ohp" in os.path.basename(header_key_file):
                        logging.info("start to geting key_img encrypt key from kms")
                        self.header_key = do_key_deriving_kms("keyimg_encrypt")
                        #print("keyimg encrypt key:", self.header_key)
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
        logging.info(f"sign {img_name}")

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
    def make_fpt(self, part_conf, gpt_recovery_conf, cmac_key, compomemts,
                 partition_mode, output):
        ivt_hsm_conf = part_conf['nor']['fpt'][f"{compomemts}"][0]
        f_ivt_hsm = os.path.expandvars(ivt_hsm_conf.split(':')[0])

        xspicp_conf = part_conf['nor']['fpt'][f"{compomemts}"][1]
        f_xspicp = os.path.expandvars(xspicp_conf.split(':')[0])

        ota_key_conf = part_conf['nor']['fpt'][f"{compomemts}"][2]
        f_ota_key = os.path.expandvars(ota_key_conf.split(':')[0])

        f_ivt_hsm_nose = None
        if len(part_conf['nor']['fpt'][f"{compomemts}"]) == 4:
            ivt_hsm_nose_conf = \
                    part_conf['nor']['fpt'][f"{compomemts}"][3]
            f_ivt_hsm_nose = os.path.expandvars(
                            ivt_hsm_nose_conf.split(':')[0])
        fpt = IMAGE_FPT(part_conf, gpt_recovery_conf, cmac_key,
                        partition_mode, f_ivt_hsm, f_xspicp, f_ota_key,
                        f_ivt_hsm_nose)
        with open(output, "wb") as f:
            f.write(fpt.to_image())

    def align_img(self, img_name, align_size):
        # align_img
        image_size = os.path.getsize(img_name)

        padding_size = align_size - (image_size % align_size)

        if (padding_size != align_size):
            with open(img_name, 'ab') as f:
                f.write(b'\0' * padding_size)

    def add_header(self, img_name, part_size, magic_num,
                   antirollback_ver, load_address, entry_address,
                   header_key=None, crypt_ia_mode=0,
                   ia_key=None, key_type="SM4-GCM",is_kms_enabled="y"):
        image_size = os.path.getsize(img_name)

        max_part_size = image_size + IMAGE_HEADER.SIZE + IMAGE_IA.SIZE
        if part_size < max_part_size:
            raise HBImgError('Partition size of {} is too small. '
                             'Needs to be at least {}'.format(
                                 part_size, max_part_size))

        tag = 0x0
        if "SBL" in os.path.basename(img_name):
            tag = IMAGE_TAG.TAG_SBL.value
        if "keyimage" in os.path.basename(img_name):
            tag = IMAGE_TAG.TAG_KIMG.value

        header_obj = IMAGE_HEADER(tag, magic_num, antirollback_ver,
                                  load_address, entry_address, crypt_ia_mode,
                                  header_key, key_type,is_kms_enabled)
        header = header_obj.to_img(img_name)#code enctrypt and header encry

        with open(img_name, 'rb') as f:
            image = f.read()

        ia_obj = IMAGE_IA()
        ia = ia_obj.to_img(header, image, ia_key,is_kms_enabled)

        with open(img_name, 'wb') as f:
            f.write(header + ia + image)

    def add_sign(self, img_name, key, img_split_size, sign_size, is_kms_enabled):
        img_sign = IMAGE_SIGN()
        img_sign.sign_to_img(img_name, key, img_split_size, sign_size, is_kms_enabled)


class HBImgTool(object):

    def __init__(self) -> None:
        self.hb_img = HBImg()

    def _add_common_args(self, sub_parser):
        sub_parser.add_argument('--key',
                                help='Path to private key file',
                                metavar='KEY',
                                required=False)

    def run(self, argv):
        parser = argparse.ArgumentParser(description='HB image generate')
        subparsers = parser.add_subparsers(title='subcommands')

        sub_parser = subparsers.add_parser('make_fpt',
                                           help="make flash partition \
table image")
        sub_parser.add_argument('--cmac_key',
                                help='Cmac key file (16 bytes)')
        sub_parser.add_argument('--xspicp',
                                help='XSPICP file',
                                type=argparse.FileType('rb'))
        sub_parser.add_argument('--hsm_ivt_a',
                                help='HSM IVT A file',
                                type=argparse.FileType('rb'))
        sub_parser.add_argument('--hsm_ivt_b',
                                help='HSM IVT B file',
                                type=argparse.FileType('rb'))
        sub_parser.add_argument('--partition_file',
                                help='Partition table file')
        sub_parser.add_argument('--partition_recovery_file',
                                help='Partition recovery table file')
        sub_parser.add_argument('--partition_mode',
                                help='Partition configuration word',
                                type=parse_number)
        sub_parser.add_argument('--output',
                                help='Output file name')
        self._add_common_args(sub_parser)
        sub_parser.set_defaults(func=self.make_fpt)

        sub_parser = subparsers.add_parser('add_header',
                                           help='add header for image')
        sub_parser.add_argument('--image',
                                help='Image path')
        sub_parser.add_argument('--part_size',
                                help='Partition size',
                                type=parse_number)
        sub_parser.add_argument('--magic_num',
                                help='Image magic number')
        sub_parser.add_argument('--antirollback_ver',
                                help='antirollback version',
                                type=parse_number,
                                default=0)
        sub_parser.add_argument('--load_address',
                                help='Image load address',
                                type=parse_number,
                                default=0)
        sub_parser.add_argument('--entry_address',
                                help='Code entry address',
                                type=parse_number,
                                default=0)
        sub_parser.add_argument('--header_key',
                                help='part image header key file',
                                default=None)
        sub_parser.add_argument('--crypt_mode',
                                help='Code crypt mode',
                                type=parse_number,
                                default=0)
        sub_parser.add_argument('--ia_key',
                                help='Code ia key')
        sub_parser.add_argument('--is_kms_enabled',
                                help='y or n')

        self._add_common_args(sub_parser)
        sub_parser.set_defaults(func=self.add_header)

        sub_parser = subparsers.add_parser('add_sign',
                                           help="add signature at the bottom \
of the image")
        sub_parser.add_argument('--image',
                                help='Image to add hashes to')
        sub_parser.add_argument('--img_split_size',
                                help='Img split size',
                                type=parse_number)
        sub_parser.add_argument('--sign_size',
                                help='Sign size',
                                type=parse_number)
        sub_parser.add_argument('--is_kms_enabled',
                                help='y or n')
        self._add_common_args(sub_parser)

        sub_parser.set_defaults(func=self.add_sign)

        sub_parser = subparsers.add_parser('align_img',
                                           help="align img")
        sub_parser.add_argument('--image',
                                help='Image byte alignment')
        sub_parser.add_argument('--align_size',
                                help='Img align size',
                                type=parse_number,
                                default=0)

        sub_parser.set_defaults(func=self.align_img)
        args = parser.parse_args(argv[1:])

        try:
            args.func(args)
        except HBImgError as e:
            sys.stderr.write('{}: {}\n'.format(argv[0], e.message))
            sys.exit(1)

    def make_fpt(self, args):
        part_conf = parse_conf(args.partition_file,
                               args.partition_recovery_file)
        # self.hb_img.make_fpt(part_conf, args.cmac_key,
        #                      args.partition_mode, args.hsm_ivt_a,
        #                      args.hsm_ivt_a, args.hsm_ivt_b, args.xspi_path,
        #                      args.output)
        self.hb_img.make_fpt(part_conf, args.cmac_key,
                             args.partition_mode, args.output)

    def add_header(self, args):
        self.hb_img.add_header(args.image, args.part_size, args.magic_num,
                               args.antirollback_ver, args.load_address,
                               args.entry_address, args.header_key,
                               args.crypt_mode, args.ia_key, args.is_kms_enabled)

    def add_sign(self, args):
        self.hb_img.add_sign(args.image, args.key,
                             args.img_split_size, args.sign_size, args.is_kms_enabled)

    def align_img(self, args):
        self.hb_img.align_img(args.image, args.align_size)

if __name__ == '__main__':
    logging.basicConfig(level=logging.INFO,
                        # filename=os.getenv('OUTPUT_LOG_DIR') +
                        # "/package.log",
                        # filemode="a",
                        format="%(asctime)s - %(filename)s - %(funcName)s \
- %(levelname)s - %(message)s")
    tool = HBImgTool()
    tool.run(sys.argv)
