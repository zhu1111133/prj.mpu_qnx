# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************
"""
MachineServer implementation for deploying QNX machines via QEMU without external dependencies.

This module provides a MachineServer, which is based on the bash code from the old COM Test FW.

TODO:
- Clean up the existing bash scripting and migrate to python.
"""

import logging

from .file_interface_sftp import FileInterfaceSftp
from .file_interface_nfs import FileInterfaceNfs
from .machine_config import MachineConfig
from .machine_server_base import MachineServerBase, TestConfig
from .nfs_config import NfsConfig
from .token_replacer import TokenReplacer
from pete.scripts import qemu_machines

logger = logging.getLogger(__name__)

# NFS dirs are hard-coded for now in the scripts
NFS_LOCAL_SHARE_DIR = qemu_machines.NFS_LOCAL_SHARE_DIR
NFS_REMOTE_SHARE_DIR = qemu_machines.NFS_REMOTE_SHARE_DIR


class MachineServerQemuQnxStandalone(MachineServerBase):
    """Standalone machine server to provide QNX QEMU machines."""

    def __init__(self, test_config: TestConfig):
        """Construct a MachineServer with the given machine configs."""
        super().__init__(test_config)
        # TODO:
        # Many parts of the machine config are actually hard-coded.
        # At least assert for the known limitations for now.
        for i, machine_config in enumerate(test_config.machines_config.machines):
            test_ip = f"192.168.111.1{i}"
            if machine_config.ip != test_ip:
                raise ValueError(f"IP of machine no. {i} only supports setting {test_ip}.")
        # Info whether the machines are currently running or not
        self.running = False

    def _start_hook(self):
        logger.debug("Starting machines")
        qemu_machines.start_vms(self.test_config.machines_provisioning_count)
        self.running = True

    def _post_start_hook(self):
        self._do_upload()

    def stop(self):
        logger.debug("Stopping machines")
        if self.running:
            qemu_machines.kill_vms()

    def _get_file_interface(self, machine_config: MachineConfig):
        """
        Parse the 'fileInterface' option from the machine server configuration.

        MachineServerQemuQnxStandalone supports "sftp" and ""nfs.
        TODO: qcow2 support. How to? We need to get hotswapping to work probably.
        """
        file_interface: str = self.test_config.machines_config.machine_server.file_interface
        if file_interface and file_interface not in {"sftp", "nfs"}:
            raise ValueError(
                f"Configured fileInterface \"{file_interface}\","
                "but MachineServerQemuQnxStandalone only supports sftp & nfs")

        if file_interface and file_interface == "nfs":
            # Take over the initialization from machine_client_nfs.py
            nfs_config = NfsConfig()
            token_replacer = TokenReplacer({"${machine_ip_end}": machine_config.ip.split(".")[-1]})
            nfs_config.local_share_dir = token_replacer.replaceInString(NFS_LOCAL_SHARE_DIR)
            nfs_config.remote_share_dir = NFS_REMOTE_SHARE_DIR
            return FileInterfaceNfs(machine_config, nfs_config)
        else:
            return FileInterfaceSftp(machine_config)
