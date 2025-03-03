# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Module with the main functionality regarding test...
 - deployment
 - execution
 - evaluation
 - postprocessing
"""

import concurrent.futures
import logging
import time
from typing import List

from .app import App, AppState
from .machine_client import MachineClient
from .machine_config import MachineConfig
from .i_machine_server import IMachineServer
from .test_config import TestConfig
from .utils import TestResult
from . import utils

from .Globals import test_logger

logger = logging.getLogger(__name__)


class TestRunner:
    """
    Default TestRunner class, which orchestrates test execution.

    TODOs:
    - Write some documentation about which functions are designed to be overridden
      to customize functionality.
    - Think about what we really need to have as
      configuration options & hooks.
    - Think about whether we will need a different API for hooks in some cases
      (e.g. chaining postprocessing steps).
    - This class needs more restructuring once we want to support test batches
      (e.g. do not create the machine server in here)
    """

    def __init__(self, test_config: TestConfig, machine_server: IMachineServer):
        """Construct a TestRunner with the given test configuration."""
        # The configuration of the test
        self.test_config = test_config
        # The machine server that will handle the machine(s)
        self.machine_server = machine_server
        # Prefix for console output coming from the test runner
        self.prefix = "[TESTRUNNER] "
        # The executor runs all threads started by the test
        self.executor = concurrent.futures.ThreadPoolExecutor(max_workers=100)
        # Summary of all apps, which are running on the machines
        self.apps: List[App] = []
        # Summary of all daemons, which are running on the machines
        self.daemons: List[App] = []
        # The timeout (in seconds) for the test execution
        self.timeout: int = None
        # List of machines the TestRunner will connect to
        self.machine_clients: List[MachineClient] = self.machine_server.get_machine_clients()

    def run(self, prepare_machines=True, prepare_test=True, timeout=None):
        """
        Main function of the test runner including preprocessing, execution & postprocessing.

        This function orchestrates most of the test handling by going through the following
        steps sequentially:

        - prepare machines (optional)
          - copies machine-specific files to each machine
        - start configured apps on the machines
          - apps are instantiated from the configuration, stored under self.apps and then started
        - evaluate the result
          - waits until all started apps return, pass if all return with exit code 0
          - _get_test_apps()
            is used to determine which apps to consider for test evaluation
        - postprocess
          - called after evaluation, does nothing on its own
          - _postprocess()
            is used to inject desired postprocessing functionality

        TODO: Try to rename steps to something known if possible, like
              set_up, run, tear_down. Although set_up and tear_down might
              belong to an upper class once we want test batches.
        """
        self.timeout = timeout
        self._prepare_machines()
        self._start_test()
        test_result = self._evaluate()
        self._postprocess()
        return test_result

    @staticmethod
    def _get_futures_from_apps(apps):
        """Helper function to extract the futures from a list of apps."""
        futures = list()
        for app in apps:
            futures.append(app.future)
        return futures

    def _get_test_apps(self):
        """Get the apps which are considered for test evaluation."""
        return self.apps

    def _get_all_apps(self):
        """Get all apps which are invoked by the current test."""
        return self.apps + self.daemons

    def _prepare_machines(self):
        """
        Prepare the machines to run the test.

        We execute the following steps to prepare the machines:

        - start the machine server
          - it is responsible for starting the targets and deploying all required
            files & apps
        - prepare each machine individually by calling _prepare_machine
        """
        test_logger.info(self.prefix + "Preparing machines")
        test_logger.info(
            self.prefix + f"Starting machine server: {self.test_config.machines_config.machine_server.type}")
        self.machine_server.start()
        for machine_client, machine_config in zip(self.machine_clients, self.test_config.machines_config.machines):
            self._prepare_machine(machine_client, machine_config)

    def _prepare_machine(self, machine_client: MachineClient, _machine_config: MachineConfig):
        """
        Machine-specific callback for preparation.

        In this step we connect the machine clients to the targets,
        if not already done by the server.
        """
        machine_client.connect()
        for daemon in machine_client.daemons:
            machine_client.start_app(daemon, self.executor)
            # 10 sec timeout, app state checked every 0.5 sec
            n = 10 / 0.5
            count = 0
            while count < n:
                time.sleep(0.5)
                if ((daemon.state == AppState.RUNNING) or (daemon.state == AppState.TERMINATED)):
                    break
                count += 1
            if daemon.state != AppState.RUNNING:
                test_logger.error(self.prefix + "Error starting " + daemon.name + "!")
                raise ValueError("Error starting " + daemon.name + "!")
            self.daemons.append(daemon)

    def _start_test(self):
        """
        Start the test.

        Fill the list of of configured apps and start them on each machine.
        """
        test_logger.info(self.prefix + f"Starting test: {self.test_config.name}")
        for machine_client in self.machine_clients:
            for app in machine_client.apps:
                machine_client.start_app(app, self.executor)
                self.apps.append(app)

    def _evaluate(self):
        """
        Evaluate the test.

        Wait until all apps have finished and assert they each one has exited with code 0.
        """
        test_result = TestResult.INIT
        try:
            results = concurrent.futures.wait(self._get_futures_from_apps(self._get_test_apps()), self.timeout)
            # The second set contains 'not_done' futures, meaning we have a timeout
            if len(results[1]) != 0:
                raise TimeoutError
            success = True
            for future in results[0]:
                success &= (future.result() == 0)
            if success:
                test_result = TestResult.PASSED
            else:
                test_result = TestResult.FAILED
        except TimeoutError:
            test_logger.info(self.prefix + "TEST TIMED OUT! Shutting down...")
            test_result = TestResult.FAILED_TIMEOUT
        except KeyboardInterrupt:
            test_logger.info(self.prefix + "TEST TERMINATED MANUALLY! Shutting down...")
            test_result = TestResult.FAILED_ABORTED
        except Exception as e:
            logger.error("Uncaught exception during test evaluation")
            logger.exception(e)
            raise
        finally:
            utils.abort = True
            concurrent.futures.wait(self._get_futures_from_apps(self._get_all_apps()))
            utils.abort = False
            result_string = "TEST RESULT: " + test_result.value
            test_logger.info(self.prefix + result_string)
            return test_result

    def _postprocess(self):
        """Postprocessing for the test, e.g. copying output files back to the host."""

    def close(self):
        test_logger.info(self.prefix + "Shutting down")
        utils.abort = True
        concurrent.futures.wait(self._get_futures_from_apps(self._get_all_apps()))
        utils.abort = False
        for machine in self.machine_clients:
            machine.close()
        self.machine_server.stop()
