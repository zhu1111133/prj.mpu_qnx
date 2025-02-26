# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Module to define a basic "Test".
"""


import os
import logging

from .test_config import TestConfig
from .environment import Environment
from .i_machine_server import IMachineServer
from . import Globals

logger = logging.getLogger(__name__)


class Test:
    """
    Implementation of a test.

    This class expects a test configuration to be processed.
    It will select the desired machine server & test runner and
    start the test.
    """

    def __init__(self, test_config: TestConfig, environment: Environment):
        # Test config with all config items
        self.test_config = test_config
        # The test's environment with test runners etc.
        self.environment = environment
        Globals.environment = self.environment

    def _prepare(self):
        """Internal method to do common test preparation steps."""
        # Prepare output folder

    def run(self, timeout=None):
        """Create and call a TestRunner instance to execute the test."""
        # Prepare log file for test output
        os.makedirs(self.test_config.output_dir, exist_ok=True)
        self._reset_test_logger()

        # The server that will handle the machine(s)
        machine_server_type = self.test_config.machines_config.machine_server.type
        # Can be a verbose or debug message, once we have integrated a logger module
        logger.debug(f"Fetching machine server for type '{machine_server_type}'")
        self.machine_server: IMachineServer = self.environment.get_machine_server(machine_server_type)(
            self.test_config)
        self.machine_server.initialize()

        # Can be a verbose or debug message, once we have integrated a logger module
        logger.debug(f"Fetching test runner for type '{self.test_config.type}'")
        test_runner = self.environment.get_test_runner(self.test_config.type)(
            self.test_config, self.machine_server)

        try:
            test_result = test_runner.run(timeout=timeout)
        finally:
            test_runner.close()

        return test_result

    def _reset_test_logger(self):
        Globals.test_logger.handlers = []
        output_path = os.path.join(
            self.test_config.output_dir, self.test_config.name + "_run.log")
        formatter = logging.Formatter("%(message)s")
        test_log_file_handler = logging.FileHandler(output_path, "w")
        test_log_file_handler.setFormatter(formatter)
        Globals.test_logger.addHandler(test_log_file_handler)
        test_log_stream_handler = logging.StreamHandler()
        test_log_stream_handler.setFormatter(formatter)
        Globals.test_logger.addHandler(test_log_stream_handler)
        Globals.test_logger.setLevel(logging.INFO)
