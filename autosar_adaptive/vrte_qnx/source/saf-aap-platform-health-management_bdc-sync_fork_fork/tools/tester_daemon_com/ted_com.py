"""
Tester Daemon TCP/IP Communication
"""
import socket
import time
import logging

# Project Configurations
BUFFER_SIZE = 10000

# 0 Terminates the daemon if a plugin mode is not entered. Otherwise the plugin mode is left.
# 1 [<plugin library name> <ID>] Loads the plugin library with the file name <plugin library name> and assign the plugin ID <ID> to it when loaded successfully. This ID acts as an alias and must be used afterwards to interact with this plugin. A library can only be loaded once. A plugin ID can only be used by one loaded library. The library is search in the folders given by the environment variable LD_LIBRARY_PATH. If the library name and the ID is not given the CLI asks the user to enter this information. <ID> shall have the syntax [a-zA-Z][a-zA-Z0-9]*.
# 2 [<ID>] Unloads the loaded plugin library with the plugin ID <ID>. If the ID is not given the CLI asks the user to enter this information.
# 3 [<ID>] Shows the version information of the loaded plugin library with the plugin ID <ID>. If the ID is not given the CLI asks the user to enter this information.
# 10 Does nothing. For test and debugging purposes.
# 11 <config name> <config value> Changes the configuration given by <config name> to the value given by <config value>. The configuration and configuration values supported are as follows:
#     verbose <level> Set the verbosity level of the daemon to <level>. <level> can be in the range from 0 to 255. This overwrites the previously set level e.g. done by using the program parameter --verbose.
# . Re-execute the last given command. Any information which is asked by the CLI due to an incompletely given command is not repeated.
# <plugin ID> Enters the plugin mode of the plugin library with ID <plugin ID>. This command is only available if the appropriate plugin library is loaded.
# <plugin ID>.<plugin command> Executes the command <plugin command> from the plugin library with ID <plugin ID>. For more details about this command refer to the appropriate plugin library documentation. This command is only available when the plugin mode is entered.

class TedCom():
    """
    Python adaptor for interfacing with TesterDaemon via TCP/IP.
    All commands which can be send via TCP/IP TesterDaemon protocol are provided as function.

    .. uml::

        box "Host machine user"
            participant UserScript
            participant TedCom
        end box

        box "Target e.q. Qemu" #LightBlue
            participant TesterDaemon
        end box

        activate TesterDaemon

        UserScript -> TedCom : ted = TedCom("127.0.0.1", 7000, 0.005)
        activate TedCom
        TedCom <--> TesterDaemon : establish connection

        UserScript --> TedCom : functionXYZ()
        activate TedCom
            TedCom -> TesterDaemon : functionXYZ translated into TesterDaemon TCP/IP protocol
            activate TesterDaemon
            return
        return

        UserScript -> TedCom : terminate()
        activate TedCom
            TedCom -> TesterDaemon : terminate active Plugin or TesterDaemon (if no Plugin is active)
            deactivate TesterDaemon
        return

    :Example:

        >>> ted = TedCom("127.0.0.1", 7000, 0.005)
        >>> ted.load_plugin("<libraryName>.so", "<plugin alias>")
        >>> ted.enter_plugin_mode("<plugin alias>")
        >>> ted.terminate()

    :param ip: Target IP address as string
    :type ip: str
    :param port: Target Port for TesterDaemon
    :type port: int
    :param default_delay: Default delay [s] between sending <-> receiving command
    :type default_delay: float
    """

    def __init__(self, ip: str, port: int, default_delay: float = 0.005):
        self.logger = logging.getLogger(__name__)
        self.default_delay = default_delay
        self.port = port

        max_retries = 10
        try_nr = 0
        while try_nr < max_retries:
            try:
                self.socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
                self.socket.connect((ip, port))
                self.logger.info("Connection successful")
                try_nr = max_retries
            except Exception as error:
                self.logger.info(error)
                self.socket.close()
                try_nr = try_nr + 1
                if try_nr < max_retries:
                    self.logger.info("Retrying connect ...")
                else:
                    self.logger.error("Connection failed")
                time.sleep(2)

    def __del__(self):
        self.terminate()
        time.sleep(0.2)
        self.socket.close()

    def __send_command(self, command):
        self.logger.debug("Sending command: %s", command)
        try:
            self.socket.send(command.encode('ascii'))
            time.sleep(self.default_delay)
        except:
            pass
        return

    def __receive_result(self):
        try:
            result = self.socket.recv(100)
            return result
        except socket.timeout as error:
            self.logger.error("%s", error)
            return -1
        except socket.error as error:
            self.logger.error("%s", error)
            return -1

    def get_socket(self):
        """
        Get socked used by TedCom.

        :return: TCP/IP Socket for TesterDaemon communication
        """
        return self.socket

    def terminate(self):
        """
        Terminate TesterDaemon.
        """
        command = "0"
        self.__send_command(command)

    def load_plugin(self, plugin: str, alias: str):
        """
        Load TesterDaemon Plugin

        :param plugin: Name of Plugin shared library object
        :param alias: Plugin alias required for enterPluginMode()
        """
        command = "1 " + plugin + " " + alias
        self.__send_command(command)
        self.logger.debug("%s", self.__receive_result())

    def unload_plugin(self, alias :str):
        """
        Unload TesterDaemon Plugin
        :param alias: Plugin alias required for enterPluginMode()
        """
        command = "2 " + alias
        self.__send_command(command)
        self.logger.debug("%s", self.__receive_result())

    def enter_plugin_mode(self, plugin_alias):
        """
        Enter TesterDaemon Plugin Mode
        Activates communication to Plugin.

        :param alias: Plugin alias
        """
        command = plugin_alias
        self.__send_command(command)
        self.logger.debug("%s", self.__receive_result())

    def exit_plugin_mode(self, plugin_alias):
        """
        Exit TesterDaemon Plugin Mode
        Deactivates communication to Plugin.

        :param alias: Plugin alias
        """
        command = "0"
        self.__send_command(command)
        self.logger.debug("%s", self.__receive_result())

    def start_cmd_queue_execution(self, queueId : int):
        """
        Execute all commands that have previously been pushed to the central command queue
        """
        command = "13"
        self.__send_command(command)
        self.logger.debug("%s", self.__receive_result())