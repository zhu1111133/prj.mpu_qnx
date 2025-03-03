import os
import logging
import shutil
from asyncio.log import logger
from pathlib import Path
from pytatoo.target.qemu_ctrl import QemuCtrl
from pytatoo.variants import Variants
from pytatoo import ConnectionDetails, ConnectionDetailsFactory, FsRemoteScp, PytestRunner, QemuCtrl, RunUnitTest, SshClient
LOGGER: logging.Logger = logging.getLogger(__name__)


class SecocRunUnitTests(RunUnitTest):
    def custom_arguments(self):
        """Custom argument handler."""
        self.arguments.add_argument('w', 'wait', help='Wait for key press before terminating QEMU.', action='store_true')
        self.arguments.add_argument('pytestArgs', 'pytestArgs', help="additional args to pytest", default="-v")
        self.arguments.add_argument('pytestFileOrFolder', 'pytestFileOrFolder', help="pytest file or folder to excute (path relative to _ut folder)", default="pytest/UT")

    def execute(self):
        pytest_args: str = self.arguments.get_argument('pytestArgs')
        share_dir = Path.cwd()

        # restore variant data
        variants: Variants = Variants()
        variants.load_from_store(store_tar_gz_path=Path("variant-store.tar.gz"))

        target_info = self.variant_data.target_info
        logging.info('OS: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
        logging.info('Architecture: %s', target_info.architecture)

        # copy over the qcow2 image, that the original qcow2 stays unchanged
        shutil.copy(share_dir/'qemu-disk.qcow2', share_dir/'qemu-disk-bt-tmp.qcow2')

        # start target (QEMU)
        qemu = QemuCtrl(share_dir / "qemu-config.json")
        qemu.start()

        # once target is up and running execute the tests using pytest
        command = ("pytest " + self.arguments.get_argument('pytestArgs') + 
            f" --log-cli-level=INFO --junitxml={self.paths.unit_test_report_path}/report.xml --html={self.paths.unit_test_report_path}/report.html " + 
            self.arguments.get_argument('pytestFileOrFolder'))
        result = os.system(command)
        print(f'"{command}" returned: {result}')

        if self.arguments.get_argument('wait'):
            input("Press Enter to terminate QEMU ...")


if __name__ == '__main__':
    SecocRunUnitTests().ara_dev_execute()
