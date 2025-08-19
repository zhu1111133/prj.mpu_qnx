# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Provision of a class for 'copying' files via QCOW2 images on QNX.
"""

import logging
import os
import shutil
import struct

import paramiko

from .file_interface_base import FileInterfaceBase
from .qcow2_config import Qcow2Config
from .machine_config import MachineConfig
from . import utils

logger = logging.getLogger(__name__)
logging.getLogger("paramiko").setLevel(logging.WARNING)


######################################################
# Global Variables
######################################################

# Variables we need for the image creation
PARTITION_SIZE_IN_MB = 512
# values reverse engineered from QNX fdisk...
SECTORSPERTRACK = 32
HEADS = 64


class FileInterfaceQcow2Qnx(FileInterfaceBase):
    """
    File interface for "downloading & uploading" files via QCOW2 images on QNX.

    This file interface creates an image with all files to be uploaded
    to the target. The image is created upon the do_upload call.

    Note that this class is given an output directory for the image, where the image
    will be available as disk.qcow2. Intermediate files like the generated .bld files
    are kept under the output directory for debugging purposes.
    """

    def __init__(self, machine_config: MachineConfig, qcow2_config: Qcow2Config):
        super().__init__()
        # Expand configs into this class to improve readability
        self.name = machine_config.name
        self.ip = machine_config.ip
        # mkqnx6fsimg required to make the qnx image
        self.mkqnx6fsimg_path = os.path.join(qcow2_config.qnx_host_dir, "usr/bin/mkqnx6fsimg")
        # Directory where we want to put the images
        self.image_output_dir = qcow2_config.image_output_dir

    def do_upload(self):
        self._assert_all_remote_paths_unique()
        os.makedirs(self.image_output_dir, exist_ok=True)

        # Create the build file
        build_file_path = os.path.join(self.image_output_dir, "qnx6fs.bld")
        with open(build_file_path, "w") as build_file:
            build_file.write(f"[num_sectors={self.__class__._get_num_sectors(PARTITION_SIZE_IN_MB)}]\n")
            build_file.write("[-optional]\n")
            list_of_dirs = sorted(self.create_dir_entries)
            for dir in list_of_dirs:
                build_file.write(f"[uid=0 gid=0 type=dir dperms=0755] {dir}\n")
            for file in self.upload_file_entries:
                build_file.write(f"[uid=0 gid=0 perms=0777] {file[1]}={file[0]}\n")

        # Now create the image...
        # ... rootfs.img
        rootfs_file_path = os.path.join(self.image_output_dir, "rootfs.img")
        utils.run_cmd(f"{self.mkqnx6fsimg_path} {build_file_path} {rootfs_file_path}".split(" "))
        # ... disk.img
        # TODO: Can't we use qnx's diskimage utility?
        raw_img_file_path = os.path.join(self.image_output_dir, "disk.img")
        with open(raw_img_file_path, "wb") as disk_img_file:
            disk_img_file.write(__class__._get_mbr(PARTITION_SIZE_IN_MB))
            with open(rootfs_file_path, 'rb') as rootfs_file:
                shutil.copyfileobj(rootfs_file, disk_img_file)
        # ... disk.qcow2
        qcow2_img_file_path = os.path.join(self.image_output_dir, "disk.qcow2")
        qemu_img = "/usr/bin/qemu-img"
        utils.run_cmd(f"{qemu_img} convert -f raw -O qcow2 {raw_img_file_path} {qcow2_img_file_path}".split(" "))
        # The raw img files take up too much space, we can remove them now
        os.remove(rootfs_file_path)
        os.remove(raw_img_file_path)

    @classmethod
    def _get_num_sectors(cls, partition_size_in_mb):
        """Given a partition size, return the disk's no. of sectors."""
        partition_size_sectors = (partition_size_in_mb * 2048) // \
                                 (SECTORSPERTRACK * HEADS) * (SECTORSPERTRACK * HEADS) - SECTORSPERTRACK
        return partition_size_sectors

    @classmethod
    def _get_chs_bytes(cls, lba):
        """
        Calculate cylinder, heads and sector bytes for mbr.

        Args: lba
        Returns: heads (int), sectors (int), cylinders (int)
        """
        sectors = (lba % SECTORSPERTRACK) + 1
        heads = (lba // SECTORSPERTRACK) % HEADS
        cylinders = (lba // SECTORSPERTRACK) // HEADS
        return heads, sectors | ((cylinders >> 8) << 6), cylinders & 0xff

    @classmethod
    def _get_mbr(cls, partition_size_in_mb):
        """Given a partition size, return a matching MBR."""
        # TODO: Use disk-image instead
        sectors = cls._get_num_sectors(partition_size_in_mb)
        # mbr is here 1st sector + remaining sectors per track before first partition starts
        mbr = bytearray(b'\x00' * 512 * SECTORSPERTRACK)
        # partition entry
        h_start, s_start, c_start = cls._get_chs_bytes(SECTORSPERTRACK)
        h_end, s_end, c_end = cls._get_chs_bytes(SECTORSPERTRACK + sectors - 1)
        struct.pack_into('<BBBBBBBBII', mbr, 446,
                         0,                          # boot-flag (0x80)
                         h_start, s_start, c_start,  # head, sector, cylinder
                         177,                        # partition type
                         h_end, s_end, c_end,        # head, sector, cylinder
                         SECTORSPERTRACK,            # start sector
                         sectors)                    # size in sectors
        # MBR signature
        struct.pack_into('<BB', mbr, 510, 0x55, 0xaa)
        return mbr
