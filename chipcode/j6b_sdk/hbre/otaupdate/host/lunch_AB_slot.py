#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import os
import sys
import json
import subprocess
import getopt


def usage():
    print("Usage: lunch_AB_slot.py [-e emmc_disk_image_path]")
    print("       [-n nor_disk_image_path]")
    print("       [-p parsed_partition_table_path]")
    print("       [-q qemu-system-aarch64_path]")


def parse_conf(config_path) -> dict:
    if os.path.isfile(config_path):
        with open(config_path, 'r') as ff:
            conf_d = json.load(ff)
        return conf_d['nor']
    else:
        print("partition table file {} error".format(config_path))
        sys.exit(-1)


def check_qemu(qemu_path):
    qemu_version = [
        qemu_path, "--version"
    ]
    done_proc = subprocess.run(
        qemu_version, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if done_proc.returncode != 0:
        print("qemu path {} error".format(qemu_version))
        sys.exit(-1)


def check_disk(img_path):
    if not os.path.isfile(img_path):
        print("disk image path {} error".format(img_path))
        sys.exit(-1)


def get_current_slot(nor_conf, nor_disk):
    boot_control = "./hrut_boot_control"
    boot_control_v = [
        boot_control, "--help"
    ]
    done_proc = subprocess.run(
        boot_control_v, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if done_proc.returncode != 0:
        print("boot_control tool {} error".format(boot_control))
        sys.exit(-1)
    get_slog = [
        boot_control,
        "-g",
        "-p", nor_disk,
        "-o", str(nor_conf['misc']['start']),
        "-l", str(nor_conf['misc']['size'])
    ]
    done_proc = subprocess.run(
        get_slog, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    return int(done_proc.stdout)


def boot_qemu(nor_conf, qemu_path, nor_disk, emmc_disk):
    slot = get_current_slot(nor_conf, nor_disk)
    if slot == 0:
        ab_suffix = "_a"
    elif slot == 1:
        ab_suffix = "_b"
    else:
        print("get AB slot error: {}".format(slot))
        sys.exit(-1)
    with open(nor_disk, 'rb') as f_d:
        for part_name, part_conf in nor_conf.items():
            if not part_name.endswith(ab_suffix):
                continue
            with open(part_name[:-2] + ".img", 'wb') as f_p:
                f_d.seek(part_conf['start'])
                f_p.write(f_d.read(part_conf['size']))

    boot_qemu_cmd = [
        qemu_path,
        "-M hobot-sigi-virt,secure=true,virt=on,emmc=on -m 4G -display none",
        "-bios", "bl31.img",
        "-device", "loader,addr=0x1002000000,file=optee.img",
        "-device", "loader,addr=0x100b200000,file=uboot.img",
        "-drive", "file={},format=raw,if=none".format(emmc_disk),
        "-serial", "stdio",
        "-monitor", "tcp:localhost:1234,server,nowait"
    ]
    print(' '.join(boot_qemu_cmd))
    if os.system(' '.join(boot_qemu_cmd)):
        print(f"run qemu boot command failed: {' '.join(boot_qemu_cmd)}")
        sys.exit(-1)


if __name__ == '__main__':
    try:
        opts, args = getopt.getopt(sys.argv[1:], "hq:p:n:e:", ["help"])
    except getopt.GetoptError:
        usage()
        sys.exit(1)
    for opt, arg in opts:
        if opt in ("-h", "--help"):
            usage()
            sys.exit(0)
        elif opt == "-p":
            nor_conf = parse_conf(arg)
        elif opt == "-q":
            qemu_path = arg
            check_qemu(qemu_path)
        elif opt == "-n":
            nor_disk = arg
            check_disk(nor_disk)
        elif opt == "-e":
            emmc_disk = arg
            check_disk(emmc_disk)
        else:
            usage()
            sys.exit(1)

    boot_qemu(nor_conf, qemu_path, nor_disk, emmc_disk)
