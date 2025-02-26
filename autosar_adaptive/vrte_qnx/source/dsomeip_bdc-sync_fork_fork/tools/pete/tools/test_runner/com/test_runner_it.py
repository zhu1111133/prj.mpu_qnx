# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

import os
import time

from lib.test_runner import *
from com.vrte_app import VrteApp
from com.machine_client_com import MachineClientCOMVM
from com.machine_client_vvc import MachineClientVVC
from lib.machine_mgr_gen import MachineManager
from com.machine_mgr_com import MachineManagerCOMVMs
from com.machine_mgr_vvc import MachineManagerVVC


class TestRunner_IT(TestRunner):
    """Common TestRunner class for COM integration tests."""

    def __init__(self, test_config, output_file):
        super().__init__(test_config, output_file)
        # List of all daemon apps
        self.daemons = list()

    def load_configuration(self):
        # Add the console machine prefix only if we have more than one machine
        print_machine_prefix = (len(self.test_config.machines) > 1)
        for machine in self.test_config.machines:
            if machine.mode not in ["attach", "attachcomvm", "vvc"]:
                raise ValueError("Only mode 'attach','attachcomvm', 'vvc' are supported at this time.")
            self.print_and_log(self.prefix, " Connecting to machine " + machine.name)
            if machine.mode == "attach":
                self.machines.append(
                    MachineClient(machine.name, machine.ip_address, machine.port,
                                  machine.user, machine.password, print_machine_prefix))
            if machine.mode == "attachcomvm":
                self.machines.append(
                    MachineClientCOMVM(machine.name, machine.ip_address, machine.port,
                                       machine.user, machine.password, print_machine_prefix))
            if machine.mode == "vvc":
                self.machines.append(
                    MachineClientVVC(machine.name, machine.ip_address, machine.port,
                                     machine.user, machine.password, print_machine_prefix))
        machine_mgr_type = self.test_config.machine_manager.type
        if machine_mgr_type == "comvm":
            self.machine_manager = MachineManagerCOMVMs(self.machines, self.test_config.machine_manager.base_dir)
        elif machine_mgr_type == "vvc":
            self.machine_manager = MachineManagerVVC(self.machines, self.test_config.machine_manager.base_dir,
                                                     self.test_config.machine_manager.qnx_sdk_path)
        elif machine_mgr_type == "gen":
            self.machine_manager = MachineManager(self.machines)
        else:
            raise Exception("unknown machine manager type in test config")

    def _get_test_apps(self):
        # All apps marked as gtest are testapps.
        # TODO: That's not really generic. Rather do something like "testrunner = true"
        test_app_list = []
        for app in self.apps:
            if app.gtest == "true":
                test_app_list.append(app)
        if test_app_list == []:
            raise ValueError("Could not find test apps for test evaluation.")
        return test_app_list

    def _get_all_apps(self):
        return self.apps + self.daemons

    def start_daemons(self):
        """Start test daemons on each machine"""
        self.print_and_log(self.prefix, "Starting test daemons for test: " + self.test_config.name)
        for machine, machineConfig in zip(self.machines, self.test_config.machines):
            self._start_daemons(machine, machineConfig)

    def _start_daemons(self, machine: MachineClient, machine_config: MachineConfig):
        """Callback to start the daemons of a given machine."""

    def _start_daemon(self, machine: MachineClient, app: App, timeout: int = 10):
        """Internal helper to start a daemon app."""
        machine_prefix = "[" + machine.name + "]" if (len(self.machines) > 1) else ""
        prefix = machine_prefix + self.prefix
        self.print_and_log(prefix, "Starting " + app.name)
        app.start(self.executor, machine.execute, True, self.output_file)
        n = timeout / 0.5
        count = 0
        while count < n:
            time.sleep(0.5)
            if ((app.state == AppState.RUNNING) or (app.state == AppState.TERMINATED)):
                break
            count += 1
        if app.state != AppState.RUNNING:
            self.print_and_log(prefix, "Error starting " + app.name + "!")
            raise ValueError("Error starting " + app.name + "!")
        self.daemons.append(app)

    def run_test(self, prepare_machines=True, prepare_test=True, timeout=None):
        self.timeout = timeout

        # machine manager prepares machines for copying
        self.machine_manager.initialize_machines()

        if prepare_machines:
            self.prepare_machines()
        if prepare_test:
            self.prepare_test()

        self.machine_manager.ensure_machines_up_and_connected()

        self.print_and_log(self.prefix, "Starting test: " + self.test_config.name)

        self.start_daemons()

        for machine, machine_config in zip(self.machines, self.test_config.machines):
            apps = list()
            for app_config in machine_config.apps:
                app = VrteApp(app_config.name, os.path.join(
                    self.test_config.target_test_dir, app_config.src_path), app_config.args, app_config.gtest)
                apps.append(app)
            # Workaround required due to time dependencies in tests: app1 needs to start later
            for app in apps:
                if app.name == "app1":
                    delayed_app = app
                    delayed_machine = machine
                else:
                    self.print_and_log(self.prefix, "Machine " +
                                       machine.name + ": Starting " + app.name)
                    app.start(self.executor, machine.execute,
                              True, self.output_file)
            self.apps += apps
        time.sleep(4)
        app = delayed_app
        machine = delayed_machine
        self.print_and_log(self.prefix, "Machine " +
                           machine.name + ": Starting " + app.name)
        app.start(self.executor, machine.execute, True, self.output_file)
        test_result = self._evaluate()
        self._postprocess()
        return test_result
