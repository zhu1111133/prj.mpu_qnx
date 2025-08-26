# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Provision of a class for copying files via SFTP.
"""

import logging
import pathlib
import os
import re
from typing import List

import paramiko

from .file_interface_base import FileInterfaceBase
from .utils import Overwrite
from .machine_config import MachineConfig

logger = logging.getLogger(__name__)
logging.getLogger("paramiko").setLevel(logging.WARNING)


######################################################
# Global Variables
######################################################

# Workaround for SSH non-interactive mode to find executables
SSH_PATH_EXPORT = "export PATH=$PATH:/bin:/usr/bin:/proc/boot; "


######################################################
# Utility functions
######################################################


def shell_cmd(cmd):
    """
    Prepare a given command to be a shell command.

    This functions prepends the most common dirs to PATH in case a non-interactive
    shell is used. It additionally redirects stderr to stdout.
    """
    return SSH_PATH_EXPORT + cmd + " 2>&1"


class FileInterfaceSftp(FileInterfaceBase):
    """
    File interface for downloading & uploading files via SFTP.

    Limitations:
    Note that Overwrite.IF_DIFFERENT doesn't check the actual file contents and only compares
    the timestamps.
    """

    def __init__(self, machine_config: MachineConfig):
        super().__init__()
        # Name of the machine
        self.name = machine_config.name
        # IP of the machine
        self.ip = machine_config.ip
        # Port of machine
        self.port = machine_config.port
        # username
        self.user = machine_config.user
        # password
        self.password = machine_config.password
        # Current connection state
        self.is_connected = False
        # Paramiko SSH client used for ssh commands
        ssh_client = paramiko.SSHClient()
        ssh_client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
        self.ssh_client = ssh_client
        self.sftp_client = None

    def open(self):
        if not self.is_connected:
            self.ssh_client.connect(self.ip, port=self.port, username=self.user, password=self.password,
                                    allow_agent=False, look_for_keys=False, timeout=10)
            # Paramiko FTP client used for copying files
            self.sftp_client = self.ssh_client.open_sftp()
            self.is_connected = True

    def close(self):
        self.sftp_client.close()
        self.ssh_client.close()

    def _create_dirs(self, remote_dirs: set):
        list_of_dirs = sorted(remote_dirs)
        debug_str = "Creating remote dirs:\n " + "\n ".join(list_of_dirs)
        # print(debug_str)
        logger.debug(debug_str)
        mkdir_cmd = "mkdir -m 777 " + " ".join(list_of_dirs)
        _stdin, stdout, _stderr = self.ssh_client.exec_command(shell_cmd(mkdir_cmd))
        stdout.read()

    def _upload_file(self, local_path: str, remote_path: str, overwrite: Overwrite = Overwrite.ALWAYS):
        debug_str = f" Uploading {local_path} to {self.name}::{remote_path}"
        print(debug_str)
        logger.debug(debug_str)
        self.sftp_client.put(local_path, remote_path)
        self.sftp_client.chmod(remote_path, 0o777)
        # self.sftp_client.utime(remote_path, (0, local_mtime))
