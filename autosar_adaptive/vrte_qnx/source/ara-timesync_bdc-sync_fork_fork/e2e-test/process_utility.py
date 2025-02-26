#!/usr/bin/env python3
# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# (c) [2024] ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy,
# use or distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ================================================================================

# pylint: disable=too-many-lines
"""ProcessUtility class definition, used for remote executable processes and their handling."""

from __future__ import annotations

import atexit
import logging
import re
import threading
import time
from pathlib import PosixPath
from signal import Signals
from typing import Callable, List, Optional, Union

from paramiko.channel import ChannelFile

from pytatoo.ssh.ssh_client import SshClient
from pytatoo.target.connection_details import ConnectionDetails
from pytatoo.target.google_test_process_configuration import (
    GoogleTestProcessConfiguration,
)
from pytatoo.target.process_info import ProcessInfo
from pytatoo.target.process_state import ProcessState
from pytatoo.target.target_os_commands import TargetOsCommands
from pytatoo.variants import Variants
from process_configuration_utility import ProcessConfigurationUtility

LOGGER: logging.Logger = logging.getLogger(__name__)


class ProcessUtility:   # pylint: disable=too-many-instance-attributes, too-many-public-methods

    def __init__(
            self,
            connection: Union[SshClient, ConnectionDetails],
            process_configuration: Union[ProcessConfigurationUtility, GoogleTestProcessConfiguration]
        ):

        self.__ssh_client: SshClient

        if isinstance(connection, SshClient):
            self.__ssh_client = connection
            if not self.__ssh_client.connected:
                self.__ssh_client.connect()
        else:
            self.__ssh_client = SshClient(connection_details=connection)
            self.__ssh_client.connect()

        self.__stdout_callbacks: List[Callable[[ProcessUtility, str], None]] = []
        self.__stderr_callbacks: List[Callable[[ProcessUtility, str], None]] = []
        self.__check_process_status_callback: Optional[Callable[[ProcessUtility, str], Optional[ProcessState]]] = None
        self.__state_callbacks: List[Optional[Callable[[ProcessUtility, ProcessState], None]]] = []
        self.__stdout: Optional[ChannelFile] = None
        self.__stderr: Optional[ChannelFile] = None
        self.__exit_code: Optional[int] = None
        self.__state: ProcessState = ProcessState.INITIALIZED
        self.__process_info: ProcessInfo = ProcessInfo(pid=-1, ppid=-1, name='None')
        self.__process_configuration: Union[ProcessConfigurationUtility, GoogleTestProcessConfiguration] = process_configuration  # pylint: disable=line-too-long  # noqa: E501
        self.__thread_control: Optional[threading.Thread] = None
        self.__thread_events: Optional[threading.Thread] = None
        self.__stdout_list: List = []
        self.__stderr_list: List = []
        # __request_termination is a flag to indicate that the process should be terminated.
        # It is mainly used in the control thread to stop the control loop.
        self.__request_termination: bool = False

        if self.__process_configuration.log_stdout:
            self.__stdout_callbacks.append(self.__stdout_log_callback)

        if self.__process_configuration.log_stderr:
            self.__stderr_callbacks.append(self.__stderr_log_callback)

        if self.__process_configuration.log_path_stdout is not None:
            # Create stdout report path if configured and does not exist.
            self.__process_configuration.log_path_stdout.parent.mkdir(parents=True, exist_ok=True)
            self.__stdout_callbacks.append(self.__stdout_log_file_callback)

        if self.__process_configuration.log_path_stderr is not None:
            # Create stderr report path if configured and does not exist.
            self.__process_configuration.log_path_stderr.parent.mkdir(parents=True, exist_ok=True)
            self.__stderr_callbacks.append(self.__stderr_log_file_callback)

        # Buffers for the stdout and stderr output streams for writing to log files.
        self.__stdout_file_buffer: str = ''
        self.__stderr_file_buffer: str = ''

        atexit.register(self.__write_logfiles)

    def __write_logfiles(self):
        """Write stdout and stderr stream buffers to log files if configured.

        This method is automatically called on exit of the application.
        """
        if self.__process_configuration.log_path_stdout is not None:
            LOGGER.debug('[%s] Writing stdout log stream buffers to log files.', self.process_name)
            with open(self.__process_configuration.log_path_stdout, 'w', encoding='UTF-8') as log_file:
                log_file.write(self.__stdout_file_buffer)

        if self.__process_configuration.log_path_stderr is not None:
            LOGGER.debug('[%s] Writing stderr log stream buffers to log files.', self.process_name)
            with open(self.__process_configuration.log_path_stderr, 'w', encoding='UTF-8') as log_file:
                log_file.write(self.__stderr_file_buffer)

    @property
    def stdout(self) -> Optional[ChannelFile]:
        """Get the paramiko ssh stdout channel.

        Returns:
            self.__stdout.
        """
        return self.__stdout

    @property
    def stderr(self) -> Optional[ChannelFile]:
        """Get the paramiko ssh stderr channel.

        Returns:
            self.__stderr.
        """
        return self.__stderr

    @property
    def stdout_callbacks(self) -> List[Callable[[ProcessUtility, str], None]]:
        """Get the list of stdout callbacks.

        Returns:
            List[Callable[[ProcessUtility, str], None]]: Stdout callbacks configured.
        """
        return self.__stdout_callbacks

    @stdout_callbacks.setter
    def stdout_callbacks(self, callbacks: List[Callable[[ProcessUtility, str], None]]):
        """Set a list of stdout callbacks.

        Args:
            callbacks (List[Callable[[ProcessUtility, str], None]]): Callbacks for stdout.
        """
        self.__stdout_callbacks = callbacks

    def append_stdout_callback(self, callback: Callable[[ProcessUtility, str], None]):
        """Add a stdout callback.

        Args:
            callback (Callable[[ProcessUtility, str], None]): Callback for stdout.
        """
        self.__stdout_callbacks.append(callback)

    @property
    def stderr_callbacks(self) -> List[Callable[[ProcessUtility, str], None]]:
        """Get the stderr callbacks.

        Returns:
            List[Callable[[ProcessUtility, str], None]]: Stderr callbacks configured.
        """
        return self.__stderr_callbacks

    @stderr_callbacks.setter
    def stderr_callbacks(self, callbacks: List[Callable[[ProcessUtility, str], None]]):
        """Set a list of stderr callbacks.

        Args:
            callbacks (List[Callable[[ProcessUtility, str], None]]): Callbacks for stderr.
        """
        self.__stderr_callbacks = callbacks

    def append_stderr_callback(self, callback: Callable[[ProcessUtility, str], None]):
        """Add a stderr callback.

        Args:
            callback (Callable[[ProcessUtility, str], None]): Callback for stderr.
        """
        self.__stderr_callbacks.append(callback)

    @property
    def check_process_status_callback(self) -> Optional[Callable[[ProcessUtility, str], Optional[ProcessState]]]:
        """Get the current check process status callback.

        Returns:
            Check process status callback configured.
        """
        return self.__check_process_status_callback

    @check_process_status_callback.setter
    def check_process_status_callback(self, callback: Callable[[ProcessUtility, str], Optional[ProcessState]]):
        """Set the check process status callback.

        Args:
            callback (Callable[[ProcessUtility, str], ProcessState]): Callback for process status.
        """
        self.__check_process_status_callback = callback

    def append_state_callback(self, callback: Callable[[ProcessUtility, ProcessState], None]):
        """Add a state callback.

        Args:
            callback (Callable[[ProcessUtility, ProcessState], None]): Callback for state change.
        """
        self.__state_callbacks.append(callback)

    @property
    def exit_code(self) -> Optional[int]:
        """Exit code of the process.

        The exit code might be None in some cases, e.g. if the process is terminated using the stop() method and has
        no process monitoring enabled.

        Returns:
            Optional[int]: Exit code of process execution.
        """
        return self.__exit_code

    @property
    def state(self) -> ProcessState:
        """Returns the state of the executed process.

        Returns:
            ProcessState: State of process executed.
        """
        return self.__state

    @property
    def process_info(self) -> ProcessInfo:
        """Getter method for __process_info.

        Return:
            ProcessInfo: Unix process information the process.
        """
        return self.__process_info

    def set_pid(self, pid: int):
        """Sets the PID of the current process.

        This is not required in "normal" operation as either the PID is not of interest (e.g. short lived processes)
        or the PID is automatically fetched (e.g. processes that monitor the status). A use case is the usage of
        Unix daemon processes that fork and the PID of the parent process is not the PID of the actual process.

        Args:
            pid (int): PID of the process.
        """
        self.__process_info = ProcessInfo(pid=pid, ppid=0, name=self.__process_info.name)

    @property
    def process_name(self) -> str:
        """Gets the process name from the process configuration.

        Returns:
            str: ProcessUtility name.
        """
        if self.__process_configuration.name is None:
            return '<unknown>'
        return self.__process_configuration.name

    @property
    def process_configuration(self) -> Union[ProcessConfigurationUtility, GoogleTestProcessConfiguration]:
        """Gets the process configuration.

        Returns:
            Union[ProcessConfigurationUtility, GoogleTestProcessConfiguration]: ProcessUtility configuration.
        """
        return self.__process_configuration

    def is_running(self) -> bool:
        """Checks if the process is running.

        Returns:
            bool: True if the process is running.
        """
        if self.__process_configuration.monitor_process:
            return self.state == ProcessState.RUNNING and self.__check_process_in_process_list()
        return self.state == ProcessState.RUNNING

    def is_terminated(self, include_termination_request: bool = True) -> bool:
        """Checks if the process is terminated.

        Args:
            include_termination_request (bool, optional): Include termination request in check. Defaults to True.

        Returns:
            bool: True if the process is terminated.
        """
        return self.state == ProcessState.TERMINATED or (include_termination_request and self.__request_termination)

    def is_failed(self) -> bool:
        """Checks if the process is failed.

        Returns:
            bool: True if the process is failed.
        """
        return self.state == ProcessState.FAILED

    def is_starting(self) -> bool:
        """Checks if the process is starting.

        Returns:
            bool: True if the process is starting.
        """
        return self.state == ProcessState.STARTING

    def wait_for_running(self, timeout: float = 60.0):
        """Wait for the process to be in running state or the timeout to expire.

        Args:
            timeout (float, optional): Time in seconds to wait until process is running. Defaults to 60.0 seconds.

        Raises:
            TimeoutError: Raised if process is not running within timeout specified.
        """
        timeout_expire: float = time.time() + timeout
        while not self.is_running():
            if time.time() > timeout_expire:
                self.__set_process_state(ProcessState.FAILED)
                raise TimeoutError('ProcessUtility not running within the timeout specified.')
            time.sleep(0.1)

    def wait_for_termination(self, timeout: float = 60.0, cancel_when_failed: bool = True):
        """Wait for the process to be terminated or the timeout to expire.

        Args:
            timeout (float, optional): Timeout in seconds to check whether the process is terminated. Defaults to
                                       60.0 seconds.
            cancel_when_failed (bool, optional): If set, the method will return when the process is changing to failed
                                                 state. Defaults to True.

        Raises:
            TimeoutError: Raised if process is not terminated within timeout specified.
        """
        timeout_expire: float = time.time() + timeout
        log_expire: float = time.time() + 2.0
        while not self.is_terminated():
            if cancel_when_failed and self.is_failed():
                LOGGER.warning('[%s] ProcessUtility failed, canceling wait for termination.', self.process_name)
                return

            if time.time() > timeout_expire:
                raise TimeoutError('ProcessUtility not terminated within the timeout specified.')

            if time.time() > log_expire:
                LOGGER.info('[%s] Waiting for process termination.', self.process_name)
                log_expire = time.time() + 2.0

            time.sleep(0.1)

    @staticmethod
    def __match_name(process_name: str, string: str) -> bool:
        """Matches process name in string.

        Args:
            process_name (str): ProcessUtility name to match.
            string (str): String to match against.

        Returns:
            bool: True if process name is found in string.
        """
        pattern: str = fr'(^|.*?\s)({re.escape(process_name)})(\s|$)'
        return bool(re.search(pattern, string))

    def __get_process_list(self) -> List[str]:
        """Get process list from the target using the appropriate command abstraction.

        Returns:
            List[str]: ProcessUtility command output from the target.
        """
        process_list_command: str = TargetOsCommands.get_process_list()
        exit_code, stdout, stderr = self.__ssh_client.exec_command_blocking(process_list_command)
        if exit_code != 0:
            LOGGER.error('[%s] Failed to get process list from target, exit code: %s', self.process_name, exit_code)
            LOGGER.error('[%s] STDOUT: %s', self.process_name, stdout)
            LOGGER.error('[%s] STDERR: %s', self.process_name, stderr)
            raise RuntimeError('Failed to get process list from target.')

        return stdout.split('\n')

    def __get_os_name(self) -> str:
        """Get the target operating system name.

        Returns:
            str: Target operating system name.
        """
        variant_data = Variants().variant_data

        if variant_data.target_info is None:
            LOGGER.error('[%s] No target_info field in variant management found.', self.process_name)
            raise RuntimeError('Invalid variant management package.')

        os_name = variant_data.target_info.operating_system.name
        return os_name

    def __is_os_neutrino(self) -> bool:
        """Check whether the target OS is QNX.

        Returns:
            bool: True if the target OS is QNX.
        """
        os_name: str = self.__get_os_name()
        return os_name.lower() == 'neutrino'

    def __is_os_linux(self) -> bool:
        """Check whether the target OS is Linux.

        Returns:
            bool: True if the target OS is Linux.
        """
        os_name: str = self.__get_os_name()
        return os_name.lower() == 'linux'

    def __check_process_in_process_list(self) -> bool:
        """Check if the process is in the process list.

        Returns:
            bool: True if the process is in the process list.
        """
        process_list: List = self.__get_process_list()

        # process_name: str = str(self.__process_configuration.executable_path)
        process_name: str = str(self.__process_configuration.actual_process_name)

        if self.__is_os_neutrino():
            # Skip the first character in the process list as the the pidin returns process name(command) without the
            # first character.
            # Eg: '/opt/vrte/bin/exec' is listed as 'opt/vrte/bin/exec' in pidin output.
            process_name = process_name[1:]

        for line in process_list:
            if ProcessUtility.__match_name(process_name, line):
                return True

        return False

    def __get_process_info(self):
        """Get process information from the target."""
        process_list: List = self.__get_process_list()

        os_name: str = self.__get_os_name()
        # process_name: str = str(self.__process_configuration.executable_path)
        process_name: str = str(self.__process_configuration.actual_process_name)
        line_content: List

        if self.__is_os_neutrino():
            # Skip the first character in the process list as the the pidin returns process name(command) without the
            # first character.
            # Eg: '/opt/vrte/bin/exec' is listed as 'opt/vrte/bin/exec' in pidin output.
            process_name = process_name[1:]
            for line in process_list:
                if ProcessUtility.__match_name(process_name, line):
                    line_content = line.split()
                    self.__process_info = ProcessInfo(
                        pid=int(line_content[0]),
                        ppid=int(line_content[2]),
                        name=process_name
                    )

        elif self.__is_os_linux():
            for line in process_list:
                if ProcessUtility.__match_name(process_name, line):
                    line_content = line.split()
                    self.__process_info = ProcessInfo(pid=int(line_content[0]), name=process_name)

        else:
            LOGGER.error('[%s] Functionality not implemented for %s', self.process_name, os_name)
            raise NotImplementedError('Functionality not implemented')

        LOGGER.debug('[%s] Fetched process info: %s', self.process_name, self.__process_info)

    def __build_command(self) -> str:
        """Builds the command to execute on the target.

        Returns:
            str: Command to execute on the target.
        """
        command: list = []

        LOGGER.info('[%s] Building up command for process startup.', self.process_name)
        command.append(f'cd {self.__process_configuration.working_directory}')
        if self.__process_configuration.pre_execution_command:
            command.append(self.__process_configuration.pre_execution_command)

        sub_command: list = []
        process_name: str = self.__process_configuration.name  # type: ignore
        sub_command.append(f'PROCESSIDENTIFIER={process_name}')

        env_list: list = []
        for key, value in self.__process_configuration.environment_variables.items():
            env_list.append(f'{key}={value}')

        sub_command.append(' '.join(env_list))
        sub_command.append(self.__get_security_enabled_command(str(self.__process_configuration.executable_path)))
        sub_command.append(' '.join(self.__process_configuration.arguments))

        if self.__process_configuration.log_to_file:
            executable_name: str = self.__process_configuration.executable_path.name
            sub_command.append(f'2> /tmp/{executable_name}-err.log > /tmp/{executable_name}.log')

        command.append(' '.join(sub_command))

        command_string: str = ' && '.join(command)

        return command_string

    def __get_security_enabled_command(self, command: str) -> str:
        """Method to build up the security enabled command from given command.

        Currently this is only supported on QNX operating systems. On other operating systems this method will return
        the unaltered command as is.

        On QNX the command will be wrapped with the /bin/on command and the security policy type will be added if
        configured. See https://www.qnx.com/developers/docs/7.1/#com.qnx.doc.neutrino.utilities/topic/o/on.html.

        Args:
            command (str): Command to execute on target.

        Returns:
            str: Security enabled command if supported.
        """
        if self.__process_configuration.uid is not None or \
           self.__process_configuration.neutrino_secpol_type is not None:

            if not self.__is_os_neutrino() and self.__process_configuration.neutrino_secpol_type is not None:
                LOGGER.warning(
                    '[%s] Neutrino security policy is only supported on QNX operating systems.',
                    self.process_name
                )
                return command

            on_command: List[str] = ['/bin/on']
            # Add UID, GID and SGIDs to the command if configured.
            user_command: Optional[str] = self.__get_user_command()
            if user_command:
                on_command.append(user_command)

            # On QNX add security policy type if configured.
            if self.__is_os_neutrino() and self.__process_configuration.neutrino_secpol_type is not None:
                if isinstance(self.__process_configuration.neutrino_secpol_type, str):
                    on_command.append(f'-T {self.__process_configuration.neutrino_secpol_type}')
                elif isinstance(self.__process_configuration.neutrino_secpol_type, PosixPath):
                    on_command.append(f'-T {self.__process_configuration.neutrino_secpol_type.name}')
                    on_command.append(f'-S {self.__process_configuration.neutrino_secpol_type.parent}')

            on_command.append(command)

            # At the end the constructed command looks like this (max. features):
            # /bin/on -u 1000:1000,1001,1002 -S /etc/security/policy -T policy /opt/vrte/bin/exec
            LOGGER.info('Constructed security enabled command: %s', ' '.join(on_command))
            return ' '.join(on_command)

        return command

    def __get_user_command(self) -> Optional[str]:
        """Method to return user command with uid,gid,sgid configured.

        Returns:
            str: User command with uid,gid,sgid configured. Returns None if uid is not configured.
        """
        if self.__process_configuration.uid is not None:
            user_command: str = f'-u {self.__process_configuration.uid}'
            if self.__process_configuration.gid is not None:
                user_command += f':{self.__process_configuration.gid}'
            if self.__process_configuration.sgids is not None:
                if self.__process_configuration.gid is None:
                    user_command += ':'
                else:
                    user_command += ','
                user_command += ','.join([str(sgid) for sgid in self.__process_configuration.sgids])

            return user_command

        return None

    def __process_startup_logwatcher(self):
        """ProcessUtility startup checks using log watcher."""
        try:
            LOGGER.info('[%s] Checking start of process with LogWatcher', self.process_name)

            if self.__process_configuration.log_watcher_log_file is None:
                LOGGER.error('[%s] Log watcher log file is not set.', self.process_name)
                raise RuntimeError('Log watcher log file is not set.')

            if self.__process_configuration.log_watcher_string is None:
                LOGGER.error('[%s] Log watcher string is not set.', self.process_name)
                raise RuntimeError('Log watcher string is not set.')

            # mypy is ignored here as we check logwatcher_start being not None before calling this method.
            self.__process_configuration.logwatcher_start.wait_for_string(  # type: ignore
                self.__process_configuration.log_watcher_log_file,
                self.__process_configuration.log_watcher_string
            )
            LOGGER.info('[%s] Startup string found. ProcessUtility is running.', self.process_name)
            self.__set_process_state(ProcessState.RUNNING)

        except TimeoutError:
            LOGGER.error('[%s] TimeOutError - String: %s not found in %s. ProcessUtility failed.',
                         self.process_name,
                         self.__process_configuration.log_watcher_string,
                         self.__process_configuration.log_watcher_log_file)
            self.stop(force=True)
            # Set process state to failed after trying to stop it as stop() sets the state to terminated.
            self.__set_process_state(ProcessState.FAILED)

    def __process_startup_callback(self):
        """ProcessUtility startup checks using user defined callback."""
        LOGGER.info('[%s] Checking start of process with user defined status callback.', self.process_name)
        # Wait as long as process is in starting state but not terminated or failed.
        # To avoid long hangs limit startup to 60 seconds.
        startup_timeout_limit: float = time.time() + 60.0
        while self.is_starting() and not self.is_terminated() and not self.is_failed():
            line: Optional[str] = None
            if self.__stderr_list:
                line = self.__stderr_list.pop(0)
            elif self.__stdout_list:
                line = self.__stdout_list.pop(0)

            if line:
                # mypy is ignored here as we check check_process_status_callback being not None before calling this
                # method.
                callback_result: Optional[ProcessState] = self.__check_process_status_callback(self, line)  # type: ignore  # pylint: disable=line-too-long
                if callback_result is not None:
                    self.__set_process_state(callback_result)
                line = None

            if time.time() > startup_timeout_limit:
                LOGGER.error('[%s] Timeout while waiting for process to start.', self.process_name)
                self.stop(force=True)
                return

            time.sleep(0.0001)

    def __process_startup_checks(self):
        """ProcessUtility startup checks.

        This method is blocking.
        """
        if self.__process_configuration.optional:
            LOGGER.debug(
                '[%s] ProcessUtility is optional, skipping startup checks and setting state to running.',
                self.process_name
            )
            self.__set_process_state(ProcessState.RUNNING)
            return

        if self.__process_configuration.logwatcher_start:
            self.__process_startup_logwatcher()
        elif self.__check_process_status_callback:
            self.__process_startup_callback()

        else:
            LOGGER.info('[%s] Checking start of process with process list.', self.process_name)
            if self.__check_process_in_process_list():
                LOGGER.info('[%s] ProcessUtility found in process list, set state running.', self.process_name)
                self.__set_process_state(ProcessState.RUNNING)
            else:
                LOGGER.error('[%s] ProcessUtility is not found in process list. ProcessUtility is not running.', self.process_name)
                self.stop()
                # Set process state to failed after trying to stop it as stop() sets the state to terminated.
                self.__set_process_state(ProcessState.FAILED)
                return

        LOGGER.debug('[%s] ProcessUtility startup checks done.', self.process_name)

    def __stdout_log_callback(self, process: ProcessUtility, line: str):  # pylint: disable=unused-argument
        """Callback method for stdout logging.

        Args:
            process (ProcessUtility): ProcessUtility object.
            line (str): Line to log.
        """
        LOGGER.info('[%s] STDOUT: %s', self.process_name, line)

    def __stderr_log_callback(self, process: ProcessUtility, line: str):  # pylint: disable=unused-argument
        """Callback method for stderr logging.

        Args:
            process (ProcessUtility): ProcessUtility object.
            line (str): Line to log.
        """
        LOGGER.info('[%s] STDERR: %s', self.process_name, line)

    def __stdout_log_file_callback(self, process: ProcessUtility, line: str):  # pylint: disable=unused-argument
        """Callback method for stdout logging to file.

        Args:
            process (ProcessUtility): ProcessUtility object.
            line (str): Line to log.
        """
        self.__stdout_file_buffer += line + '\n'

    def __stderr_log_file_callback(self, process: ProcessUtility, line: str):  # pylint: disable=unused-argument
        """Callback method for stderr logging to file.

        Args:
            process (ProcessUtility): ProcessUtility object.
            line (str): Line to log.
        """
        self.__stderr_file_buffer += line + '\n'

    def __handle_stdout_callbacks(self):
        """Handle stdout callbacks."""
        while self.__stdout_list:
            stdout_line: str = self.__stdout_list.pop(0)
            if self.__stdout_callbacks:
                for callback in self.__stdout_callbacks:
                    callback(self, stdout_line)
            if self.__check_process_status_callback:
                result_callback: Optional[ProcessState] = self.__check_process_status_callback(self, stdout_line)
                if result_callback is not None:
                    self.__set_process_state(result_callback)

    def __handle_stderr_callbacks(self):
        """Handle stderr callbacks."""
        while self.__stderr_list:
            stderr_line: str = self.__stderr_list.pop(0)
            if self.__stderr_callbacks:
                for callback in self.__stderr_callbacks:
                    callback(self, stderr_line)
            if self.__check_process_status_callback:
                result_callback: Optional[ProcessState] = self.__check_process_status_callback(self, stderr_line)
                if result_callback is not None:
                    self.__set_process_state(result_callback)

    def __read_std_channel(self, recv_ready_fn: Callable, recv_fn: Callable) -> List[str]:
        """Read output stream channel and split it into lines.

        Args:
            recv_ready_fn (Callable): channel.recv_ready() function.
            recv_fn (Callable): channel.recv() function.

        Returns:
            List[str]: List of lines read from the channel.
        """
        result: List[str] = []
        read_str: str = ''
        # Read all data from the channel and split it into lines.
        while recv_ready_fn():
            read_str += recv_fn(1024).decode('utf-8')
            if '\n' in read_str:
                lines: List[str] = read_str.split('\n')
                # Add all but the last line to the result list. The last line might not contain a newline char
                # and might be incomplete due to all chars already read by recv. It will be processed in the next
                # iteration.
                result.extend([line.strip() for line in lines[:-1]])
                read_str = lines[-1]

        # Check if there is still something left over.
        if len(read_str) > 0:
            result.append(read_str.strip())
        return result

    def __thread_state_monitor(self, command: str):
        """State thread monitoring the log streams and the processes exit status.

        Args:
            command (str): Command to execute on target.
        """
        LOGGER.info('[%s] Running command on target: %s', self.process_name, command)
        retries: int = 3
        while retries > 0:
            try:
                _, self.__stdout, self.__stderr = self.__ssh_client.exec_command_non_blocking(command=command)
                break
            except Exception as ex:  # pylint: disable=broad-except
                LOGGER.exception('[%s] Exception while connecting to target: %s, retrying.', self.process_name, ex)
                time.sleep(1.0)
                retries -= 1
        else:
            LOGGER.error('[%s] Not able to spawn process on remote target.', self.process_name)
            self.__set_process_state(ProcessState.FAILED)
            return

        LOGGER.debug('[%s] Entering control thread loop.', self.process_name)

        # Test if either process has exited (exit_status_ready) or if the process is terminated (termination requested
        # by the stop() method).
        while not self.__stdout.channel.exit_status_ready() and not self.__request_termination:
            # Read stdout/stderr and append them to the lists for later processing.
            if self.__stdout is not None:
                self.__stdout_list.extend(
                    self.__read_std_channel(
                        self.__stdout.channel.recv_ready,
                        self.__stdout.channel.recv
                    )
                )

            if self.__stderr is not None:
                self.__stderr_list.extend(
                    self.__read_std_channel(
                        self.__stderr.channel.recv_stderr_ready,
                        self.__stderr.channel.recv_stderr
                    )
                )

            # Wait 0.1msec to not block other threads.
            # Do not remove else the CPU load will be 100% and events will be lost.
            time.sleep(0.0001)

        if self.__request_termination:
            # If the termination is requested, skip getting exit code as process is killed.
            LOGGER.info('[%s] Skipping exit code check as termination is requested.', self.process_name)
        else:
            self.__exit_code = self.__stdout.channel.recv_exit_status()
            if self.__exit_code == self.__process_configuration.expected_exit_code:
                LOGGER.info('[%s] ProcessUtility terminated successfully.', self.process_name, )
                self.__set_process_state(ProcessState.TERMINATED)
            else:
                LOGGER.error(
                    '[%s] ProcessUtility terminated with exit code: %s (expected: %s)',
                    self.process_name,
                    self.__exit_code,
                    self.__process_configuration.expected_exit_code
                )
                self.__set_process_state(ProcessState.FAILED)

        LOGGER.debug('[%s] Leaving control thread.', self.process_name)

    def __set_process_state(self, new_state: ProcessState):
        """Set the process state.

        Args:
            new_state (ProcessState): New process state.
        """
        LOGGER.debug('[%s] Setting process state to %s', self.process_name, new_state)
        self.__state = new_state
        for count, callback in enumerate(self.__state_callbacks):
            LOGGER.debug(
                '[%s] Calling state callbacks #%s/%s',
                self.process_name,
                count + 1,
                len(self.__state_callbacks)
            )
            if callback is not None:
                callback(self, self.state)

    def __thread_event_handler(self):
        """Event thread main."""
        LOGGER.debug('[%s] Entering event thread loop.', self.process_name)

        while (
            (not self.is_terminated() or
             len(self.__stdout_list) > 0 or
             len(self.__stderr_list) > 0) and
             not self.is_failed()):
            if len(self.__stdout_list) > 0:
                self.__handle_stdout_callbacks()
            if len(self.__stderr_list) > 0:
                self.__handle_stderr_callbacks()

            # Wait 0.1msec to not block other threads.
            # Do not remove else the CPU load will be 100% and events will be lost.
            time.sleep(0.0001)

        LOGGER.debug('[%s] Leaving event thread loop.', self.process_name)

    def __kill_process(self, force: bool = False):
        """Kill a process using SIGTERM or SIGKILL and the appropriate command abstraction.

        Args:
            force: If set, process is forcefully stopped using SIGKILL instead of the default SIGTERM.
        """
        kill_command: str
        if force:
            kill_command = TargetOsCommands.kill_process(self.__process_info.pid, Signals.SIGKILL)
        else:
            kill_command = TargetOsCommands.kill_process(self.__process_info.pid)

        LOGGER.debug('[%s] Calling kill command: %s', self.process_name, kill_command)
        exit_code, stdout, stderr = self.__ssh_client.exec_command_blocking(kill_command)

        failed_to_kill: bool = False
        if self.__is_os_neutrino():
            if exit_code == 0:
                failed_to_kill = True
        elif self.__is_os_linux():
            if exit_code != 0:
                failed_to_kill = True
        else:
            LOGGER.error('[%s] Unsupported platform.', self.process_name)
            raise NotImplementedError('Unsupported platform.')

        if failed_to_kill:
            LOGGER.warning(
                '[%s] Failed to kill process with PID %s: %s',
                self.process_name,
                self.__process_info.pid,
                exit_code
            )
            LOGGER.info('[%s] STDOUT: %s', self.process_name, stdout)
            LOGGER.info('[%s] STDERR: %s', self.process_name, stderr)
            LOGGER.info(
                '[%s] If this is a very short living process killing the process can be slower than the process is '
                'exiting.',
                self.process_name
            )
            LOGGER.info(
                '[%s] It might make sense to disable the startup detection. See documentation for more information.',
                self.process_name
            )

    def start(self):
        """Start the process in remote target."""
        LOGGER.info('[%s] Request to start process.', self.process_name)
        self.__request_termination = False

        # If the process configuration states the process is mandatory (not optional) we do a check if the file
        # is really existing on the target.
        if not self.__process_configuration.optional:
            check_file_cmd = TargetOsCommands.check_file_exists(str(self.__process_configuration.executable_path))
            exit_code, _, _ = self.__ssh_client.exec_command_blocking(check_file_cmd)
            if exit_code != 0:
                LOGGER.error(
                    '[%s] Executable not found in %s or it is not a file.',
                    self.process_name,
                    self.__process_configuration.executable_path
                )
                raise FileNotFoundError('Executable not found or not a file.')

        if self.__thread_control is not None or self.__thread_events is not None:
            LOGGER.error('[%s] ProcessUtility is already running, do not call start twice.', self.process_name)
            raise RuntimeError('ProcessUtility is already running.')

        command: str = self.__build_command()

        self.__thread_control = threading.Thread(target=self.__thread_state_monitor, args=[command], daemon=True)
        self.__thread_events = threading.Thread(target=self.__thread_event_handler, daemon=True)

        LOGGER.debug('[%s] Starting process event thread.', self.process_name)
        self.__thread_events.start()

        self.__set_process_state(ProcessState.STARTING)

        LOGGER.debug('[%s] Starting process control thread.', self.process_name)
        self.__thread_control.start()

        if self.__process_configuration.monitor_process:
            # Try to read the PID of the new process, this is required for the shutdown using stop().
            attempts: int = 0
            while self.__process_info.pid < 1:
                LOGGER.info('[%s] Trying to fetch process info (try %s of 10).', self.process_name, attempts + 1)
                self.__get_process_info()
                attempts += 1
                if attempts == 10:
                    LOGGER.error('[%s] Failed to get process info, process is not running.', self.process_name)
                    self.__set_process_state(ProcessState.FAILED)
                    return
            LOGGER.info('[%s] Got process info, PID is %s', self.process_name, self.__process_info.pid)

            # PID is available, do some startup tests.
            if self.is_starting():
                self.__process_startup_checks()
                time.sleep(0.0001)

    def stop(self, force: bool = False):  # pylint: disable=too-many-branches
        """Stop the remote process.

        Args:
            force (bool, optional): If set, process is forcefully stopped using SIGKILL instead of the default SIGTERM.
                                    Defaults to False.
        """
        LOGGER.info('[%s] Request to stop process.', self.process_name)
        self.__request_termination = True

        if self.__process_info.pid > 0:
            if not self.__check_process_in_process_list():
                LOGGER.info(
                    '[%s] ProcessUtility not in process list anymore, assuming process has terminated already.',
                    self.process_name
                )
            else:
                LOGGER.debug(
                    '[%s] ProcessUtility has PID, %skilling process.',
                    self.process_name, 'forcefully ' if force else ''
                )
                self.__kill_process(force=force)

        else:
            LOGGER.error('[%s] ProcessUtility has no PID, no kill command can be sent.', self.process_name)
            LOGGER.info(
                '[%s] If this is a very short living process the PID cannot be fetched and process startup cannot be '
                'monitored.',
                self.process_name
            )
            LOGGER.info(
                '[%s] See documentation for more information about disabling the startup detection.',
                self.process_name
            )

        if threading.current_thread() in [self.__thread_events, self.__thread_control]:
            # This is a workaround required as we cannot join threads from the same thread.
            # This happens if a user calls stop() in a status callback.
            # It is not a problem as the control thread stops as soon as the remote process terminates and the
            # event thread stops when the status is not in running anymore.
            LOGGER.info(
                '[%s] Skip joining threads as stop was called from one of the threads itself.',
                self.process_name
            )
            self.__thread_control = None
            self.__thread_events = None

        if self.__thread_control and self.__thread_control.is_alive():
            LOGGER.debug('[%s] Joining control thread.', self.process_name)
            self.__thread_control.join(timeout=10.0)
            self.__thread_control = None
            LOGGER.debug('[%s] Control thread joined.', self.process_name)
        else:
            LOGGER.debug('[%s] Control thread is not alive.', self.process_name)
            self.__thread_control = None

        if self.__thread_events and self.__thread_events.is_alive():
            LOGGER.debug('[%s] Joining event handler thread.', self.process_name)
            self.__thread_events.join(timeout=10.0)
            self.__thread_events = None
            LOGGER.debug('[%s] Event handler thread joined.', self.process_name)
        else:
            LOGGER.debug('[%s] Event handler thread is not alive.', self.process_name)
            self.__thread_events = None

        self.__set_process_state(ProcessState.TERMINATED)
        self.__request_termination = False

    def restart(self):
        """Restart the process in remote target. """

        LOGGER.info('[%s] Restarting process', self.process_name)
        self.stop()
        self.start()
