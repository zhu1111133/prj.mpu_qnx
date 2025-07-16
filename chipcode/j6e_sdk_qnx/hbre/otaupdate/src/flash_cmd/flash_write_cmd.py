#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import json
import os
import struct
import sys
from enum import Enum, unique

import hashlib
from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives.serialization import load_pem_private_key
from cryptography.hazmat.primitives.asymmetric import ec, utils
from cryptography.hazmat.backends import default_backend

is_kms_enabled = os.getenv('PART_BUILD_WITH_KMS_KEYS')
if is_kms_enabled == "y":
    current_file_path = os.path.abspath(__file__)
    for _ in range(7):
        current_file_path = os.path.dirname(current_file_path)
    prj_root_dir=current_file_path
    print("flash cmd linux_prj_root_dir:", prj_root_dir)
    target_directory = os.path.join(prj_root_dir, 'system/security/platform/kms_sign/script/')
    target_directory = os.path.realpath(target_directory)
    sys.path.append(target_directory)
    from kms_sign_mcu import do_ecdsa_sign_kms



def part_file_parse(partition_file):
    if not os.path.isfile(partition_file):
        print(f"partition file {partition_file} is not exists")
    with open(partition_file, 'r') as ff:
        return json.load(ff)


@unique
class CMD_TYPE(Enum):
    HSM_M2B_CMD = 0
    HSM_B2M_CMD = 1
    OTHER_A2B_CMD = 2
    OTHER_B2A_CMD = 3
    MISC_WRITE_CMD = 4
    AONREG_WRITE_CMD = 5
    MCU_START_OTA_CMD = 6
    MCU_POST_OTA_CMD = 7
    MCU_ABORT_OTA_CMD = 8
    MCU_PRE_REBOOT_CMD = 9


class flash_cmd(object):
    ABCMD_FORMAT = (
        '<I'  # cmd type
        'I'  # flash AB partition number
        '64s'  # flash partition A offset
        '64s'  # flash partition B offset
        '64s'  # partition size
        '16s'  # reserved
        'I')  # signature size, eccp256: 64 bytes
    MISCCMD_FORMAT = (
        '<I'  # cmd type
        'I'  # misc offset
        'I'  # misc size
        '188s'  # reserved
        '16s'  # reserved
        'I')  # signature size, eccp256: 64 bytes
    OTHERCMD_FORMAT = (
        '<I'  # cmd type
        '196s'  # reserved
        '16s'  # reserved
        'I')  # signature size, eccp256: 64 bytes

    def __init__(self, key_file, partition_file) -> None:
        self.partition_file = partition_file
        self.key_file = key_file

    def get_ab_info(self):
        conf_d = part_file_parse(self.partition_file)
        for part_name, part_conf in conf_d['nor'].items():
            if part_conf['part_type'] != "AB":
                continue
            if part_name.endswith('_a'):
                self.a_offsets += part_conf['start'].to_bytes(
                    4, byteorder='little')
                self.parts_size += part_conf['size'].to_bytes(
                    4, byteorder='little')
            elif part_name.endswith('_b'):
                self.b_offsets += part_conf['start'].to_bytes(
                    4, byteorder='little')
            self.ab_part_num += 1

    def get_bak_info(self):
        conf_d = part_file_parse(self.partition_file)
        for part_name, part_conf in conf_d['nor'].items():
            if part_conf['part_type'] != "BAK":
                continue
            if (part_name.endswith('_bak')):
                self.bak_offsets += part_conf['start'].to_bytes(
                    4, byteorder='little')
                self.bak_size += part_conf['size'].to_bytes(
                    4, byteorder='little')
            else:
                self.main_offsets += part_conf['start'].to_bytes(
                    4, byteorder='little')
            self.bak_part_num += 1

    def get_misc_info(self):
        conf_d = part_file_parse(self.partition_file)
        self.misc_offset = conf_d['nor']['misc']['start']
        self.misc_size = conf_d['nor']['misc']['size']

    def mk_cmd(self, cmd_type, out_file):
        self.ab_part_num = 0
        self.bak_part_num = 0
        self.a_offsets = bytes()
        self.b_offsets = bytes()
        self.main_offsets = bytes()
        self.bak_offsets = bytes()
        self.bak_size = bytes()
        self.parts_size = bytes()

        cmd_body = None
        if (cmd_type == CMD_TYPE.OTHER_A2B_CMD.value
                or cmd_type == CMD_TYPE.OTHER_B2A_CMD.value):
            self.get_ab_info()
            format = self.ABCMD_FORMAT
            cmd_body = struct.pack(self.ABCMD_FORMAT, cmd_type,
                                   self.ab_part_num // 2, self.a_offsets,
                                   self.b_offsets, self.parts_size, b'\0' * 16,
                                   64)
        elif (cmd_type == CMD_TYPE.MISC_WRITE_CMD.value):
            self.get_misc_info()
            format = self.MISCCMD_FORMAT
            cmd_body = struct.pack(self.MISCCMD_FORMAT, cmd_type,
                                   self.misc_offset, self.misc_size,
                                   b'\0' * 188, b'\0' * 16, 64)
        elif (cmd_type == CMD_TYPE.HSM_M2B_CMD.value
                or cmd_type == CMD_TYPE.HSM_B2M_CMD.value):
            self.get_bak_info()
            format = self.ABCMD_FORMAT
            cmd_body = struct.pack(self.ABCMD_FORMAT, cmd_type,
                                   self.bak_part_num // 2, self.main_offsets,
                                   self.bak_offsets, self.bak_size, b'\0' * 16,
                                   64)
        else:
            format = self.OTHERCMD_FORMAT
            cmd_body = struct.pack(self.OTHERCMD_FORMAT, cmd_type, b'\0' * 188,
                                   b'\0' * 16, 64)
        cmd_body_size = struct.calcsize(format)
        cmd_body_with_magic = struct.pack(f'<I{cmd_body_size}s',
                                          0x46434d44, cmd_body)
        if is_kms_enabled == "y":
            print(f"start Flash CMD kms sig")
            signed_bytes = do_ecdsa_sign_kms(cmd_body_with_magic,"sha256","ota_sign")
            print(f"end of Flash CMD kms sig")
        else:            
            with open(self.key_file, "rb") as key_file:
                self.private_key = load_pem_private_key(
                    key_file.read(), password=None, backend=default_backend())
            hashed_data = hashlib.sha256(cmd_body_with_magic).digest()
            sign = self.private_key.sign(
                hashed_data,
                ec.ECDSA(utils.Prehashed(hashes.SHA256()))
            )
            r, s = utils.decode_dss_signature(sign)        
            signed_bytes = r.to_bytes(32, byteorder='big', signed=False) \
                + s.to_bytes(32, byteorder='big', signed=False)
        cmd_body_size = 4 + struct.calcsize(format)
        cmd = struct.pack(f'{cmd_body_size}s2048s', cmd_body_with_magic,
                          signed_bytes)
        with open(out_file, 'wb') as f:
            f.write(cmd)


if __name__ == '__main__':
    if (len(sys.argv) < 4):
        print(f"{sys.argv[0]} <key_path> <image_path> <gpt_config> <out_path>")
        sys.exit(-1)
    key_file = sys.argv[1]
    image_path = sys.argv[2]
    gpt_config = sys.argv[3]
    out_path = sys.argv[4]
    if not os.path.isfile(key_file):
        print(f"key {key_file} is not exists")
        sys.exit(-1)
    if not os.path.exists(out_path):
        print(f"path {out_path} is not exists")
        sys.exit(-1)

    partition_file = os.path.join(image_path, os.path.basename(gpt_config))

    f_cmd = flash_cmd(key_file, partition_file)

    out_file = out_path + "/hsm_m2b_cmd"
    f_cmd.mk_cmd(CMD_TYPE.HSM_M2B_CMD.value, out_file)

    out_file = out_path + "/hsm_b2m_cmd"
    f_cmd.mk_cmd(CMD_TYPE.HSM_B2M_CMD.value, out_file)

    out_file = out_path + "/other_a2b_cmd"
    f_cmd.mk_cmd(CMD_TYPE.OTHER_A2B_CMD.value, out_file)

    out_file = out_path + "/other_b2a_cmd"
    f_cmd.mk_cmd(CMD_TYPE.OTHER_B2A_CMD.value, out_file)

    out_file = out_path + "/misc_write_cmd"
    f_cmd.mk_cmd(CMD_TYPE.MISC_WRITE_CMD.value, out_file)

    out_file = out_path + "/aonreg_write_cmd"
    f_cmd.mk_cmd(CMD_TYPE.AONREG_WRITE_CMD.value, out_file)

    cmd_list = ["mcu_start_ota", "mcu_post_ota",
                "mcu_abort_ota", "mcu_pre_reboot"]
    cmd_type_list = [CMD_TYPE.MCU_START_OTA_CMD,
                     CMD_TYPE.MCU_POST_OTA_CMD,
                     CMD_TYPE.MCU_ABORT_OTA_CMD,
                     CMD_TYPE.MCU_PRE_REBOOT_CMD]
    for i in range(0, len(cmd_list)):
        out_file = out_path + "/" + cmd_list[i]
        f_cmd.mk_cmd(cmd_type_list[i].value, out_file)
