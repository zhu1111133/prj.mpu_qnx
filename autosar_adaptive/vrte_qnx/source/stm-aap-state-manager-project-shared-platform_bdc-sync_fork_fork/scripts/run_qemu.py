#!/usr/bin/env python3


import sys, os
from pytatoo.target.qemu_ctrl import QemuCtrl
from pytatoo.variants import Variants
import json
from pathlib import Path

'''
This script ONLY supports to start Qemu with BT image
'''
def main():
    if (len(sys.argv) < 2) or (not sys.argv[1] in ['linux', 'qnx']):
        print(f'---- Usage: {sys.argv[0]} [linux|qnx]')
        print(f'---- Example: {sys.argv[0]} qnx')
        return

    # Load settings from bt.json
    with open(f'_build/{sys.argv[1]}_bt/_bt' + '/bt.json') as file:
        config = json.load(file)
        domain = config['domain']
        variant = config['variant']

    variant_path = os.environ.get('VARIANTDATAPACKAGENAME', f'_build/{sys.argv[1]}_bt/_sys_variants')

    # Load variant data from profiles path and read the variant data from the given path.This information is needed by Qemu_ctr
    variants: Variants = Variants()
    variants.load_from_profiles_path(
        profiles_path=Path(variant_path),
        variant=variant,
        domain=domain
    )

    qemu_config = f'_build/{sys.argv[1]}_bt/_bt/qemu-config.json'
    qemu = QemuCtrl(qemu_config)
    qemu.start()

    input("Press Enter to terminate QEMU ...")

if __name__ == '__main__':
    main()
