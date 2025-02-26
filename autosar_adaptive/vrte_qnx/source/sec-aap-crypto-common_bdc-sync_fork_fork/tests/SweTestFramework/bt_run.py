import logging
import subprocess
import shutil
from pathlib import Path
from pytatoo.variants import Variants
from pytatoo import (
    PytestRunner,
    QemuCtrl,
    RunBinaryTest,
)

LOGGER: logging.Logger = logging.getLogger(__name__)


class CryptoRunBinaryTests(RunBinaryTest):
    def custom_arguments(self):
        """Custom argument handler."""
        self.arguments.add_argument(
            "w",
            "wait",
            help="Wait for key press before terminating QEMU.",
            action="store_true",
        )
        self.arguments.add_argument(
            "p",
            "pytestFileOrFolder",
            help="pytest file or folder to execute (path relative to location of this script)",
            default=".",
        )
        self.arguments.add_argument(
            "x",
            "vm-only",
            help="Start VM and wait, don't run any tests",
            action="store_true",
            default=False,
        )
        self.arguments.add_argument(
            "y",
            "shell",
            help="Start ssh shell into started VM, see --vm-only flag",
            action="store_true",
            default=False,
        )

    def execute(self):
        share_dir = Path.cwd()
        logs_dir = share_dir / "logs"
        reports_dir = share_dir / "BTReports"

        # restore variant data
        variants: Variants = Variants()
        variants.load_from_store(store_tar_gz_path=Path("variant-store.tar.gz"))

        # target info not used here, added for demo purposes
        target_info = variants.variant_data.target_info
        LOGGER.info(
            "os: %s v%s",
            target_info.operating_system.name,
            target_info.operating_system.version,
        )
        LOGGER.info("architecture: %s", target_info.architecture)

        # create log files dir from scratch
        if logs_dir.exists():
            shutil.rmtree(logs_dir)
        logs_dir.mkdir()

        # create report files dir from scratch
        if reports_dir.exists():
            shutil.rmtree(reports_dir)
        reports_dir.mkdir()

        # copy over the qcow2 image, that the original qcow2 stays unchanged
        shutil.copy(share_dir / "qemu-disk.qcow2", share_dir / "qemu-disk-tmp.qcow2")

        if self.arguments.get_argument("shell"):
            subprocess.run(
                "ssh -o StrictHostKeyChecking=no -p 2210 root@localhost",
                shell=True,
            )
        else:
            # start target (QEMU)
            qemu = QemuCtrl(share_dir / "qemu-config.json")
            qemu.start()

            if self.arguments.get_argument("vm_only"):
                input("Press Enter to terminate QEMU ...")
            else:
                # once target is up and running execute the tests using pytest
                try:
                    PytestRunner.execute(
                        [
                            "--log-cli-level=INFO",
                            f"--junitxml={reports_dir}/report.xml",
                            f"--html={reports_dir}/report.html",
                            self.arguments.get_argument("pytestFileOrFolder"),
                        ]
                    )
                except Exception as ex:
                    LOGGER.warning("Test failed: %s", ex)

                if self.arguments.get_argument("wait"):
                    input("Press Enter to terminate QEMU ...")


if __name__ == "__main__":
    CryptoRunBinaryTests().ara_dev_execute()
