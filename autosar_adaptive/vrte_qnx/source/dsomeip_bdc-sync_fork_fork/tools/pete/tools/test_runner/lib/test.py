# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

import os

from lib.test_runner import *
from lib.test_config import *


######################################################
# Classes
######################################################

# The class Test acts as a front-end to configure and run tests,
# it decides which actual test code to run based on the test configuration
# via the config's "template" parameter.
class Test:
    """The Test class holds the test config and provides a run method to start it."""

    def __init__(self, test_config: TestConfig):
        # Test config with all config items
        self.test_config = test_config
        # The actual TestRunner class
        self.test_runner = None
        self.output_file = None

    def _prepare(self):
        """Internal method to do common test preparation steps."""
        # Prepare output folder
        os.makedirs(self.test_config.output_dir, exist_ok=True)
        # Prepare log file for test output
        output_path = os.path.join(
            self.test_config.output_dir, self.test_config.name + "_run.log")
        self.output_file = open(output_path, "w")

    def _get_test_runner(self):
        """Internal method to determine and get the appropriate TestRunner."""
        return TestRunner(self.test_config, self.output_file)

    def run(self, timeout=None):
        """Create and call a TestRunner instance to execute the test."""
        self._prepare()
        test_runner = self._get_test_runner()

        try:
            test_result = test_runner.run_test(timeout=timeout)
        finally:
            test_runner.close()
            self.output_file.close()

        return test_result
