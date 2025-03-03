"""
Tester Daemon PHM Plugin TCP/IP Communication
"""
import socket
import time
import logging


class TedComPhmPlugin:
    """
    Python adaptor for interfacing with PhmTestPlugin via TCP/IP.
    All commands which can be send via TCP/IP PhmTestPlugin protocol are provided as function.

    .. uml::

        box "Host machine user"
            participant UserScript
            participant TedCom
            participant TedComPhmPlugin
        end box

        box "Target e.q. Qemu" #LightBlue
            participant TesterDaemon
            participant PhmTestPlugin
            participant PhmLib
        end box

        activate TesterDaemon

        UserScript -> TedCom : ted = TedCom(...) #Refer to TedCom description
        activate TedCom
        TedCom <--> TesterDaemon : establish connection

        UserScript -> TedCom : loadPlugin("librb_phmtest.so", "phm")
        activate TedCom
            TedCom --> TesterDaemon : Start Plugin
            activate TesterDaemon
                TesterDaemon --> PhmTestPlugin
                activate PhmTestPlugin
            deactivate TesterDaemon
            TedCom <-- TesterDaemon
        UserScript <-- TedCom
        deactivate TedCom

        UserScript --> TedComPhmPlugin : TedComPhmPlugin(ted.get_socket(), "phm", 0.005)
        activate TedComPhmPlugin

        UserScript --> TedComPhmPlugin : functionXYZ()
        activate TedComPhmPlugin
            TedComPhmPlugin -> PhmTestPlugin : functionXYZ translated into PhmTestPlugin TCP/IP protocol
            activate PhmTestPlugin
            return
        return

    :Example:

        >>> ted = TedCom(...)
        >>> ted.load_plugin("librb_phmtest.so", "phm")
        >>> ted.enter_plugin_mode("phm")
        >>>
        >>> ted_phm_plugin = TedComPhmPlugin(ted.get_socket(), "phm", 0.005)

    :param socket: TCP/IP Socket used by Tester Daemon
    :type socket: socket
    :param plugin_id: Plugin Identifier required for Tester Daemon
    :type plugin_id: str
    :param default_delay: Default delay [s] between sending <-> receiving command
    :type default_delay: float
    """

    def __init__(self, socket: socket, plugin_id, default_delay: float = 0.005):
        self.logger = logging.getLogger(__name__)
        self.socket = socket
        self.plugin_id = plugin_id
        self.default_delay = default_delay
        self.base_command = "{}.".format(plugin_id)

    def __send_command(self, command):
        self.logger.debug("sending command: %s", command)
        try:
            self.socket.send(command.encode('ascii'))
            time.sleep(self.default_delay)
        except:
            pass
        return

    def __receive_result(self):
        try:
            result = self.socket.recv(100).decode()
            return result
        except self.socket.timeout as error:
            self.logger.error("%s", error)
            return -1
        except self.socket.error as error:
            # Something else happened, handle error, exit, etc.
            self.logger.error("%s", error)
            return -1

    def connect(self):
        """
        PhmTestPlugin connect (Deprecated)
        """
        plugin_command = "{}1".format(self.base_command)
        self.__send_command(plugin_command)
        self.logger.debug("%s", self.__receive_result())

    def create_thread(self):
        """
        Create thread

        :return: Thread id (positive number) if successful
        """
        plugin_command = "{}tc".format(self.base_command)
        self.__send_command(plugin_command)
        thread_id = self.__receive_result()[1:] #Remove first char which is 0
        self.logger.debug("%s", thread_id)
        return thread_id

    def add_checkpoint_to_flow(self, part_flow_id, checkpoint_id):
        """
        Add Checkpoint to partial flow

        :param part_flow_id: Partial Flow Identifier to which the checkpoint shall be added
        :param checkpoint_id: Checkpoint Identifier which shall be reported by the partial flow
        """

        plugin_command = "{}fd cp {} {}".format(self.base_command, part_flow_id, checkpoint_id)
        self.__send_command(plugin_command)
        self.logger.debug("%s", self.__receive_result())

    def add_checkpoint_to_cmd_queue(self, checkpoint_id, instance_specifier):
        """
        Add Reporting of Checkpoint as a command to the central TED queue

        :param checkpoint_id: Checkpoint Identifier which shall be reported by the partial flow
        :param instance_specifier: Specifier that is used to create the supervised entity to report the checkpoint
        """

        plugin_command = self.base_command + "fdq cp " +  str(checkpoint_id) + " " + instance_specifier
        self.__send_command(plugin_command)
        self.logger.debug("%s", self.__receive_result())

    def add_delay_to_flow(self, part_flow_id, delay, is_default_delay):
        """
        Add Delay to partial flow

        :param part_flow_id: Partial Flow Identifier to which the delay shall be added
        :param delay: Delay [ms] which shall be added to the partial flow
        :param is_default_delay: Flag which indicates that delay is default delay between two checkpoints
        """
        plugin_command = "{}fd dly {} {} {}".format(self.base_command, part_flow_id, delay, is_default_delay)
        self.__send_command(plugin_command)
        self.logger.debug("%s", self.__receive_result())

    def add_delay_to_cmd_queue(self, delay):
        """
        Add Delay to partial flow

        :param delay: Delay [ms] which shall be added to the command queue
        """
        plugin_command = self.base_command + "fdq dly " + str(delay)
        self.__send_command(plugin_command)
        self.logger.debug("%s", self.__receive_result())

    def add_busy_wait_to_cmd_queue(self, delayInMs : int):
        """
        Add busy wait to command queue

        :param delay: Busy Wait time [ms] which shall be added to the command queue
        """
        plugin_command = self.base_command + "fdq busywait " + str(delayInMs)
        self.__send_command(plugin_command)
        self.logger.debug("%s", self.__receive_result())

    def flow_activate(self, flow_id, part_flow_id):
        """
        Activate partial flow for given flow id

        :param flow_id: Checkpoint Flow Identifier
        :param part_flow_id: Partial Flow Identifier which shall be activated
        """
        plugin_command = "{}fd act {} {} 99".format(self.base_command, flow_id, part_flow_id)
        self.__send_command(plugin_command)
        self.logger.debug("%s", self.__receive_result())

    def start_flow(self, thread_id, flow_id, instance_index):
        """
        Start a given Checkpoint Flow within a given Thread

        :param thread_id: Thread Identifier in which the Checkpoint Flow shall be reported
        :param flow_id: Checkpoint Flow Identifier
        :param instance_index: Index of used Supervised Entity
        """
        plugin_command = "{}fs {} {} {}".format(self.base_command, thread_id, flow_id, instance_index)
        self.__send_command(plugin_command)
        self.logger.debug("%s", self.__receive_result())
