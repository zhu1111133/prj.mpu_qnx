"""
Tester Daemon Exm Plugin
"""
from collections import namedtuple
import socket
import time
import logging

# Process State Ids
PROC_IDLE = 0
PROC_STARTING = 1
PROC_INITIALIZING = 2
PROC_RUNNING = 3
PROC_TERMINATING = 4
PROC_TERMINATED = 5

# Expected logs for process state changes
LOG_PROC_IDLE = "PS " + str(PROC_IDLE)
LOG_PROC_STARTING = "PS " + str(PROC_STARTING)
LOG_PROC_INITIALIZING = "PS " + str(PROC_INITIALIZING)
LOG_PROC_RUNNING = "PS " + str(PROC_RUNNING)
LOG_PROC_TERMINATING = "PS " + str(PROC_TERMINATING)
LOG_PROC_TERMINATED = "PS " + str(PROC_TERMINATED)

# Configured Process Names
PHMTEST_0_PROCESS = "/librb_phmtest/librb_phmtest_process_0"
PHMTEST_1_PROCESS = "/librb_phmtest/librb_phmtest_process_1"
STM_FAKE_PROCESS = "/stm_fake/stm_fake_process"
EXM_FAKE_PROCESS = "/exm_fake/exm_fake_process"

# Configured FG States
FG0_INIT_FGSTATE = "/ModeDeclarationGroups/ModeDeclarationGroup_MachineFG0/MachineFG0_init"
FG0_MODEA_FGSTATE = "/ModeDeclarationGroups/ModeDeclarationGroup_MachineFG0/MachineFG0_modeA"
FG0_MODEB_FGSTATE = "/ModeDeclarationGroups/ModeDeclarationGroup_MachineFG0/MachineFG0_modeB"
FG0_SHUTDOWN_FGSTATE = "/ModeDeclarationGroups/ModeDeclarationGroup_MachineFG0/MachineFG0_shutdown"

FG0_DEGRADED_FGSTATE= "/ModeDeclarationGroups/ModeDeclarationGroup_MachineFG0/MachineFG0_degradedsupervision"
FG0_NOSUPERVISION_FGSTATE= "/ModeDeclarationGroups/ModeDeclarationGroup_MachineFG0/MachineFG0_nosupervision"

UNUSED_FG_STATE = "/Imaginary/FGState"

PosixProcess = namedtuple('PosixProcess', 'AsrPath ProcessStateId FGStatePath')

class TedExmPlugin:
    """
    Python interface that implements the socket commands of the saf-tester-daemon exm plugin.
    The following commands can be sent to saf-tester-daemon via the provided socket connection:

        * Add a PosixProcess (name, state, fgstate)
        * Set PosixProcessQueue Overflow

    :param socket: The opened socket connection to saf-tester-daemon
    :param plugin_id: The id with which this plugin will be registered with saf-tester-daemon
    :param default_delay: Default delay to wait after sending commands over socket
    """
    def __init__(self, socket: socket, plugin_id, default_delay: float = 0.005):
        self.__logger = logging.getLogger(__name__)
        self.__socket = socket
        self.__default_delay = default_delay
        self.__base_command = plugin_id + "."

    # TODO: Avoid copy of those methods here, already existing twice in ted_com.py and ted_com_phm_plugin.py
    def __send_command(self, command):
        self.__logger.debug("sending command: %s", command)
        try:
            self.__socket.send(command.encode('ascii'))
            time.sleep(self.__default_delay)
        except:
            pass
        return

    def __receive_result(self):
        try:
            result = self.__socket.recv(100).decode()
            return result
        except self.__socket.timeout as error:
            self.__logger.error("%s", error)
            return -1
        except self.__socket.error as error:
            # Something else happened, handle error, exit, etc.
            self.__logger.error("%s", error)
            return -1

    def add_posix_process(self, pp : PosixProcess):
        """
        Add a process change to the central TED queue

        :param pp: The process change that is deliverd to PHM
        """
        if len(pp.AsrPath) > 255 or len(pp.FGStatePath) > 255:
            raise Exception("ASR paths may not exceed 255 characters. You may increase the length in the exm plugin.")

        plugin_command = self.__base_command + "pp " + str(pp.AsrPath) + " " + str(pp.ProcessStateId) + " " + str(pp.FGStatePath)
        self.__send_command(plugin_command)
        self.__logger.debug("%s", self.__receive_result())

    def setQueueOverflowStatus(self):
        """
        Add Delay to partial flow

        :param delay: Delay [ms] which shall be added to the partial flow
        """
        plugin_command = self.__base_command + "pqo"
        self.__send_command(plugin_command)
        self.__logger.debug("%s", self.__receive_result())
