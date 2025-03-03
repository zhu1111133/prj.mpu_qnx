"""
Start UT | CT | BT qemu image
In order to allow for fast iterations on single tests.
"""

from pathlib import Path
import pytatoo
import shutil

from pytatoo.cli.arguments import Arguments
from pytatoo.variants import Variants


def main():
    """ main """
    args: Arguments = Arguments()
    args.add_command('image',  nargs='?', choices=['ut', 'ct', 'bt'], help='Select the test type to start qemu.', default=None)
    args.parse()

    if args.get_argument('image') is None:
        args.print_help()
        exit()

    # Setup report dir for qemu.log
    report_dir = Path.cwd().joinpath("_test_reports", f"_{args.get_argument('image')}_reports")
    report_dir.mkdir(parents=True, exist_ok=True)

    # Create copy of disk image
    test_dir = Path.cwd().joinpath(f"_{args.get_argument('image')}")
    shutil.copy(test_dir.joinpath("qemu-disk.qcow2"),
                test_dir.joinpath("qemu-disk-tmp.qcow2"))

    # Load variant data from profiles path and reading the variant data from a store file.
    variant_management: Variants = Variants()
    variant_management.load_from_store(store_tar_gz_path=Path(test_dir.joinpath('variant-store.tar.gz')))

    qemu = pytatoo.QemuCtrl(f"_{args.get_argument('image')}/qemu-config.json")
    # To be activated when linux watchdog is rolled out
    # qemu.options_cmd += "-device ib700 -watchdog-action reset"
    qemu.start()
    input(f"Press 'Enter' to stop Qemu {args.get_argument('image')} image...")


if __name__ == '__main__':
    main()
