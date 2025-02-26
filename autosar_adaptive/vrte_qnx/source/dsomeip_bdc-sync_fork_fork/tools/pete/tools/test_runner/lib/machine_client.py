# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

import os
import pathlib
import time
import paramiko

from lib import Globals
from lib.Globals import Overwrite
from . import utils


######################################################
# Global Variables
######################################################

# Workaround for SSH non-interactive mode to find executables
SSH_PATH_EXPORT = "export PATH=$PATH:/bin:/usr/bin:/proc/boot; "

LD_LIBRARY_PATH_EXPORT = "export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib; "

######################################################
# Utility functions
######################################################

# Run a shell command, will prepend PATHs to find the most common commands
# and pipe stderr to stdout


def shell_cmd(cmd):
    return SSH_PATH_EXPORT + cmd + " 2>&1"

# Run a shell command, will prepend PATHS to find most common commands,
# LD_LIBRARY_PATHs to find the VRTE libs and pipe stderr to stdout


def test_cmd(cmd):
    return SSH_PATH_EXPORT + LD_LIBRARY_PATH_EXPORT + cmd + " 2>&1"


######################################################
# Classes
######################################################

# TODO: If killing running processes is not sufficient for a reset, restart the VM itself
# TODO: This is a generic class, think about how we can best support direct mounts instead of ftp
# for copying files
# TODO: The copy semantics are still ambiguous
class MachineClient:
    """Machine client with SSH & FTP connections."""

    def __init__(self, name, ip, port, user="root", password="", print_machine_prefix=True):
        # Name of the machine
        self.name = name
        # IP of the machine
        self.ip_address = ip
        # Port of machine
        self.port = port
        # username
        self.user = user
        # password
        self.password = password
        # Decide whether we prefix print messages with the machine name
        self.print_machine_prefix = print_machine_prefix
        # Paramiko SSH client used for ssh commands
        ssh_client = paramiko.SSHClient()
        ssh_client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
        self.ssh_client = ssh_client
        self.ftp_client = None
        self.is_connected = False

    # TODO: Recursive copying not supported yet
    def copy_dir(self, src_dir, target_dir, overwrite=Overwrite.ALWAYS, matcher=None):
        """Copy a directory to the machine, optional defines for overwrite behavior and a file path matcher."""
        # Create directory, if it doesn't exist yet
        stdin, stdout, stderr = self.ssh_client.exec_command(shell_cmd("mkdir -p " + target_dir))
        stdout.read()
        existing_files = self.ftp_client.listdir(target_dir)
        for entry in os.listdir(src_dir):
            src_file_path = os.path.join(src_dir, entry)
            target_file_path = os.path.join(target_dir, entry)
            if (matcher is None) or matcher(src_file_path):
                copy = True
                src_mtime = int(pathlib.Path(src_file_path).stat().st_mtime)
                if any(entry == x for x in existing_files):
                    target_mtime = self.ftp_client.stat(target_file_path).st_mtime
                    if ((overwrite == Overwrite.NEVER) or
                        (overwrite == Overwrite.IF_NEWER) and (src_mtime < target_mtime) or
                            (overwrite == Overwrite.IF_DIFFERENT) and (src_mtime == target_mtime)):
                        copy = False
                if copy:
                    print(" Copying file to target: " + entry)
                    self.ftp_client.put(src_file_path, target_file_path)
                    self.ftp_client.chmod(target_file_path, 0o777)
                    self.ftp_client.utime(target_file_path, (0, src_mtime))

    def copy_file(self, src_file_path, target_file_path, overwrite=Overwrite.ALWAYS):
        """Copy a single file to the machine, optional define for overwrite behavior."""
        # TODO: Don't use listdir of the ftpClient, find a better way
        # Then we can reuse it in copyDir properly
        # Create directory, if it doesn't exist yet
        target_dir = os.path.dirname(target_file_path)
        stdin, stdout, stderr = self.ssh_client.exec_command(shell_cmd("mkdir -p " + target_dir))
        stdout.read()
        existing_files = self.ftp_client.listdir(target_dir)
        target_file_name = os.path.basename(target_file_path)
        copy = True
        src_mtime = int(pathlib.Path(src_file_path).stat().st_mtime)
        if (any(target_file_name == x for x in existing_files)):
            tgtMTime = self.ftp_client.stat(target_file_path).st_mtime
            if ((overwrite == Overwrite.NEVER) or
                (overwrite == Overwrite.IF_NEWER) and (src_mtime < tgtMTime) or
                    (overwrite == Overwrite.IF_DIFFERENT) and (src_mtime == tgtMTime)):
                copy = False
        if copy:
            print(" Copying file to target: " + target_file_name)
            self.ftp_client.put(src_file_path, target_file_path)
            self.ftp_client.chmod(target_file_path, 0o777)
            self.ftp_client.utime(target_file_path, (0, src_mtime))

    def copy(self, src_path, target_path, overwrite=Overwrite.ALWAYS):
        """Generic copy function to copy files and folders."""
        if os.path.isfile(src_path):
            src_file_path = src_path
            parts = os.path.split(target_path)
            if "." in parts[1]:
                target_file_path = target_path
            else:
                target_file_path = os.path.join(target_path, os.path.split(src_file_path)[1])
            self.copy_file(src_file_path, target_file_path, overwrite)
        # TODO: Implement folder copy
        else:
            raise ValueError("Source path is a folder or doesn't exist.")

    # TODO enhancement idea: If fileObj is a string, create a file object
    def execute(self, cmd, print_output=False, console_prefix=None, log_file=None,
                check_abort_callback=None, stdout_callback=None):
        """
        Execute a (blocking) command on the machine and return its exit status, optionally print its stdout and log to a file.

        :param cmd: The command which is executed
        :param print_output: Flag to decide whether command output will be printed to console
        :param console_prefix: Additional prefix, which will be printed on the console
        :param log_file: A fileobject, which can additionally be logged to
        :param check_abort_callback: A callback function which shall return a true/false flag for aborting the command
        :param stdout_callback: A function which is called everytime a new line is available in stdout
        """
        # Assemble the full prefix
        prefix = ""
        prefixes = list()
        if self.print_machine_prefix:
            prefixes.append("[" + self.name + "]")
        if console_prefix is not None:
            prefixes.append(console_prefix)
        if prefixes:
            prefix = "".join(prefixes) + " "
        # Execute and block until finished
        stdin, stdout, stderr = self.ssh_client.exec_command(cmd, get_pty=True)
        cur_line = ""
        while not stdout.channel.exit_status_ready():
            if stdout.channel.recv_ready():
                while (stdout.channel.recv_ready()):
                    cur_line += stdout.read(1).decode()
                    if cur_line.endswith('\n'):
                        utils.print_and_log(
                            prefix, cur_line[:-1], log_file, print_output)
                        if(stdout_callback is not None):
                            stdout_callback(cur_line)
                        cur_line = ""
            else:
                time.sleep(1)
            abort = Globals.Abort
            # TODO: Doesn't work yet
            # if (check_abort_callback is not None):
            #    abort |= check_abort_callback()
            if abort:
                stdout.channel.close()
                break
        # The first line needs to be read separately, in case we already have a part of a line
        cur_line += stdout.readline()
        utils.print_and_log(prefix, cur_line[:-1], log_file, print_output)
        for line in stdout:
            utils.print_and_log(prefix, line[:-1], log_file, print_output)
        exit_status = stdout.channel.recv_exit_status()
        utils.print_and_log(prefix, "COMMAND EXIT STATUS: " +
                            str(exit_status), log_file, print_output)
        return exit_status

    def reset(self):
        """Reset a machine to a known state."""
        # TODO: Implement real resets with modes (e.g. kill all but some processes,
        # reboot, delegate to kill & restart in case of local test framework etc.)

    def close(self):
        if self.is_connected:
            self.ssh_client.close()
            self.ftp_client.close()
        self.is_connected = False

    def reconnect(self):
        self.close()
        self.connect()

    def connect(self):
        self.ssh_client.connect(self.ip_address, port=self.port, username=self.user, password=self.password,
                                allow_agent=False, look_for_keys=False, timeout=10)
        # Paramiko FTP client used for copying files
        self.ftp_client = self.ssh_client.open_sftp()
        self.is_connected = True
