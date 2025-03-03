#!/usr/bin/env python3
import json
import os
import struct
import sys
import traceback
from collections import OrderedDict

# [ <item name>, <addr 512info location>,
# <pattern in gpt.conf>, <size 512info location> ]
# mbrParts covers emmc and nor images
mbrParts = [
    ["cold_spl", 4, "${HR_UBOOT_SPL_NAME}", 8],
    ["ddr_param", 11, "${HR_DDR_IMAGE_NAME}", 15],
    ["uboot", 33, "${UBOOT_PARTITION_NAME}.bin", 34],
    ["ubootbak", 36, "${UBOOT_PARTITION_NAME}.bin+BAK1", 37],
    ["uboot_b", 36, "${UBOOT_PARTITION_BAK_NAME}.img", 37],
    ["warm_spl", 42, "${HR_UBOOT_WARM_SPL_NAME}", 43],
    ["bpu_devid", 49, "bpu", -52],
    ["bpu_rsakey", 54, "bpu", -57],
    ["bpu_img", 59, "${HR_BPU_IMAGE_NAME}", 62],
    ["bl31", 64, "${HR_BL31_IMAGE_NAME}", 67]
]

# mbrNandParts Covers nand images
mbrNandParts = [
    ["cold_spl", 4, "${HR_UBOOT_SPL_NAME}", 8],
    ["cold_splbak1", 5, "${HR_UBOOT_SPL_NAME}+BAK1", -8],
    ["cold_splbak2", 6, "${HR_UBOOT_SPL_NAME}+BAK2", -8],
    ["cold_splbak3", 7, "${HR_UBOOT_SPL_NAME}+BAK3", -8],
    ["ddr_param", 11, "${HR_DDR_IMAGE_NAME}", 15],
    ["ddr_parambak1", 12, "${HR_DDR_IMAGE_NAME}+BAK1", 16],
    ["ddr_parambak2", 13, "${HR_DDR_IMAGE_NAME}+BAK2", 17],
    ["ddr_parambak3", 14, "${HR_DDR_IMAGE_NAME}+BAK3", 18],
    ["uboot", 33, "${HR_UBOOT_IMAGE_NAME}", 34],
    ["ubootbak", 36, "${UBOOT_PARTITION_GOLDEN_NAME}", 37],
    ["warm_spl", 42, "${HR_UBOOT_WARM_SPL_NAME}", 43],
    # ["warm_splbak1", 42, "${HR_UBOOT_WARM_SPL_NAME}+BAK1", 43],
    # ["warm_splbak2", 42, "${HR_UBOOT_WARM_SPL_NAME}+BAK2", 43],
    # ["warm_splbak3", 42, "${HR_UBOOT_WARM_SPL_NAME}+BAK3", 43],
    ["bpu_devid", 49, "bpu", -52],
    ["bpu_rsakey", 54, "bpu", -57],
    ["bpu_img", 59, "bpu", -62],
    ["bl31", 64, "${HR_BL31_IMAGE_NAME}", 67],
    # ["bl31", 64, "bootloader/${BL31_IMAGE_NAME_BAK}", 67]
]


def resolveJson(path):
    file = open(path, "rb")
    fileJson = json.load(file, object_pairs_hook=OrderedDict)
    tmp_list = list(fileJson.values())
    return tmp_list


def bootInfoOutput():
    result = resolveJson(dtb_header_path)
    i = 0
    for i in range(len(result)):
        result[i] = int(result[i], 16)

    return result


def bootloaderInfoOutput():
    result = resolveJson(dtb_file_out_path)
    return result


def getFileSize(filePath):
    fsize = os.path.getsize(filePath)
    return fsize


def addCheckSum(filename):
    file_object = open(filename, 'rb')
    file_content = file_object.read()
    file_object.close()

    sum = 0
    for c in file_content:
        if isinstance(c, int):
            sum += c
        else:
            sum += ord(c)
    return sum


def parse_conf(conf_d):
    partition_img_dic = {}
    for part, attr in conf_d.items():
        if not attr['components']:
            continue
        if not attr['in_disk']:
            continue
        start = attr['start']
        for child_image in attr['components']:
            c_img = {}  # c_img-->child part
            c_img_path = child_image.split(':')[0]
            c_img_size = int(child_image.split(':')[1][:-1])  # remove uint s
            c_img['image'] = c_img_path.split('+')[0]
            c_img['start'] = start
            c_img['size'] = c_img_size
            c_part_key = c_img_path.split("/")[-1]
            partition_img_dic[c_part_key] = c_img
            start += c_img_size
        if attr['dual_boot']:
            d_part = {}  # d_part-->dual part
            d_part.update(c_img)
            d_part_path = c_img_path.split('/')
            d_part_path[2] = part + \
                os.getenv('BAK_PARTITION_NAME_SUFFIX') + ".img"
            c_part_key = d_part_path[2]
            d_part['start'] = start
            partition_img_dic[c_part_key] = d_part
            start += c_img_size
    return partition_img_dic


def create_mbr(conf_d, destname):
    bootInfoContent = [0]*128
    boardid = os.getenv('HR_BOARD_ID')
    bootmode = os.getenv('HR_BOOT_MODE')
    blk_sz = int(os.getenv('BLK_SZ'))
    uboot_load_addr = os.getenv("HR_UBOOT_IMAGE_LOAD_ADDR")
    if (boardid is None or boardid == ""):
        boardid = "0"
    build_type = os.getenv('HR_TARGET_PROJECT')
    prefixdir = os.getenv('TARGET_DEPLOY_DIR')
    if prefixdir is None or prefixdir == "":
        prefixdir = "."

    bootInfoContent[0] = 0x43495248  # manu_id HRIC
    bootInfoContent[1] = 0x31413258  # chip_id X2A
    bootInfoContent[2] = 0x20200113  # fw_ver 20200113
    bootInfoContent[3] = 0x00000000  # info_csum
    bootInfoContent[10] = 0x80000000  # boot_loadaddr

    parts = mbrNandParts if bootmode == "nand" else mbrParts
    imageParts = parse_conf(conf_d)
    for curPart in parts:
        key = os.path.expandvars(curPart[2])
        img_obj = imageParts.get(key)
        if img_obj is not None:
            partOffset = img_obj['start'] * blk_sz
            partSize = img_obj['size'] * blk_sz

            if curPart[0] == 'cold_spl':
                spl_off = partOffset

            # adding address of component
            bootInfoContent[curPart[1]] = partOffset
            if curPart[3] > 0:
                # adding size of component
                fn = prefixdir + '/' + img_obj['image']

                if os.path.exists(fn):
                    curName = fn.split('/')[-1]
                    if ('warm' in curName) or \
                        ((os.getenv('HR_TARGET_MODE') == 'quickboot') and
                         ('bl31' in curName)):
                        bootInfoContent[curPart[3]] = getFileSize(fn)
                    else:
                        bootInfoContent[curPart[3]] = partSize
                    bootInfoContent[curPart[3] + 1] = addCheckSum(fn)
                else:
                    print("{} not exist".format(fn))
        else:
            print("{} not found in gpt.conf!".format(curPart[0]))

    bootInfoContent[45] = int("0x" + uboot_load_addr, 16)  # other_laddr
    # bootInfoContent[46] = 0x00000000  # qspi_cfg
    fast_spl = os.getenv("ENABLE_FAST_SPL")
    # mbr offset 47*4
    # bit24: 0 means this filed is invalid, 1 meands valid
    # bit20: 1 means 4 bus width, 0 means 8 bus width
    # bit[0-3]: divider, mclk = 192M / (divider + 1) / 2
    # bit[4-7]: Fixed value 7
    if fast_spl == 'true':
        bootInfoContent[47] = 0x01100071  # emmc_cfg
    else:
        bootInfoContent[47] = 0x01100073  # emmc_cfg
    bootInfoContent[48] = int("0x"+boardid, 16)  # board_id

    # avb 2.0 flag
    ifAVB = os.getenv("HR_AVB_DM")
    if ifAVB == 'avb_dm' or ifAVB == 'kernel':
        text = bytes("bva", 'UTF-8')
        hexstring = text.hex()
        bootInfoContent[69] = int(hexstring, 16)

    # spl decrypt or verify uboot, bl31 and bpu
    encrypt_flag = os.getenv("HR_ENCRYPT_FLAG")
    verify_flag = os.getenv("HR_VERITY_FLAG")
    bootInfoContent[70] = 0x0
    if encrypt_flag == 'true':
        bootInfoContent[70] = bootInfoContent[70] | 0x1

    if verify_flag == 'true':
        bootInfoContent[70] = bootInfoContent[70] | (0x1 << 4)

    # spl info
    name = os.getenv('HR_UBOOT_SPL_NAME')
    # if build_type == "x2":
    #     fn = prefixdir + "/sbl/" + name
    # else:
    fn = os.getenv('HR_SRC_SPL_DIR') + "/" + name
    if os.path.exists(fn):
        bootInfoContent[8] = ((getFileSize(fn) + 511)//512) * 512
        bootInfoContent[9] = addCheckSum(fn)    # spl info
        # To cope with SPL size, nand with 128 KiB erase block
        # need to fix backup SPL locations
        if bootmode == "nand" and blk_sz == 2048:
            bootInfoContent[5] = spl_off + (1 * 0x20000)
            bootInfoContent[6] = spl_off + (2 * 0x20000)
            bootInfoContent[7] = spl_off + (3 * 0x20000)

    # BPU info
    name = os.getenv('HR_BPU_IMAGE_NAME')
    fn = os.getenv('DEPLOY_PARTITION_BPU_DIR') + "/" + name
    if os.path.exists(fn):
        bootInfoContent[62] = ((getFileSize(fn) + 511)//512) * 512
        bootInfoContent[63] = addCheckSum(fn)
        print(fn, bootInfoContent[59], bootInfoContent[62])

    # ddr info
    # if build_type == "x2":
    #     ddr_name_prefix = os.getenv('DDR_NAME_PREFIX')
    #     fn = prefixdir + "/ddr/" + "imem_1D.bin"
    #     bootInfoContent[15] = ((getFileSize(fn) + 511)//512) * 512
    #     bootInfoContent[17] = addCheckSum(fn)
    #     fn = prefixdir + "/ddr/" + ddr_name_prefix + "_dmem_1D.bin"
    #     bootInfoContent[16] = ((getFileSize(fn) + 511)//512) * 512
    #     bootInfoContent[18] = addCheckSum(fn)
    #     fn = prefixdir + "/ddr/" + "imem_2D.bin"
    #     bootInfoContent[23] = ((getFileSize(fn) + 511)//512) * 512
    #     bootInfoContent[25] = addCheckSum(fn)
    #     fn = prefixdir + "/ddr/" + ddr_name_prefix + "_dmem_2D.bin"
    #     bootInfoContent[24] = ((getFileSize(fn) + 511)//512) * 512
    #     bootInfoContent[26] = addCheckSum(fn)

    # old mbr
    bootInfoContent[112] = 0xFEEE0001
    bootInfoContent[113] = 0x0001FFFF
    bootInfoContent[114] = 0xEC420000
    bootInfoContent[115] = 0x00000002
    bootInfoContent[127] = 0xAA550000

    sum = 0
    i = 0
    for i in range(69):
        # bootInfoContent[i] = int(bootInfoContent[i])
        bootInfoContent[125] = bootInfoContent[i] >> 24
        sum += (bootInfoContent[125] & 0xff)
        bootInfoContent[125] = bootInfoContent[i] << 8
        bootInfoContent[125] = bootInfoContent[125] >> 24
        sum += (bootInfoContent[125] & 0xff)
        bootInfoContent[125] = bootInfoContent[i] << 16
        bootInfoContent[125] = bootInfoContent[125] >> 24
        sum += (bootInfoContent[125] & 0xff)
        bootInfoContent[125] = bootInfoContent[i] << 24
        bootInfoContent[125] = bootInfoContent[125] >> 24
        sum += (bootInfoContent[125] & 0xff)
        bootInfoContent[125] = 0
    bootInfoContent[3] = sum

    file_produced0 = open(destname, 'wb')
    for i in range(len(bootInfoContent)):
        file_produced0.write(struct.pack('I', bootInfoContent[i]))

    file_produced0.close()

    print(destname, " make success")


dtb_header_path = r"dtb_header.json"
dtb_file_out_path = r"dtb_file_out.json"
bootInfoContent = [0]*128

if __name__ == '__main__':
    print("done")
