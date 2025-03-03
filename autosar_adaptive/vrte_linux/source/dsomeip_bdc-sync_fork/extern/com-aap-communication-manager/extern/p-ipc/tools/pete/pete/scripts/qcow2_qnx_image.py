# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************
"""
Module with CLI (without arguments) to...
- create a qnx image with a functional boot partition

Python port of the legacy bash scripts with some improvements.
"""

import getpass
import os
from subprocess import run
import sys


# Stub required due to auto-format
if True:
    # We import pete as a package relative to this script's directory
    script_dir = os.path.dirname(__file__)
    pete_dir = os.path.abspath(os.path.join(script_dir, "..", ".."))
    sys.path.append(pete_dir)
    from pete.lib.token_replacer import TokenReplacer
    from pete.lib import utils


SCRIPT_DIR = os.path.dirname(__file__)
# OLD_SCRIPTS_DIR = os.path.join(SCRIPT_DIR, "legacy")
# QEMU_TARGET_SCRIPT = os.path.join(OLD_SCRIPTS_DIR, "qemu-target.sh")

# TODO: Cannot NFS mount into /home
# IMAGE_DIR = os.path.join(os.environ["HOME"], ".pete/vm/qnx_vm_x86_64/os_image")
IMAGE_DIR = os.path.join("/export/vm/qnx_vm_x86_64/os_image")
BACKING_IMG_FILE_PATH = os.path.join(IMAGE_DIR, "disk.img")
BACKING_QCOW2_FILE_PATH = os.path.join(IMAGE_DIR, "disk.qcow2")
DEFAULT_IP_ADDRESS = "192.168.111.10"

# CHS Formula : heads * sectors_per_track * cylinders * bytes_per_sector = size
# SECTORS_PER_TRACK = 32
# HEAD = 64
# BYTES_PER_SECTOR is 512 by default and not set in img.cfg

# Sizes are given in MiB
BOOT_PART_SIZE = 16
FILE_PART_SIZE = 512

boot_part_sectors = BOOT_PART_SIZE * 32 * 64
file_part_sectors = FILE_PART_SIZE * 32 * 64
cylinders = BOOT_PART_SIZE + FILE_PART_SIZE + 1  # Not sure if the + 1 is right...


def create_disk_image():
    QNX_TARGET_DIR = os.environ["QNX_TARGET"]
    QNX_TARGET_ARCH_DIR = os.path.join(QNX_TARGET_DIR, "x86_64")
    QNX_KERNEL = os.path.join(QNX_TARGET_ARCH_DIR, "boot/sys/procnto-smp-instr")

    build_file_tokens = {
        "${qnx_kernel}": QNX_KERNEL,
        "${qnx_target_dir}": QNX_TARGET_DIR,
        "${qnx_target_arch_dir}": QNX_TARGET_ARCH_DIR,
        "${ip_address}": DEFAULT_IP_ADDRESS,
        "${boot_part_sectors}": str(boot_part_sectors),
        "${file_part_sectors}": str(file_part_sectors),
        "${cylinders}": str(cylinders),
    }

    """Create disk image containing an OS partition and a file partition."""
    os.makedirs(IMAGE_DIR, exist_ok=True)
    token_replacer = TokenReplacer(build_file_tokens)
    ##############################
    # Create the OS boot partition
    ##############################
    # build file for mkifs (os image filesystem)
    with open(os.path.join(SCRIPT_DIR, "boot_qnx_7_1.bld.in")) as file:
        build_file_string = file.read()
    build_file_string = token_replacer.replaceInString(build_file_string)
    build_file_path = os.path.join(IMAGE_DIR, "boot.bld")
    with open(build_file_path, "w") as file:
        file.write(build_file_string)
    boot_bin_file_path = os.path.join(IMAGE_DIR, "boot.bin")
    token_replacer.insertEntry("${boot_bin_file_path}", boot_bin_file_path)
    utils.run_cmd(f"mkifs {build_file_path} {boot_bin_file_path}".split(" "))
    # build file for mkqnx6fsimg (boot partition)
    with open(os.path.join(SCRIPT_DIR, "boot_part.bld.in")) as file:
        build_file_string = file.read()
    build_file_string = token_replacer.replaceInString(build_file_string)
    build_file_path = os.path.join(IMAGE_DIR, "boot_part.bld")
    with open(build_file_path, "w") as file:
        file.write(build_file_string)
    boot_partition_file_path = os.path.join(IMAGE_DIR, "boot_part.img")
    token_replacer.insertEntry("${boot_partition_file_path}", boot_partition_file_path)
    run(f"mkqnx6fsimg {build_file_path} {boot_partition_file_path}".split(" "))
    ##############################
    # Create the file partition
    ##############################
    # build file for mkqnx6fsimg (file partition)
    with open(os.path.join(SCRIPT_DIR, "file_part.bld.in")) as file:
        build_file_string = file.read()
    build_file_string = token_replacer.replaceInString(build_file_string)
    build_file_path = os.path.join(IMAGE_DIR, "file_part.bld")
    with open(build_file_path, "w") as file:
        file.write(build_file_string)
    file_partition_file_path = os.path.join(IMAGE_DIR, "file_part.img")
    token_replacer.insertEntry("${file_partition_file_path}", file_partition_file_path)
    run(f"mkqnx6fsimg {build_file_path} {file_partition_file_path}".split(" "))
    ##############################
    # Create the image
    ##############################
    # cfg file for diskimage
    with open(os.path.join(SCRIPT_DIR, "img.cfg.in")) as file:
        cfg_file_string = file.read()
    cfg_file_string = token_replacer.replaceInString(cfg_file_string)
    cfg_file_path = os.path.join(IMAGE_DIR, "img.cfg")
    with open(cfg_file_path, "w") as file:
        file.write(cfg_file_string)
    bootstrap_file_path = os.path.join(QNX_TARGET_ARCH_DIR, "boot/sys/ipl-diskpc1")
    run(f"diskimage -o {BACKING_IMG_FILE_PATH} -c {cfg_file_path} -b {bootstrap_file_path}".split(" "))
    ##############################
    # Convert to qcow2 and create a backing file
    ##############################
    run(f"qemu-img convert -f raw -O qcow2 {BACKING_IMG_FILE_PATH} {BACKING_QCOW2_FILE_PATH}".split(" "))
    # TODO: No backing file yet, we use the original one atm
    # run(f"qemu-img create -f qcow2 -b {BACKING_IMG_FILE_PATH} {BACKING_QCOW2_FILE_PATH}".split(" "))
    ###############################
    # Remove big intermediate files
    ###############################
    for file_path in [boot_bin_file_path, boot_partition_file_path, file_partition_file_path, BACKING_IMG_FILE_PATH]:
        os.remove(file_path)


if __name__ == "__main__":
    create_disk_image()
