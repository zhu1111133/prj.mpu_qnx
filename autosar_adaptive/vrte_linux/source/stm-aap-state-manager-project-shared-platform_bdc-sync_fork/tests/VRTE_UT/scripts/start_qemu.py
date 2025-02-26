#!/usr/bin/env python3
"""
Start qemu target
In order to allow for fast iterations on single tests.
"""

from pathlib import Path
import pytatoo
import shutil

def main():
    """ main """
    shutil.copy(Path.cwd().joinpath("qemu-disk.qcow2"), Path.cwd().joinpath("qemu-disk-ut.qcow2"))

    qemu = pytatoo.QemuCtrl("qemu-config.json")
    qemu.start()

    input(f"Press 'Enter' to stop Qemu image...")

if __name__ == '__main__':
    main()
