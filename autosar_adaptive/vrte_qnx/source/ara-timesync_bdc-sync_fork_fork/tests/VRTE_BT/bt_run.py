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
from pytatoo import RunBinaryTest
from pytatoo.test import PytestRunner
from pathlib import Path
import pytatoo
import shutil

sys.path.append("tests/framework")
import globals as cfg
import testkit

LOGGER: logging.Logger = logging.getLogger(__name__)

class TimeSyncRunBinaryTests(RunBinaryTest):
    """ Execute binary tests implementation. """

    def __init__(self):
        """Constructor."""
        super().__init__()

    def custom_arguments(self):
        """ Custom argument handler. """
        self.arguments.add_argument('w', 'wait', help='Wait for key press before terminating QEMU.', action='store_true')

    def execute(self):
        """ Run method. """
        LOGGER.info('Running tsync binary tests.')
        LOGGER.info(120 * "-")
        LOGGER.info('Current test type: %s', self.test_type)
        LOGGER.info('Current VARIANT: %s', self.variant_data.variant)
        LOGGER.info('Current DOMAIN: %s', self.variant_data.domain)
        LOGGER.info('Current PROFILE PATH: %s', self.variant_data.path_profiles)
        LOGGER.info(120 * "-")

        # start the target system
        target = None

        if self.variant_data.domain in ("VRTEonQNX", "VRTEonLinux"):
            test_dir = testkit.find_up(f"{cfg.test_dir_name}/qemu-disk.qcow2").parent
            framework_dir = Path(cfg.__file__).parent

            LOGGER.info('Copy qcow2 image.')
            if not (test_dir / "qemu-disk-tmp.qcow2").exists():
                shutil.copy(test_dir / "qemu-disk.qcow2", test_dir / "qemu-disk-tmp.qcow2")

            with testkit.tmp_working_dir(test_dir.parent):

                self._variants.load_from_profiles_path(
                profiles_path=Path(self.variant_data.path_profiles),
                variant=self.variant_data.variant,
                domain=self.variant_data.domain
                )

                LOGGER.info('Starting Qemu instance.')
                target = pytatoo.QemuCtrl(framework_dir / "qemu-config.json")
                target.start()

        # store variant data
        testkit.store_variant_data(self.variant_data)

        if self.variant_data.domain in ("VRTEonQNX", "VRTEonLinux"):
            testkit.prepare_target_setup(self.variant_data)

        PytestRunner.execute(["tests/VRTE_BT/test_bts.py", "-c", "tests/pytest-bt.ini", "-s"])

        testkit.fetch_test_xml_reports()

if __name__ == '__main__':
    TimeSyncRunBinaryTests().ara_dev_execute()
