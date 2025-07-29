# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Provision of a machine client with a SSH shell and a file interface.
"""

from concurrent.futures import ThreadPoolExecutor
import logging
import time
import paramiko

from .i_file_interface import IFileInterface
from .machine_config import MachineConfig
from .app import App
from . import utils
from .Globals import test_logger
from . import Globals

logger = logging.getLogger(__name__)

######################################################
# Global Variables
######################################################

# Workaround for SSH non-interactive mode to find executables
SSH_PATH_EXPORT = "export PATH=$PATH:/bin:/usr/bin:/proc/boot; "
# The typical place for our libraries
LD_LIBRARY_PATH_EXPORT = "export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib; "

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

# Run a shell command, will prepend PATHS to find most common commands,
# LD_LIBRARY_PATHs to find the VRTE libs and pipe stderr to stdout


def test_cmd(cmd):
    """
    Prepare a given command to be a test (=run app) command.

    This functions prepends the most common dirs to PATH & LD_LIBRARY_PATH
    in case a non-interactive shell is used. It additionally redirects stderr to stdout.
    """
    return SSH_PATH_EXPORT + LD_LIBRARY_PATH_EXPORT + cmd + " 2>&1"


######################################################
# Classes
######################################################

class MachineClient:
    """
    Machine client with SSH & a customizable file interface.

    Remark:
    As files are provisioned by the machine server, the server is usually also the
    instance providing the machine client. The decision of the file interface implementation
    depends on the capabilities of the server.
    """

    def __init__(self, machine_config: MachineConfig, file_interface: IFileInterface,
                 print_machine_prefix: bool = True):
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
        # Decide whether we prefix print messages with the machine name
        self.prefix = ""
        if print_machine_prefix:
            self.prefix = f"[{self.name}]"
        # Paramiko SSH client used for ssh commands
        ssh_client = paramiko.SSHClient()
        ssh_client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
        self.ssh_client = ssh_client
        self.file_interface = file_interface
        self.is_connected = False
        # List of apps that will be running on the machine
        # HINT: The machine clients get constructed during the machine server's
        # initialize call, so this moment also determines from when changes in
        # a machine config will not be considered any longer.
        self.apps: list[App] = []
        for app_config in machine_config.apps:
            self.apps.append(App(app_config))
        # List of daemons that will be running on the machine
        self.daemons: list[App] = []
        for daemon_config in machine_config.daemons:
            self.daemons.append(App(daemon_config))

    def connect(self):
        """Connect to the machine."""
        if not self.is_connected:
            logger.debug("Connecting to machine %s", self.name)
            self.ssh_client.connect(self.ip, port=self.port, username=self.user, password=self.password,
                                    allow_agent=False, look_for_keys=False, timeout=10)
            self.is_connected = True

    def close(self):
        """Close the connection to the machine (=disconnect)."""
        if self.is_connected:
            self.file_interface.close()
            self.ssh_client.close()
            self.is_connected = False

    def get_file_interface(self):
        """Get access to the file interface used to upload & download files to the machine."""
        return self.file_interface

    def execute(self, cmd, console_prefix=None,
                stdout_callback=None, check_abort_callback=None) -> int:
        """
        Execute a (blocking) command on the machine and return its exit status,
        optionally print its stdout and log to a file.

        :param cmd: The command which is executed
        :param print_output: Flag to decide whether command output will be printed to console
        :param console_prefix: Additional prefix, which will be printed on the console
        :param check_abort_callback: A callback function which shall return a true/false flag for aborting the command
        :param stdout_callback: A function which is called everytime a new line is available in stdout
        """
        # Assemble the full prefix
        prefix = self.prefix
        if console_prefix is not None:
            prefix += f"{console_prefix} "
        # Execute and block until finished
        log_str = f"{self.name}: Executing cmd \"{cmd}\""
        logger.debug(log_str)
        _stdin, stdout, _stderr = self.ssh_client.exec_command(cmd, get_pty=True)

        # HINT:
        # We need to read the data per character to print it per line
        cur_line = ""
        while not stdout.channel.exit_status_ready():
            if stdout.channel.recv_ready():
                while stdout.channel.recv_ready():
                    cur_line += stdout.read(1).decode()
                    if cur_line.endswith('\n'):
                        test_logger.info(prefix + cur_line[:-1])
                        if stdout_callback is not None:
                            stdout_callback(cur_line)
                        cur_line = ""
            else:
                time.sleep(0.5)
            abort = utils.abort
            # TODO: Doesn't work yet
            # if (check_abort_callback is not None):
            #    abort |= check_abort_callback()
            if abort:
                stdout.channel.close()
                break

        # The first line needs to be read separately, in case we already received a part of a line
        cur_line += stdout.readline()
        if (cur_line):
            test_logger.info(prefix + cur_line[:-1])
        for line in stdout:
            test_logger.info(prefix + line[:-1])
        exit_status = stdout.channel.recv_exit_status()
        log_str = f"{self.name}: Cmd returned with exit status {exit_status}: \"{cmd}\""
        logger.debug(log_str)
        test_logger.info(prefix + "COMMAND EXIT STATUS: " + str(exit_status))
        return exit_status

    def run_app(self, app: App):
        """Run a given app on this machine."""
        for interceptor in Globals.environment.interceptors:
            interceptor.pre_run_app_hook(app, self)
        # Assemble the full command
        cmds = list()
        for key in app.env:
            cmds.append("export " + key + "=" + app.env[key])
        cmds.append("cd " + app.working_dir)
        # TODO: Refactor the gtest dependency and hard-coded xml path
        # if app.gtest == "true":
        #     app.args.append("--gtest_output=xml:/opt/logs/xml/")

        # Always merge stderr into stdout, we are not interested in
        # looking at both pipes individually
        cmds.append(app.path + " " + " ".join(app.args) + " 2>&1")
        cmd = "; ".join(cmds)
        prefix = f"[{app.name}]"
        test_logger.info(self.prefix + f" Starting app {app.name}")
        app.start()
        app.exit_status = self.execute(cmd, prefix, app._stdout_callback)
        return app.exit_status

    def start_app(self, app: App, thread_executor: ThreadPoolExecutor):
        """Start a given app on this machine."""
        app.future = thread_executor.submit(self.run_app, app)
