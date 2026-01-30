#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import xml.etree.ElementTree as ET
import os
import struct
import argparse
import zlib
import re

from cryptography.hazmat.primitives import serialization
from cryptography.hazmat.backends import default_backend

file_path_out = 'flash_key.pkg'
ota_key_len = 0


def calculate_crc(file_path):
    crc = 0

    with open(file_path, 'rb') as f:
        while True:
            block = f.read(65536)
            if not block:
                break
            crc = zlib.crc32(block, crc)

    return crc & 0xFFFFFFFF


def calculate_key(file_path):
    with open(file_path, 'rb') as f:
        f_key = f.read()
        backend = default_backend()
        public_raw_key = serialization.load_pem_public_key(f_key, backend)
        key_data = public_raw_key.public_bytes(
            encoding=serialization.Encoding.DER,
            format=serialization.PublicFormat.SubjectPublicKeyInfo
        )
        key_data = key_data[27:]
        return key_data


# 递归函数，将节点的文本内容编码为二进制并写入文件
def write_update_data(element):
    global ota_key_len
    if element.text is not None and 'comment' not in element.attrib:
        if element.tag == "cfg_crc":
            cfg_crc = calculate_crc(file_path_out)
            crc_bytes = struct.pack('<I', cfg_crc)
            with open(file_path_out, 'ab') as file:
                file.write(crc_bytes)
        elif element.tag == "kfile_path":
            ota_key_data = calculate_key(element.text.strip())
            ota_key_len = len(ota_key_data)
            total_length = int(element.get('length'))
            with open(file_path_out, 'ab') as file:
                file.write(ota_key_data)
                file.write(b'\x00' * (total_length - ota_key_len))
        else:
            hex_string = element.text.strip()
            if hex_string.startswith('0x'):
                hex_bytes = bytes.fromhex(hex_string[2:])
                binary_content = bytes(reversed(hex_bytes))
            else:
                binary_content = bytes.fromhex(hex_string)
            with open(file_path_out, 'ab') as file:
                file.write(binary_content)

    for sub_element in element:
        write_update_data(sub_element)


def parse_env(in_file, out_file):
    with open(in_file, 'r', encoding='utf-8') as f:
        content = f.read()

    def replace_match(match):
        env_var = match.group(1)
        return os.environ.get(env_var, f'${{{env_var}}}')

    pattern = re.compile(r'\$\{(.+?)\}')
    new_content = pattern.sub(replace_match, content)

    with open(out_file, 'w', encoding='utf-8') as f:
        f.write(new_content)


# 创建 ArgumentParser 对象
parser = argparse.ArgumentParser(description='Parse XML file.')
parser.add_argument('input_file', help='Input XML file to parse')

# 解析命令行参数
args = parser.parse_args()

# 获取输入文件名
input_file = args.input_file
tmp_file = "./layout_flash_key_tmp.xml"
parse_env(input_file, tmp_file)

# 加载XML文件
tree = ET.parse(tmp_file)
root = tree.getroot()

if os.path.exists(file_path_out):
    os.remove(file_path_out)

    # 调用递归函数开始处理节点树
for child in root:
    write_update_data(child)

if os.path.exists(tmp_file):
    os.remove(tmp_file)

