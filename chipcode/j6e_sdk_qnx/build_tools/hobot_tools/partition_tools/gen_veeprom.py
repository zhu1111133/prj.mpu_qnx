#!/usr/bin/env python3
import os
import sys
import shutil
import logging


logging.basicConfig(format='{}:%(levelname)s:%(message)s'.format(
    sys.argv[0]), level='ERROR')


def gen_veeprom_img(part_name, attr):
    blk_sz = int(os.getenv('BLK_SZ'))
    rootfs_type = os.getenv('HR_ROOTFS_TYPE')
    ota_update_mode = os.getenv('HR_OTA_UPDATE_MODE')
    veeprom_path = os.getenv('DEPLOY_PARTITION_VEEPROM_DIR')
    part_name = os.getenv('VEEPROM_PARTITION_NAME')
    veeprom = veeprom_path + "/" + part_name + ".img"
    size = attr['size']
    if os.path.exists(veeprom_path):
        shutil.rmtree(veeprom_path)
    os.mkdir(veeprom_path)
    with open(veeprom, 'wb') as f:

        # create veeprom.img
        f.seek(size * blk_sz - 1)
        f.write(bytes([0]))

        # write default upmode
        f.seek(29)
        if ota_update_mode == "AB":
            f.write(b"AB")
        elif ota_update_mode == "golden":
            f.write(b"golden")
        else:
            logging.error("HR_OTA_UPDATE_MODE setting error!")
            sys.exit()

        # write rootfs type
        if rootfs_type == "ubuntu":
            f.seek(137)
            f.write(b"UBTU")

        # Initialize other default values
        # reset_reason normal
        f.seek(9)
        f.write(b"normal")

        # countflag on
        f.seek(131)
        f.write(bytes([1]))

        # reset_count 0
        f.seek(38)
        f.write(bytes([0]))

        # upflage 13
        f.seek(8)
        f.write(bytes([13]))

        # partstatus 0
        f.seek(37)
        f.write(bytes([0]))

        # continue_up 0
        f.seek(136)
        f.write(bytes([0]))

        if os.getenv('COUNT_STORE_MODE') == "pmu":
            f.seek(38)
            f.write(bytes([69]))
    print("veeprom make success")

if __name__ == '__main__':
    gen_veeprom_img()
