# @copyright (c) 2024 ETAS GmbH . All rights reserved.
"""Example showing how to run unit tests using the pytatoo framework.

    HINT: There are some HINT comments in the code, please watch out for them and change accordingly.
"""
import os
import argparse
import logging
import shutil
from pathlib import Path
from pytatoo.target.qemu_ctrl import QemuCtrl
import paramiko
import scp
from pytatoo import FsLocal, RunUnitTest, TargetImageBuilder, Util
from pytatoo.variants import Variants

class IamRunUnitTests(RunUnitTest):
    def custom_arguments(self):
        """Custom argument handler."""
        self.arguments.add_argument('w', 'wait', help='Wait for key press before terminating QEMU.', action='store_true')
        #self.arguments.add_argument('l', 'longrunning', help='Execute long running tests.', action='store_true')
        self.arguments.add_argument('pytestArgs', 'pytestArgs', help="additional args to pytest", default="-v")
        self.arguments.add_argument('pytestFileOrFolder', 'pytestFileOrFolder', help="pytest file or folder to excute (path relative to _ut folder)", default="pytest/UT")

    """Execute unit tests implementation."""
    def execute(self):
        """Run method."""
            
        share_dir = Path.cwd()
            
        # restore variant data
        variants: Variants = Variants()
        variants.load_from_store(store_tar_gz_path=Path("variant-store.tar.gz"))

        # target info not used here, added for demo purposes
        target_info = self.variant_data.target_info
        logging.info('OS: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
        logging.info('Architecture: %s', target_info.architecture)

        # copy over the qcow2 image, that the original qcow2 stays unchanged
        shutil.copy(share_dir/'qemu-disk.qcow2', share_dir/'qemu-disk-bt-tmp.qcow2')

        # start target (QEMU)
        qemu = QemuCtrl(share_dir/"qemu-config.json")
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
    IamRunUnitTests().ara_dev_execute()

