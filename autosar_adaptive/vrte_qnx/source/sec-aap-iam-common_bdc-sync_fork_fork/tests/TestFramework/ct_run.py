# @copyright (c) 2024 ETAS GmbH . All rights reserved.
import os
import argparse
import logging
import shutil
from pathlib import Path
from pytatoo.target.qemu_ctrl import QemuCtrl
from pytatoo import FsLocal, RunComponentTest, TargetImageBuilder, Util
import paramiko
import scp
from pytatoo.variants import Variants

class IamRunComponentTests(RunComponentTest):
    def custom_arguments(self):
        """Custom argument handler."""
        self.arguments.add_argument('w', 'wait', help='Wait for key press before terminating QEMU.', action='store_true')
        #self.arguments.add_argument('l', 'longrunning', help='Execute long running tests.', action='store_true')
        self.arguments.add_argument('pytestArgs', 'pytestArgs', help="additional args to pytest", default="-v")
        self.arguments.add_argument('pytestFileOrFolder', 'pytestFileOrFolder', help="pytest file or folder to excute (path relative to _ct folder)", default="pytest/CT")
    """Execute component tests implementation."""
    def execute(self):
        """Run method."""
            
        share_dir = Path.cwd()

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
            f" --log-cli-level=INFO --junitxml={self.paths.component_test_report_path}/report.xml --html={self.paths.component_test_report_path}/report.html " + 
            self.arguments.get_argument('pytestFileOrFolder'))
        result = os.system(command)
        print(f'"{command}" returned: {result}')

        if self.arguments.get_argument('wait'):
            input("Press Enter to terminate QEMU ...")

if __name__ == '__main__':
    IamRunComponentTests().ara_dev_execute()
