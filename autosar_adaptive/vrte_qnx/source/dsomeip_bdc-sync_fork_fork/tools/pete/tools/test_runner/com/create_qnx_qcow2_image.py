########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
########################################################################################################################

# This script is executed in the CX pipline.

import os
import shutil
import struct

# values reverse engineered from QNX fdisk...
SECTORSPERTRACK = 32
HEADS = 64

def calculate_num_sectors(partitionSizeInMb):
    partition_size_sectors = (partitionSizeInMb * 2048) // (SECTORSPERTRACK * HEADS) * (SECTORSPERTRACK * HEADS) - SECTORSPERTRACK
    return partition_size_sectors

def calculate_chs_bytes(lba):
    """ calculate cylinder, heads and sector bytes for mbr
    Args: lba
    Returns: heads (int), sectors (int), cylinders (int)
    """
    sectors = (lba % SECTORSPERTRACK) + 1
    heads = (lba // SECTORSPERTRACK) % HEADS
    cylinders = (lba // SECTORSPERTRACK) // HEADS
    return heads, sectors | ((cylinders >> 8) << 6), cylinders & 0xff

def generate_mbr(partition_size_sectors):
    """ generate a MBR header structure
    Args: partition_size_sectors (int): partition size in sectors
    Returns: struct: the generated MBR
    """
    # mbr is here 1st sector + remaining sectors per track before first partition starts
    mbr = bytearray(b'\x00' * 512 * SECTORSPERTRACK)
    # partition entry
    h_start, s_start, c_start = calculate_chs_bytes(SECTORSPERTRACK)
    h_end, s_end, c_end = calculate_chs_bytes(SECTORSPERTRACK + partition_size_sectors - 1)
    print('head start: {}, head end: {}'.format(h_start, h_end))
    print('sector start: {}, sector end: {}'.format(s_start, s_end))
    print('cylinder start: {}, cylinder end: {}'.format(c_start, c_end))
    struct.pack_into('<BBBBBBBBII', mbr, 446,
                     0,                          # boot-flag (0x80)
                     h_start, s_start, c_start,  # head, sector, cylinder
                     177,                        # partition type
                     h_end, s_end, c_end,        # head, sector, cylinder
                     SECTORSPERTRACK,            # start sector
                     partition_size_sectors)     # size in sectors
    # MBR signature
    struct.pack_into('<BB', mbr, 510, 0x55, 0xaa)
    return mbr

###### PUBLIC PART FOLLOWS

# TODO prerequisties for this to work - make apparent
# /usr/bin/qemu-img is present i.e. qemu is installed locally
def create_qnx_qcow2_image(partitionSizeInMb, build_filename, disk_image_filename_qcow2, qnx_sdk_path, qemu_img="/usr/bin/qemu-img"):
    print('partition size in MiB is:', partitionSizeInMb)

    # calculate size in sectors
    partition_size_sectors = calculate_num_sectors(partitionSizeInMb)
    print('partition size in sectors is:', partition_size_sectors)

    # run mkqnx6fsimg image creating util
    print('run image creation using mkqnx6fsimg')
    rootfs_image_filename = "rootfs.img"
    # TODO using internal knowledge about qnx sdk here
    mkqnx6fsimg = qnx_sdk_path + "/host/linux/x86_64/usr/bin/mkqnx6fsimg"
    # TODO same here
    variable = "export QNX_TARGET="+ qnx_sdk_path + "/target/qnx7"
    result = os.system('{} && {} {} {}'.format(variable, mkqnx6fsimg, build_filename, rootfs_image_filename))
    print('mkqnx6fsimg returned value:', result)
    if result != 0: return False

    disk_image_filename = "disk.img"
    print('creating disk image file:', disk_image_filename)

    # build mbr header
    mbr = generate_mbr(partition_size_sectors)

    # write disk img
    print('writing data to disk image file')
    with open(disk_image_filename, 'wb') as disk_image_handle:
        disk_image_handle.write(mbr)
        with open(rootfs_image_filename, 'rb') as rootfs_handle:
            shutil.copyfileobj(rootfs_handle, disk_image_handle)

    # convert disk image to qcow2 image
    print('run disk image conversion to qcow2 image')

    if not os.path.isfile(qemu_img):
        raise Exception(qemu_img + " not found. Install qemu locally for instance via apt-get")
    result = os.system('"{}" convert -f raw -O qcow2 {} {}'.format(qemu_img, disk_image_filename, disk_image_filename_qcow2))
    print('qemu-img returned value:', result)
    os.remove(rootfs_image_filename)
    os.remove(disk_image_filename)
    if result != 0: return False
    return True
