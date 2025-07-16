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

import sys
import logging
from pytatoo import SetupBinaryTest, FsLocal
sys.path.append("tests/framework")
import setup_common

LOGGER: logging.Logger = logging.getLogger(__name__)

class CoreSetupBinaryTests(SetupBinaryTest):
    """Class for setting up binary tests."""

    def __init__(self):
        """Constructor."""
        super().__init__()

    def execute(self):
        """Execute binary test setup."""
        LOGGER.info("Executing binary test setup")

        # Initialize arguments
        args = self.arguments

        target_image_builder = setup_common.initialize_environment("_bt_image", args)

        setup_common.transfer_to_target(target_image_builder, args)

        if self.arguments.get_argument('command') in ['all', 'assembly', 'image+assembly']:
            # assemble all artifacts needed for the test execution in '_bt' folder
            LOGGER.info('assemble test artifacts')

            # extract the images produced by JSPL to '_bt' folder
            target_image_builder.copy_target_image_files(self.paths.binary_test_executable_path)

            # qemu_config.json for QEMU startup
            FsLocal.copy(self.paths.binary_test_path / 'qemu-config.json', self.paths.binary_test_executable_path)

        # target info not used here, added for demo purposes
        target_info = self._variants.variant_data.target_info
        LOGGER.info(
            "os: %s v%s",
            target_info.operating_system.name,
            target_info.operating_system.version,
        )
        LOGGER.info("architecture: %s", target_info.architecture)

        # Get test type:
        LOGGER.info('Current test type: %s', self.test_type)

if __name__ == "__main__":
    CoreSetupBinaryTests().ara_dev_execute()
