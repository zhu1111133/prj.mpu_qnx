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
from pytatoo import SetupComponentTest
sys.path.append("tests/framework")
import setup_common

LOGGER: logging.Logger = logging.getLogger(__name__)

class EcuCfgSetupComponentTests(SetupComponentTest):
    """Class for setting up component tests."""

    def __init__(self):
        """Constructor."""
        super().__init__()

    def execute(self):
        """Execute component test setup."""
        LOGGER.info("Executing component test setup")

        # Initialize arguments
        args = self.arguments

        target_image_builder = setup_common.initialize_environment("_ct_image", args)

        setup_common.transfer_to_target(target_image_builder, args)

        setup_common.collect_artifacts_for_test_execution(target_image_builder, args)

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
    EcuCfgSetupComponentTests().ara_dev_execute()
