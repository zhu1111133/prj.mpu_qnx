"""
Start UT | CT | BT qemu image
In order to allow for fast iterations on single tests.
"""

import argparse
from pathlib import Path
import pytatoo
import shutil


def main():
    """ main """
    parser = argparse.ArgumentParser(description='Process some integers.')
    parser.add_argument('image', choices=['ut', 'ct', 'bt', 'bm'])

    args = parser.parse_args()

    # Setup report dir for qemu.log
    report_dir = Path.cwd().joinpath("_test_reports")
    report_dir.mkdir(exist_ok=True)
    report_dir = report_dir.joinpath(f"_{args.image}_reports")
    report_dir.mkdir(exist_ok=True)

    # Create copy of disk image
    test_dir = Path.cwd().joinpath(f"_{args.image}")
    shutil.copy(test_dir.joinpath("qemu-disk.qcow2"),
                test_dir.joinpath("qemu-disk-tmp.qcow2"))

    qemu = pytatoo.QemuCtrl(f"_{args.image}/qemu_cfg/qemu_config_FS1.json")
    qemu.start()

    input(f"Press 'Enter' to stop Qemu {args.image} image...")


if __name__ == '__main__':
    main()
