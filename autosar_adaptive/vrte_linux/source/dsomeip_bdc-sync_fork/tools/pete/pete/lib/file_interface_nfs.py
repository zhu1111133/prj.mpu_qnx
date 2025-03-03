# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Provision of a class for copying files via NFS.
"""

import logging
import os
import shutil

import paramiko

from .file_interface_base import FileInterfaceBase
from .nfs_config import NfsConfig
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


class FileInterfaceNfs(FileInterfaceBase):
    """
    File interface for downloading & uploading files via NFS.

    The NFS file interface uses a common shared directory between host and target.
    In case the target path is within the NFS, the interface will simply copy it.
    In case the target path is not within the NFS, the interface will copy
    it to the NFS and additionally create a symlink on the target.
    """

    def __init__(self, machine_config: MachineConfig, nfs_config: NfsConfig):
        super().__init__()
        # Expand configs into this class to improve readability
        # TODO: Does it really improve readability, though?
        self.name = machine_config.name
        self.ip = machine_config.ip
        self.port = machine_config.port
        self.user = machine_config.user
        self.password = machine_config.password
        self.local_share_dir = nfs_config.local_share_dir
        self.remote_share_dir = nfs_config.remote_share_dir
        self.is_connected = False
        # Paramiko SSH client used for ssh commands (if we need them)
        ssh_client = paramiko.SSHClient()
        ssh_client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
        self.ssh_client = ssh_client

    def open(self):
        if not self.is_connected:
            self.ssh_client.connect(self.ip, port=self.port, username=self.user, password=self.password,
                                    allow_agent=False, look_for_keys=False, timeout=10)
            self.is_connected = True

    def close(self):
        self.ssh_client.close()

    def _create_dirs(self, remote_dirs: set):
        list_of_dirs = sorted(remote_dirs)
        for dir in list_of_dirs:
            local_alias_dir = os.path.join(self.local_share_dir, "__ln", dir[1:])
            os.makedirs(local_alias_dir, exist_ok=True)

    def _upload_file(self, local_path: str, remote_path: str):
        local_alias_path = os.path.join(self.local_share_dir, "__ln", remote_path[1:])
        debug_str = f"Copying {local_path} to {local_alias_path}"
        logger.debug(debug_str)
        shutil.copy(local_path, local_alias_path)
        # Execute flag might be missing if it's not set during a cross-compilation
        os.chmod(local_alias_path, 0o777)

    def do_upload(self):
        # Remember all second-level files & folders for ln before calling do_upload from the
        # base. We need to get this info from the data we have actually uploaded, not from
        # what (leftovers) might be in our share locally.
        remote_dirs = list(filter(lambda x: (x.count("/") == 2), self.create_dir_entries))
        remote_file_paths = list(filter(lambda x: (x[1].count("/") == 2), self.upload_file_entries))
        remote_alias_root = os.path.join(self.remote_share_dir, "__ln")
        super().do_upload()
        for remote_dir in remote_dirs:
            remote_alias_dir = os.path.join(remote_alias_root, remote_dir[1:]) + "/"
            self._call_ln(remote_alias_dir, remote_dir)
        for remote_file_path in remote_file_paths:
            remote_alias_file_path = os.path.join(remote_alias_root, remote_file_path[1:])
            self._call_ln(remote_alias_file_path, remote_file_path)

    def _call_ln(self, src_path, tgt_path):
        """Internal callback to invoke ln on the remote machine."""
        # TODO: Race conditions on NFS with rm & ln?
        numTries = 2
        for i in range(numTries):
            ln_cmd = f"rm -rf {tgt_path} && ln -sf {src_path} {tgt_path}"
            cmd = shell_cmd(ln_cmd)
            logger.debug(f"Running ln command \"{cmd}\"")
            _stdin, stdout, _stderr = self.ssh_client.exec_command(cmd)
            tmp = stdout.readlines()
            if stdout.channel.recv_exit_status() == 0:
                return
        err_msg = "".join(tmp)
        raise ValueError(f"{self.name}: Command \"{cmd}\" failed with error:\n{err_msg}")
