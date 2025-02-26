#!/usr/bin/env python3
# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# (c) [2024] ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy,
# use or distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ================================================================================

import logging
import sys
from pytatoo import RunUnitTest, FsRemoteScp
from pytatoo.test import PytestRunner
import pytatoo
import shutil
from pathlib import Path

sys.path.append("tests/framework")
import testkit
import globals as cfg

LOGGER: logging.Logger = logging.getLogger(__name__)

class CoreRunUnitTests(RunUnitTest):
    """ Execute unit tests implementation. """

    def __init__(self):
        """Constructor."""
        super().__init__()

    def custom_arguments(self):
        """ Custom argument handler. """
        self.arguments.add_argument('w', 'wait', help='Wait for key press before terminating QEMU.', action='store_true')

    def execute(self):
        """ Run method. """
        LOGGER.info('Running core unit tests.')
        LOGGER.info(120 * "-")
        LOGGER.info('Current test type: %s', self.test_type)
        LOGGER.info('Current VARIANT: %s', self.variant_data.variant)
        LOGGER.info('Current DOMAIN: %s', self.variant_data.domain)
        LOGGER.info('Current PROFILE PATH: %s', self.variant_data.path_profiles)
        LOGGER.info(120 * "-")

        # Create a copy of the qcow2 image file to preserve the original. This ensures the original qcow2 file remains unchanged.
        shutil.copy(
            self.paths.unit_test_executable_path.joinpath('qemu-disk.qcow2'),
            self.paths.unit_test_executable_path.joinpath('qemu-disk-ut-tmp.qcow2')
        )

        LOGGER.info('Starting QEMU instance.')
        qemu_config_path = self.paths.unit_test_path / 'qemu-config.json'
        qemu = pytatoo.QemuCtrl(qemu_config_path)
        qemu.start()

        if self.variant_data.domain in ("VRTEonQNX", "VRTEonLinux"):
            testkit.prepare_target_setup()

        PytestRunner.execute(["tests/VRTE_UT/test_uts.py", "-c", "tests/pytest-ut.ini", "-s"])

        connection_details = testkit.create_connection_details()

        # Fetch the test reports from the target using the pytatoo framework.
        with FsRemoteScp(connection_details) as scp_client:
            LOGGER.info('Downloading unit test reports.')
            scp_client.download(remote_path=Path('/tmp'),
                                local_path=self.paths.unit_test_report_path,
                                file_filter='\\_UT_report.xml$',
                                recursive=False,
                                skip_last_folder=True)

        with FsRemoteScp(connection_details) as scp_client:
            LOGGER.info('Downloading MON.txt')
            scp_client.download(remote_path=Path('/root/'),
                                local_path=self.paths.unit_test_report_path,
                                file_filter='MON.txt',
                                recursive=False,
                                skip_last_folder=True)

        testkit.generate_codecoverage_reports(self.variant_data)

if __name__ == '__main__':
    CoreRunUnitTests().ara_dev_execute()
