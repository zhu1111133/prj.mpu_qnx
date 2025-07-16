# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Provision of a machine server base class.
"""

import logging
import os
from typing import List

from .machine_config import MachineConfig
from .i_machine_server import IMachineServer
from .machine_client import MachineClient
from .file_interface_sftp import FileInterfaceSftp
from .test_config import TestConfig
from . import Globals

logger = logging.getLogger(__name__)


class MachineServerBase(IMachineServer):
    """
    Base class for all machine servers.

    The base class extends the interface by returning default SSH/FTP machine clients.
    It does not do any starting or stopping of targets on its own, so it can be used to
    attach to already running targets.
    """

    def __init__(self, test_config: TestConfig):
        """Construct a MachineServer with the given machine configs."""
        # The configuration of the machine server
        self.test_config = test_config
        # List of machine clients managed by the server
        self.machine_clients: List[MachineClient] = []

    def initialize(self):
        machine_clients_count = self.test_config.machines_provisioning_count
        print_machine_prefix = (machine_clients_count > 1)
        for machine_config in self.test_config.machines_config.machines[:machine_clients_count]:
            self.machine_clients.append(MachineClient(
                machine_config, self._get_file_interface(machine_config), print_machine_prefix))

    def _get_file_interface(self, machine_config: MachineConfig):
        """
        Parse the 'fileInterface' option from the machine server configuration
        and get a fileInterface matching for the machine client.

        MachineServerBase only supports "sftp".
        """
        # The base class only supports FTP for transferring files.
        file_interface = self.test_config.machines_config.machine_server.file_interface
        if file_interface and file_interface != "sftp":
            raise ValueError(
                f"Configured fileInterface \"{file_interface}\","
                "but MachineServerBase only supports sftp")
        return FileInterfaceSftp(machine_config)

    def get_machine_clients(self) -> List[MachineClient]:
        """Return the machine clients."""
        return self.machine_clients

    def start(self):
        """
        Function to start the machine server.

        This method calls 3 hooks, which let inheriting classes define
        what to do at which time:
        - _pre_start_hook
        - _start_hook
        - _post_start_hook

        """
        self._pre_start_hook()
        self._start_hook()
        self._post_start_hook()

    def _pre_start_hook(self):
        """Hook which is called before calling _start_hook."""
        pass

    def _start_hook(self):
        """Hook which can be overridden to define a start action."""
        pass

    def _post_start_hook(self):
        """Hook which is called after calling _start_hook."""
        pass

    def _do_upload(self):
        """
        Internal function, which orchestrates the machines' file interfaces to do the upload.
        """
        for machine_client, machine_config in zip(self.machine_clients, self.test_config.machines_config.machines):
            logger.debug("Preparing machine %s", machine_client.name)
            file_interface = machine_client.get_file_interface()
            file_interface.open()
            for file in machine_config.files:
                file_interface.prepare_upload(file.src_path, file.tgt_path, Globals.overwrite_test_files)
            for app in machine_config.apps:
                file_interface.prepare_upload(app.src_path, app.tgt_path, Globals.overwrite_test_files)
            for daemon in machine_config.daemons:
                file_interface.prepare_upload(daemon.src_path, daemon.tgt_path, Globals.overwrite_test_files)
            file_interface.do_upload()
