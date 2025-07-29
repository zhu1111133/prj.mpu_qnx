# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Module with classes to support test configuration.
"""

import logging
import os
import re
from typing import Union
from .machine_config import MachinesConfig
from .app_config import AppConfig
from .file_config import FileConfig
from . import utils

logger = logging.getLogger(__name__)


class TestConfig:
    """
    Class for representing a test configuration.

    The test configuration summarizes the whole configuration required to run the test:
     - The machine configurations
     - All files required for execution
     - All apps that will be executed

    Note that this class interpolates missing parameters & relative paths for the configuration files & apps.
    After this step all configuration containers contain only absolute paths.

    This is important to enforce, as interpretation of relative paths is often ambiguous.
    A path can be relative to...
     - the working dir of the script
     - the local test dir
     - the remote test dir

    TODO:
    We need to define some uniform rules for all output & intermediate files, like...
    - output dir for the files we care about (logs, test xmls etc.)
    - output dir for test preparation (images, vvc configs etc.)
    """

    def __init__(self, test_json: dict, machines_json: dict, common_files_json: dict = None):
        """Constructor for parsing a TestConfig from a json dict."""
        # Name of the test, used to identify it for logging etc.
        self.name: str = test_json["name"]
        # Type of the test, which is used to determine the related TestRunner class
        self.type: Union[str, None] = test_json.get("type", None)
        # Directory of the test files on the host
        self.local_test_dir: str = test_json["localTestDir"]
        # Directory of the test files on the target
        self.remote_test_dir: str = test_json["remoteTestDir"]
        # Directory for test output files
        self.output_dir: str = test_json["outputDir"]
        # The machine configuration
        self.machines_config = MachinesConfig(machines_json)
        # Provisioning info for each machine
        provisioning_json: dict = test_json['provisioning']
        self.machines_provisioning_count = len(provisioning_json)
        machines_count = len(self.machines_config.machines)
        if machines_count < self.machines_provisioning_count:
            raise ValueError(
                f"Test requires {self.machines_provisioning_count} machines, but only {machines_count} are configured.")
        # TODO: We could use JSON references to make sure the entries are assigned as expected,
        # instead of assigning by array index.
        for machine, machine_provisioning_json in zip(self.machines_config.machines, provisioning_json):
            # Populate the files that need to be available on the machine
            if "files" in machine_provisioning_json:
                for file in machine_provisioning_json["files"]:
                    # Relative source paths are resolved with the local test dir
                    file["srcPath"] = utils.get_abspath(file["srcPath"], self.local_test_dir)
                    # Missing target paths are resolved relative to src paths
                    if "tgtPath" not in file:
                        file["tgtPath"] = os.path.relpath(os.path.dirname(file["srcPath"]), self.local_test_dir)
                    # Relative target paths are resolved with the remote test dir
                    if not os.path.isabs(file["tgtPath"]):
                        file["tgtPath"] = os.path.join(self.remote_test_dir, file["tgtPath"])
                    machine.files.append(FileConfig(file))
            if common_files_json is not None and "files" in common_files_json:
                for file in common_files_json["files"]:
                    # Relative source paths are resolved with the common files json path
                    file["srcPath"] = utils.get_abspath(file["srcPath"], common_files_json["__baseDir"])
                    # Missing target paths are resolved relative to src paths
                    if "tgtPath" not in file:
                        file["tgtPath"] = os.path.relpath(os.path.dirname(file["srcPath"]), self.local_test_dir)
                    # Relative target paths are resolved with the remote test dir
                    if not os.path.isabs(file["tgtPath"]):
                        file["tgtPath"] = os.path.abspath(os.path.join(self.remote_test_dir, file["tgtPath"]))
                    machine.files.append(FileConfig(file))
            # Populate the apps that need to be available on the machine
            for app in machine_provisioning_json["apps"]:
                # Relative source paths are resolved with the local test dir
                app["srcPath"] = utils.get_abspath(app["srcPath"], self.local_test_dir)
                # Missing target paths are resolved as relative src paths
                if "tgtPath" not in app:
                    app["tgtPath"] = os.path.relpath(os.path.dirname(app["srcPath"]), self.local_test_dir)
                # Relative target paths are resolved with the remote test dir
                if not os.path.isabs(app["tgtPath"]):
                    app["tgtPath"] = os.path.abspath(os.path.join(self.remote_test_dir, app["tgtPath"]))
                # Store the executable path now, so we don't have to resolve it later again
                app["exePath"] = os.path.join(app["tgtPath"], os.path.basename(app["srcPath"]))
                machine.apps.append(AppConfig(app))
            # Populate the daemons that need to be available on the machine
            if "daemons" in machine_provisioning_json:
                for daemon in machine_provisioning_json["daemons"]:
                    # Relative source paths are resolved with the local test dir
                    daemon["srcPath"] = utils.get_abspath(daemon["srcPath"], self.local_test_dir)
                    # Missing target paths are resolved as relative src paths
                    if "tgtPath" not in daemon:
                        daemon["tgtPath"] = os.path.relpath(os.path.dirname(daemon["srcPath"]), self.local_test_dir)
                    # Relative target paths are resolved with the remote test dir
                    if not os.path.isabs(daemon["tgtPath"]):
                        daemon["tgtPath"] = os.path.abspath(os.path.join(self.remote_test_dir, daemon["tgtPath"]))
                    # Store the executable path now, so we don't have to resolve it later again
                    daemon["exePath"] = os.path.join(daemon["tgtPath"], os.path.basename(daemon["srcPath"]))
                    machine.daemons.append(AppConfig(daemon))
        self.assert_all_paths_absolute()

    def assert_all_paths_absolute(self):
        """Assert that all paths are absolute and there are no relative paths left in the config."""
        for machine in self.machines_config.machines:
            for file in machine.files:
                if not file.src_path.startswith("/") or ".." in file.src_path:
                    raise ValueError(f"Internal error, file's src_path not resolved:\n{file.src_path}")
                if not file.tgt_path.startswith("/") or ".." in file.tgt_path:
                    raise ValueError(f"Internal error, file's tgt_path not resolved:\n{file.tgt_path}")
            for app in machine.apps:
                if not app.src_path.startswith("/") or ".." in app.src_path:
                    raise ValueError(f"Internal error, app's src_path not resolved:\n{app.src_path}")
                if not app.tgt_path.startswith("/") or ".." in app.tgt_path:
                    raise ValueError(f"Internal error, app's tgt_path not resolved:\n{app.tgt_path}")
            for daemon in machine.daemons:
                if not daemon.src_path.startswith("/") or ".." in daemon.src_path:
                    raise ValueError(f"Internal error, daemon's src_path not resolved:\n{daemon.src_path}")
                if not daemon.tgt_path.startswith("/") or ".." in daemon.tgt_path:
                    raise ValueError(f"Internal error, daemon's tgt_path not resolved:\n{daemon.tgt_path}")

    def assert_src_paths_available(self):
        """Assert that all configured apps, daemons & files are really available on the host."""
        for app in self.machines_config.machines[0].apps:
            if not os.path.exists(app.src_path):
                raise FileNotFoundError(f"Couldn't find required app:\n{app.src_path}")
        for daemon in self.machines_config.machines[0].daemons:
            if not os.path.exists(daemon.src_path):
                raise FileNotFoundError(f"Couldn't find required daemon:\n{daemon.src_path}")
        for file in self.machines_config.machines[0].files:
            src_path = file.src_path
            if src_path.endswith("*"):
                src_path = re.search(r"(.+)V/\*+", src_path).group(1)
            if not os.path.exists(file.src_path):
                if not file.src_path.endswith("*"):
                    raise FileNotFoundError(f"Couldn't find required file:\n{file.src_path}")
