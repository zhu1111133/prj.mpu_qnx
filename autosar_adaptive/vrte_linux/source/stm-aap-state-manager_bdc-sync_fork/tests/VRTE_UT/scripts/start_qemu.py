#!/usr/bin/env python3
"""
Start qemu target
In order to allow for fast iterations on single tests.
"""

import argparse
from pathlib import Path
import pytatoo
import shutil

def main():
    """ main """
    test_dir = Path.cwd()

    shutil.copy(test_dir.joinpath("qemu-disk.qcow2"), test_dir.joinpath("qemu-disk-tmp.qcow2"))

    qemu = pytatoo.QemuCtrl("qemu-config.json")
    qemu.start()

    input(f"Press 'Enter' to stop Qemu image...")

if __name__ == '__main__':
    main()
