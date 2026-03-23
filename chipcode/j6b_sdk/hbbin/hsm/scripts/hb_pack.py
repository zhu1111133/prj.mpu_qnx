#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import sys
import os
import copy
import traceback
import struct
import bitstruct
import binascii
import json
import hashlib
import secrets
from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes
from fastecdsa import curve, ecdsa, keys
from cryptography.hazmat.primitives import cmac
from cryptography.hazmat.backends import default_backend
from fastecdsa.encoding.util import int_to_bytes


def help():
    print("USAGE:\n\t1: hb_pack.py pkgs {imgs} {config_file}\
 [key_flags] [key_type]")
    print("\timgs: 'ivt' in img_lists in conf_file, or 'all' to pkg all img")
    print("\tconfig_file: pkg file")
    print("\tkey_flags: [efusekey|testkey] default is efusekey")
    print("\tkey_type: [fips|oscca] default is fips")
    print("USAGE:\n\t2: hb_pack.py add_mac:L0:fpt {img_path} {config_file}")
    print("USAGE:\n\t3: hb_pack.py add_mac:L2:fpt {img_path} {config_file}")


def format_data(data):
    if not isinstance(data, dict):
        return

    for key, attr in data.items():
        if isinstance(attr, str):
            if attr.startswith("0x"):
                data[key] = int(attr, 16)
            else:
                data[key] = os.path.expandvars(attr)
        elif isinstance(attr, dict):
            format_data(attr)
        elif isinstance(attr, list):
            tmp = []
            for l1 in attr:
                if not isinstance(l1, str):
                    tmp.append(l1)
                    continue
                if l1.startswith("0x"):
                    tmp.append(int(l1, 16))
                else:
                    tmp.append(os.path.expandvars(l1))

            data[key] = tmp


class hb_enc(object):
    def __init__(self, conf):
        self.conf = conf
        if conf["enc"] in ["cmac", "gcm_enc", "gcm_dec"]:
            if conf["algo"] in ["SM4-GCM"]:
                self.algo = algorithms.SM4(conf["key"][:16])
            else:
                self.algo = algorithms.AES(conf["key"])

    def gcm_encrypt(self, data):
        cipher = Cipher(self.algo,
                        modes.GCM(self.conf["iv"][:12]),
                        backend=default_backend())
        encryptor = cipher.encryptor()
        if self.conf["aad"] is not None:
            encryptor.authenticate_additional_data(self.conf["aad"])

        ciphertext = encryptor.update(data) + encryptor.finalize()
        return ciphertext, encryptor.tag

    def gcm_decrypt(self, data):
        cipher = Cipher(self.algo,
                        modes.GCM(self.conf["iv"], self.conf["tag"]),
                        backend=default_backend())
        decryptor = cipher.decryptor()
        if self.conf["aad"] is not None:
            decryptor.authenticate_additional_data(self.conf["aad"])
        return decryptor.update(data) + decryptor.finalize()

    def cmac(self, data):
        mac = cmac.CMAC(self.algo,
                        backend=default_backend())

        mac.update(data)
        return data, mac.finalize()

    def sign(self, data):
        pkey, _ = keys.import_key(self.conf["key_file"])
        data_hash = hashlib.sha256(data).digest()
        r, s = ecdsa.sign(data_hash,
                          pkey,
                          curve=curve.P256,
                          prehashed=True)
        return r, s

    def __call__(self, data):
        if self.conf["enc"] in ["cmac"]:
            return self.cmac(data)
        elif self.conf["enc"] in ["gcm_enc"]:
            return self.gcm_encrypt(data)
        elif self.conf["enc"] in ["gcm_dec"]:
            return self.gcm_decrypt(data)
        elif self.conf["enc"] in ["sign"]:
            return self.sign(data)


class hb_key_drive(object):
    def __init__(self, conf=None, key_flags="efusekey", key_type="fips"):
        if not conf:
            print("invalid config")
            sys.exit(1)
        self.conf = conf
        self.keys = self.conf["keys"][key_flags][key_type]  # list all keys
        self.key_type = key_type  # fips or oscca

        # efuse key
        if conf["keys"][key_flags]["type"] in ["keyfile"]:
            # efuse key
            for k1, attr in self.keys.items():
                with open(attr, 'rb') as f:
                    self.keys[k1] = f.read()
            dump_keys = copy.deepcopy(self.keys)
            self.drive_keys()
            # zero key
            for k1, attr in dump_keys.items():
                self.keys[k1] = b'\0' * len(self.keys[k1])
            self.drive_keys("_0")
            # back to old efuse key
            for k1, attr in dump_keys.items():
                self.keys[k1] = dump_keys[k1]
        # testkey
        else:
            for k1, attr in self.keys.items():
                self.keys[k1] = bytes.fromhex(self.keys[k1])

        # for key, attr in self.keys.items():
            # print("{}: {}".format(key, attr.hex()))

    def __getitem__(self, key):
        return self.keys[key]

    def drive_keys(self, suffix=""):
        self.drive_key("hck", "hck1" + suffix, 1)
        self.drive_key("hck", "hck2" + suffix, 2)
        self.drive_key("hck", "hck3" + suffix, 3)
        self.drive_key("hck", "hck4" + suffix, 4)

        self.drive_key("hck5", "hck5" + suffix, 1)
        self.drive_key("hck5", "hck6" + suffix, 2)

        self.drive_key("hrk", "hrk1" + suffix, 1)
        self.drive_key("hrk", "hrk2" + suffix, 2)
        self.drive_key("hrk", "hrk3" + suffix, 3)
        self.drive_key("hrk", "hrk4" + suffix, 4)

    def mac2kdf(self, hxk, data):
        conf = {}
        if self.key_type in ["oscca"]:
            conf["algo"] = "SM4-GCM"
        else:
            conf["algo"] = "AES"
        conf["key"] = hxk
        conf["enc"] = "cmac"
        mac_hd = hb_enc(conf)
        mac = mac_hd(data)

        return mac[1]

    def key_plain_comb(self, plain, drv):
        plain[0] = drv["prf_l"] & 0xff
        plain[1] = (drv["prf_l"] >> 8) & 0xff
        plain[2] = drv["seed"][0] & 0xff
        plain[3] = (drv["seed"][0] >> 8) & 0xff
        plain[4] = (drv["seed"][0] >> 16) & 0xff
        plain[5] = (drv["seed"][0] >> 24) & 0xff
        plain[6] = drv["seed"][1] & 0xff
        plain[7] = (drv["seed"][1] >> 8) & 0xff
        plain[8] = (drv["seed"][1] >> 16) & 0xff
        plain[9] = (drv["seed"][1] >> 24) & 0xff
        plain[10] = 0x0
        plain[11] = drv["label"] & 0xff
        plain[12] = (drv["label"] >> 8) & 0xff
        plain[13] = (drv["label"] >> 16) & 0xff
        plain[14] = (drv["label"] >> 24) & 0xff
        plain[15] = 0x0

    # pkey in ["hck", "hck5", "huk", "hrk"]
    def drive_key(self, pkey, key_name, index):
        if key_name in self.keys.keys():
            return
        hxk_type = self.conf["key_drive"]["key_map"][pkey]  # hck, huk, hrk
        hxk = self.keys[hxk_type]
        drv = self.conf["key_drive"][pkey]
        mask = bytes.fromhex(drv["mask"])
        key_len = drv["len"]
        hxk_list = list(hxk)
        for i in range(key_len):
            hxk_list[i] ^= mask[i]
        hxk = bytes(hxk_list)

        plain = [0 for _ in range(16)]

        self.key_plain_comb(plain, drv)
        if pkey in ["hrk"]:
            plain[15] = index * 2 - 2
        else:
            plain[15] = index - 1

        if pkey in ["hrk"]:
            mac = self.mac2kdf(hxk, bytes(bytearray(plain)))
            plain[15] += 1
            index += plain[15]
            mac += self.mac2kdf(hxk, bytes(bytearray(plain)))
        else:
            mac = self.mac2kdf(hxk, bytes(bytearray(plain)))

        self.keys[key_name] = mac


class hb_pack(object):
    def __init__(self, conf_file, key_flags="efusekey", key_type="fips"):
        with open(conf_file, 'r') as f:
            self.conf = json.load(f)

        self.key_type = key_type
        self.key_flags = key_flags
        format_data(self.conf)
        self.conf["conf_dir"] = os.path.dirname(conf_file) + "/"
        common_config = self.conf["conf_dir"] + self.conf["common_config"]
        with open(common_config, 'r') as f:
            self.cmmconf = json.load(f)

        format_data(self.cmmconf)
        self.drive = hb_key_drive(self.cmmconf, key_flags, key_type)

    def align(self, size, align_size):
        return ((size + align_size - 1) & ~(align_size - 1))

    def fill_data(self, info):
        if "layout" not in info.keys() or "data" not in info.keys():
            print("invalid img info")
            sys.exit(1)

        layout = self.cmmconf["layout"][info["layout"]]
        raw = copy.deepcopy(layout[layout["type"]])
        for key, attr in info["data"].items():
            if key in ["tag"]:
                raw[key] = self.cmmconf["img_tag"][attr]
            elif key in ["cmd_type"]:
                raw[key] = self.cmmconf["cmd_type"][attr]
            elif isinstance(attr, dict):
                raw[key] = self.fill_data(attr)
            else:
                raw[key] = attr
        info["data"] = raw
        return info

    def merge_data(self, info):
        layout = self.cmmconf["layout"][info["layout"]]
        fmt = ''.join(filter(lambda x: not x.isdigit(), layout["format"]))[1:]
        for index, (key, attr) in enumerate(info["data"].items()):
            if isinstance(attr, dict):
                info["data"][key] = self.merge_data(attr)
            elif fmt[index] in ["s"]:
                if isinstance(attr, int):
                    info["data"][key] = int_to_bytes(attr)
                elif isinstance(attr, str):
                    info["data"][key] = bytes.fromhex(attr)

        vals = list(info["data"].values())
        if layout["type"] in ["struct"]:
            img = struct.pack(layout["format"], *vals)
        elif layout["type"] in ["union"]:
            vals.reverse()
            img = bitstruct.pack(layout["format"], *vals)
            img = int.from_bytes(img, byteorder='big')
        else:
            print("invalid layout type")
            sys.exit(1)

        return img

    def pkg_nor_img(self, info, keys_info):
        layout = self.cmmconf["layout"][info["layout"]]
        header_fmt = layout["format"]
        # do nor code
        raw_img = info["info"]["raw_img"]
        with open(raw_img, 'rb') as f:
            code = f.read()
        img_size = os.path.getsize(raw_img)
        code += b'\0' * (self.align(img_size, 16) - img_size)
        info["data"]["code_crc_ref"] = binascii.crc32(code) & 0xFFFFFFFF
        keylen = layout["code_key_len"]
        ivlen = layout["iv_len"]
        info["data"]["code_len"] = img_size
        header_size = struct.calcsize(header_fmt + 'I16s16s')
        info["data"]["code_ofst"] = header_size
        if info["layout"] in ["nor_img_header_v2"] and keys_info["csig"]:
            info["data"]["hsig_ofst"] = header_size + self.align(img_size, 16)
            info["data"]["hpubkey_ofst"] = info["data"]["hsig_ofst"] + \
                self.align(info["data"]["hsig_len"], 16)
            info["data"]["csig_ofst"] = info["data"]["hpubkey_ofst"] + \
                self.align(info["data"]["hpubkey_len"], 16)
            info["data"]["cpubkey_ofst"] = info["data"]["csig_ofst"] + \
                self.align(info["data"]["csig_len"], 16)
        code_key = secrets.token_hex(keylen)
        info["data"]["code_key"] = bytes.fromhex(code_key)
        # info["data"]["code_key"] = self.drive["hrk2"]
        code_iv = secrets.token_hex(ivlen)
        info["data"]["code_iv"] = bytes.fromhex(code_iv)
        # info["data"]["code_iv"] = bytes.fromhex(self.cmmconf["common"]["iv"])

        ckeys_info = copy.deepcopy(keys_info)
        ckeys_info["key"] = info["data"]["code_key"]
        ckeys_info["iv"] = info["data"]["code_iv"]
        enc = hb_enc(ckeys_info)
        (code_enc, code_cmac) = enc(code)
        info["data"]["code_mac_ref"] = code_cmac
        code_len = len(code_enc)

        # do nor header
        if not info["_data"]:
            self.fill_data(info)
        _header = self.merge_data(info)
        info["_data"] = _header
        keys_info["key"] = self.drive[keys_info["key"]]
        header_iv = secrets.token_hex(ivlen)
        keys_info["iv"] = bytes.fromhex(header_iv)
        # keys_info["iv"] = bytes.fromhex(self.cmmconf["common"]["iv"])

        header_crc32 = binascii.crc32(_header) & 0xFFFFFFFF
        _header_crc32 = struct.pack(f'<{struct.calcsize(header_fmt)}sI',
                                    _header,
                                    header_crc32)
        enc = hb_enc(keys_info)
        (header_enc, header_cmac) = enc(_header_crc32)
        code_fmt = f'<{struct.calcsize(header_fmt) + 4}s16s16s{code_len}s'
        img_data = struct.pack(code_fmt,
                               header_enc,
                               keys_info["iv"],
                               header_cmac,
                               code_enc)

        # write signature
        if info["layout"] in ["nor_img_header_v2"] and keys_info["csig"]:
            sig_len = info["data"]["cpubkey_ofst"] - \
                info["data"]["hsig_ofst"] + \
                info["data"]["cpubkey_len"]
            img_data += b'\0' * sig_len

        sign_info = {"enc": "sign"}
        sign_info["key_file"] = self.conf["conf_dir"] + \
            info["info"]["sign_key"]
        enc = hb_enc(sign_info)
        (r, s) = enc(img_data)
        img_data += r.to_bytes(32, 'big') + s.to_bytes(32, 'big')

        return img_data

    def pkg_common_img(self, info, keys_info):
        layout = self.cmmconf["layout"][info["layout"]]
        if not info["_data"]:
            _data = self.merge_data(info)

            _crc32 = binascii.crc32(_data) & 0xFFFFFFFF
            header_fmt = layout["format"]
            info["_data"] = struct.pack(f'<{struct.calcsize(header_fmt)}sI',
                                        _data,
                                        _crc32)
        if keys_info["key"] not in ["nose"]:
            keys_info["iv"] = bytes.fromhex(self.cmmconf["common"]["iv"])
            keys_info["key"] = self.drive[keys_info["key"]]
            enc = hb_enc(keys_info)
            (data_enc, data_cmac) = enc(info["_data"])
        else:
            data_enc = info["_data"]
            data_cmac = b'\0'

        data_len = len(data_enc)
        img = struct.pack(f'<{data_len}s16s',
                          data_enc,
                          data_cmac)
        return img

    def pkg_cmd_img(self, info, keys_info):
        if not info["_data"]:
            self.fill_data(info)
            if info["data"]["text"]["data"]["load_size"] == 0:
                load_img = info["info"]["raw_img"]
                load_size = os.path.getsize(load_img)
                info["data"]["text"]["data"]["load_size"] = load_size

        return self.pkg_common_img(info, keys_info)

    def pkg_raw_img(self, info, keys_info):
        if not info["_data"]:
            self.fill_data(info)

        return self.pkg_common_img(info, keys_info)

    # handle j6b hscp
    def pkg_hscp_v2(self, info, keys_info):
        layout = self.cmmconf["layout"][info["layout"]]
        train_data = bytes.fromhex(info["train_data"])
        if not info["_data"]:
            self.fill_data(info)
            info["data"]["trn_data_crc"] = binascii.crc32(train_data)

        _data = self.pkg_common_img(info, keys_info)

        data_len = len(_data)
        tr_data_len = layout["train_data_len"]
        img = struct.pack(f'<{data_len}s{tr_data_len}s',
                          _data,
                          bytes.fromhex(info["train_data"]))
        return img

    # handle j6e/p xspicp
    def pkg_hscp_v1(self, info, keys_info):
        layout = self.cmmconf["layout"][info["layout"]]
        train_data = bytes.fromhex(info["train_data"])
        if not info["_data"]:
            self.fill_data(info)
            data_crc32 = binascii.crc32(train_data)
            info["data"]["cfg_param"]["data"]["trn_data_crc"] = data_crc32

        _data = self.pkg_common_img(info, keys_info)

        data_len = len(_data)
        tr_data_len = layout["train_data_len"]
        img = struct.pack(f'<{data_len}s{tr_data_len}s',
                          _data,
                          bytes.fromhex(info["train_data"]))
        return img

    def pkg_img(self, info):
        if self.key_type in ["oscca"]:
            info["info"]["algo"] = "SM4-GCM"
        else:
            info["info"]["algo"] = "AES"
        info["info"]["aad"] = None
        info["_data"] = None
        for key, attr in info["keys"].items():
            if not info["layout"]:
                continue
            # no 0key drivers testkey img
            if self.key_flags in ["testkey"] and attr["key"].endswith("_0"):
                continue
            keys_info = copy.deepcopy(info["info"])
            keys_info.update(attr)
            if info["layout"] in ["nor_img_header_v2", "nor_img_header_v1"]:
                img = self.pkg_nor_img(info, keys_info)
            elif info["layout"] in ["hscp"]:
                img = self.pkg_hscp_v2(info, keys_info)
            elif info["layout"] in ["xspicp"]:
                img = self.pkg_hscp_v1(info, keys_info)
            elif info["layout"] in ["cmd_load"]:
                img = self.pkg_cmd_img(info, keys_info)
            else:
                img = self.pkg_raw_img(info, keys_info)

            img_dir = keys_info["out_dir"] + keys_info["dir_suffix"] + "/"
            img_name = img_dir + keys_info["base_name"] + \
                keys_info["img_suffix"]
            os.makedirs(img_dir, exist_ok=True)
            with open(img_name, "wb") as f:
                f.write(img)
            print("img {} done".format(img_name))

    def pkg_imgs(self, imgs="all"):
        if imgs in ["all"]:
            imgs_list = self.conf["img_lists"].keys()
        elif imgs in self.conf["img_lists"].keys():
            imgs_list = [imgs]
        else:
            print("invalid img -> {}".format(imgs))
            sys.exit()

        print(imgs_list)
        for img in imgs_list:
            self.pkg_img(self.conf["img_lists"][img])

    def add_mac(self, lc, img_name, img_path):
        img_lists = self.conf["img_lists"].keys()
        if img_name not in img_lists:
            print("invalid imgs, just support {}".format(img_lists))
            sys.exit(-1)
        img_info = self.conf["img_lists"][img_name]
        if lc not in img_info["keys"].keys():
            print("just support {}".format(img_info["keys"].keys()))
            sys.exit(-1)

        with open(img_path, 'rb') as f:
            data = f.read()

        if self.key_type in ["oscca"]:
            img_info["info"]["algo"] = "SM4-GCM"
        else:
            img_info["info"]["algo"] = "AES"
        data_len = len(data)
        keys_info = copy.deepcopy(img_info["info"])
        keys_info.update(img_info["keys"][lc])
        keys_info["iv"] = bytes.fromhex(self.cmmconf["common"]["iv"])
        keys_info["key"] = self.drive[keys_info["key"]]
        enc = hb_enc(keys_info)
        (_, data_mac) = enc(data)

        img = struct.pack(f'<{data_len}s16sI',
                          data,
                          data_mac,
                          data_len)

        with open(img_path, 'wb') as f:
            f.write(img)

    def __call__(self, cmd="pkgs", imgs="all"):
        cmds = cmd.split(":")
        if cmds[0] in ["pkgs"]:
            self.pkg_imgs(imgs)
        elif cmds[0] in ["add_mac"]:
            self.add_mac(*cmds[1:], imgs)
        else:
            print("invalid cmd")
            sys.exit(-1)


if __name__ == '__main__':
    if len(sys.argv[1:]) < 3:
        help()
        sys.exit(0)
    cmd = sys.argv[1]
    imgs = sys.argv[2]
    cmd_lists = sys.argv[3:]

    try:
        hb = hb_pack(*cmd_lists)
        hb(cmd, imgs)
    except BaseException as e:
        print("hpack error happen {}".format(e))
        traceback.print_exc()
        help()
