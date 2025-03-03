# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

import os
import concurrent.futures
from typing import TextIO

from lib.app import *
from lib.machine_client import *
from lib.machine_mgr_gen import MachineManager
from lib.test_config import *
from lib.machine_config import *
from lib.token_replacer import *
from lib.utils import *
from lib import utils
from lib import Globals
from glob import *


######################################################
# Classes
######################################################

class TestRunner:
    def __init__(self, test_config: TestConfig, output_file: TextIO):
        """Construct a TestRunner with the given configuration."""
        # Prefix for console output coming from the test runner
        self.prefix = "[TESTRUNNER] "
        # The configuration of the test
        self.test_config: TestConfig = test_config
        # The log file for the test's output
        self.output_file = output_file
        # machines is a list of machines the TestRunner will connect to
        self.machines = list()
        # The executor runs all threads started by the test
        self.executor = concurrent.futures.ThreadPoolExecutor()
        # List of all apps, which are running on the machines
        self.apps = list()
        # The timeout for the test execution
        self.timeout = None
        # instantiate machines and machine manager
        # TODO rename method
        self.load_configuration()

    def load_configuration(self):
        # Add the console machine prefix only if we have more than one machine
        print_machine_prefix = (len(self.test_config.machines) > 1)
        for machine in self.test_config.machines:
            if machine.mode not in ["attach"]:
                raise ValueError("Only mode 'attach' supported at this time.")
            if machine.mode == "attach":
                self.machines.append(
                    MachineClient(machine.name, machine.ip, machine.port, machine.user, machine.pw, print_machine_prefix))
        machineMgrType = self.test_config.machine_manager.type
        if machineMgrType == "gen":
            self.machine_manager = MachineManager(self.machines)
        else:
            raise Exception("unknown machine manager type in test config")

    def prepare_machines(self):
        """Copy common test files to machines."""
        self.print_and_log(self.prefix, "Preparing machines")
        for machine, machineConfig in zip(self.machines, self.test_config.machines):
            self._prepare_machine(machine, machineConfig)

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
        return self.apps

    def _prepare_machine(self, machine, machineConfig):
        """Machine-specific callback for preparation."""
        for item_to_copy in machineConfig.files:
            self.process_copy_item(item_to_copy, relative_root=self.test_config.test_dir, machine=machine)

    def prepare_test(self):
        """Prepare a test by ensuring the test-specific files are present on the machines."""
        self.print_and_log(self.prefix, "Preparing test: " + self.test_config.name)
        # TODO: We could prepare all machines at the same time
        for machine, machineConfig in zip(self.machines, self.test_config.machines):
            self._prepare_test(machine, machineConfig)

    def process_copy_item(self, item_to_copy, relative_root, machine: MachineClient):
        if item_to_copy.src_path.startswith("/"):
            src_path = item_to_copy.src_path
        else:
            src_path = os.path.join(relative_root, item_to_copy.src_path)
        target_path = os.path.join(item_to_copy.target_path)

        # copy all files in directory (shallow not recursive)
        if os.path.isdir(src_path):
            src_path = os.path.join(src_path, "*")

        # if file entry / dir entry does not eval to anything raise exception
        if glob(src_path) == []:
            raise Exception("Dont no what to do with %s wrong file name?" % src_path)

        for item in iglob(src_path):
            fullitem = os.path.join(src_path, item)
            if os.path.isfile(fullitem):
                self.print_and_log(self.prefix, "copying file %s to %s" % (fullitem, target_path))
                machine.copy(fullitem, target_path, Globals.OverwriteLibs)
            elif os.path.isdir(fullitem):
                self.print_and_log(self.prefix, "Sub dir entry - doing nothing "+fullitem)
            else:
                raise Exception("File not found " + fullitem)

    def _prepare_test(self, machine: MachineClient, machine_config: MachineConfig):
        """Machine-specific callback for preparation."""
        self.print_and_log(self.prefix, " Copying files to machine " + machine.name)
        # TODO: The copy semantics are still ambiguous
        for app in machine_config.apps:
            src_path = os.path.join(self.test_config.test_dir, app.src_path)
            target_path = os.path.join(self.test_config.target_test_dir, app.src_path)
            machine.copy_file(src_path, target_path, Globals.OverwriteTestFiles)

    def run_test(self, prepare_machines=True, prepare_test=True, timeout=None):
        """Run the test by executing the given apps on the machines."""
        self.timeout = timeout

        # machineMgr prepares machines for copying
        self.machine_manager.initialize_machines()

        if prepare_machines:
            self.prepare_machines()
        if prepare_test:
            self.prepare_test()

        self.machine_manager.ensure_machines_up_and_connected()

        self.print_and_log(self.prefix, "Starting test: " + self.test_config.name)
        for machine, machine_config in zip(self.machines, self.test_config.machines):
            for app_config in machine_config.apps:
                app = App(app_config.name,
                          os.path.join(self.test_config.target_test_dir, app_config.srcPath),
                          app_config.args, app_config.gtest)
                self.print_and_log(self.prefix, "Machine " + machine.name + ": Starting " + app.name)
                app.start(self.executor, machine.execute, True, self.output_file)
                self.apps.append(app)
        test_result = self._evaluate()
        self._postprocess()
        return test_result

    def _set_assert_futures(self):
        """Set the futures which are required to finish the test and return passed."""
        self.assert_futures = self.app_futures

    def _evaluate(self):
        """Wait until test completion and evaluate its result."""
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
            self.print_and_log(self.prefix, "TEST TIMED OUT! Shutting down...")
            test_result = TestResult.FAILED_TIMEOUT
        except KeyboardInterrupt:
            self.print_and_log(self.prefix, "TEST TERMINATED MANUALLY! Shutting down...")
            test_result = TestResult.FAILED_ABORTED
        finally:
            Globals.Abort = True
            concurrent.futures.wait(self._get_futures_from_apps(self._get_all_apps()))
            Globals.Abort = False
            result_string = "TEST RESULT: " + test_result.value
            self.print_and_log(self.prefix, result_string)
            return test_result

    def _postprocess(self):
        """Postprocessing for the test, e.g. copying output files back to the host."""

    def print_and_log(self, prefix, string):
        utils.print_and_log(prefix, string, self.output_file)

    def close(self):
        Globals.Abort = True
        concurrent.futures.wait(self._get_futures_from_apps(self._get_all_apps()))
        Globals.Abort = False
        for machine in self.machines:
            machine.close()
        self.machine_manager.shutdown_machines()
