import os
import argparse
import subprocess
from asyncio.log import logger
import shutil
from pathlib import Path
from pytatoo.qemu_ctrl import QemuCtrl
from pytatoo.variant_management import VariantManagement
from config import bt_config, ct_config, ut_config


if __name__ == "__main__":
    parser = argparse.ArgumentParser("swe_run")
    parser.add_argument("--pytestArgs", help="additional args to pytest", default="-v")
    parser.add_argument(
        "--pytestFileOrFolder",
        help="pytest file or folder to excute (path relative to _share folder)",
        default="",
    )
    parser.add_argument(
        "--wait",
        help="wait for key press before terminating QEMU",
        action="store_true",
        default=False,
    )
    parser.add_argument(
        "-t",
        "--type",
        help="Test type BT, CT or UT",
        choices=["BT", "CT", "UT"],
        required=True,
    )
    parser.add_argument(
        "--vm-only",
        help="Start VM and wait, don't run any tests",
        action="store_true",
        default=False,
    )
    parser.add_argument(
        "--shell",
        help="Start ssh shell into started VM, see --vm-only flag",
        action="store_true",
        default=False,
    )
    args = parser.parse_args()

    test_config = None
    if args.type == "BT":
        test_config = bt_config()
        args.pytestFileOrFolder = (
            args.pytestFileOrFolder if args.pytestFileOrFolder != "" else "test_BT_*.py"
        )
    elif args.type == "CT":
        test_config = ct_config()
        args.pytestFileOrFolder = (
            args.pytestFileOrFolder
            if args.pytestFileOrFolder != ""
            else "test_SCT.py"
        )
    elif args.type == "UT":
        test_config = ut_config()
        args.pytestFileOrFolder = (
            args.pytestFileOrFolder if args.pytestFileOrFolder != "" else "test_UT.py"
        )
    else:
        exit(-1)

    share_dir = Path.cwd()
    swe_logs_dir = share_dir / "logs"
    swe_reports_dir = share_dir / "SWEReports"

    # restore variant data
    variant_management: VariantManagement = VariantManagement.from_store(
        store_path=share_dir
    )

    # target info not used here, added for demo purposes
    target_info = variant_management.target_info
    logger.info(
        "os: %s v%s",
        target_info.operating_system.name,
        target_info.operating_system.version,
    )
    logger.info("architecture: %s", target_info.architecture)

    # create log files dir from scratch
    if swe_logs_dir.exists():
        shutil.rmtree(swe_logs_dir)
    swe_logs_dir.mkdir()

    # create report files dir from scratch
    if swe_reports_dir.exists():
        shutil.rmtree(swe_reports_dir)
    swe_reports_dir.mkdir()

    # copy over the qcow2 image, that the original qcow2 stays unchanged
    shutil.copy(share_dir / "qemu-disk.qcow2", share_dir / "qemu-disk-tmp.qcow2")

    if args.shell:
        subprocess.run(
            "ssh -o StrictHostKeyChecking=no -p 2210 root@localhost",
            shell=True,
        )
    else:
        # start target (QEMU)
        qemu = QemuCtrl(share_dir / "qemu-config.json")
        qemu.start()

        if args.vm_only:
            args.wait = True
        else:
            # once target is up and running execute the tests using pytest
            command = (
                "pytest "
                + args.pytestArgs
                + f" --log-cli-level=INFO --junitxml={swe_reports_dir}/swe_report.xml --html={swe_reports_dir}/swe_report.html "
                + args.pytestFileOrFolder
                + f" -k 'not _ucmTrigger.py'"
            )
            result = os.system(command)
            print(f'"{command}" returned: {result}')

        if args.wait:
            input("Press Enter to terminate QEMU ...")
