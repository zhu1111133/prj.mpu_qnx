#!/usr/bin/env python3
# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ============================================================================================

import logging
import os
import testkit
from pytatoo import SshClient, Process, ProcessConfiguration
from pathlib import Path
import pytatoo
import threading
from testkit import copy_to_host
from globals import test_dir

import logging
LOGGER: logging.Logger = logging.getLogger(__name__)

# Create the Process instance
def stdout_callback(process: Process, line: str) -> None:
    '''Stdout callback.'''
    LOGGER.info("Stdout from [%s]: %s", process.name, str)

def stderr_callback(process: Process, line: str) -> None:
    '''Stderr callback.'''
    LOGGER.info("Stderr from [%s]: %s", process.name, str)

class DltDaemon:
    """
    DltDaemon class
    To start, kill dlt-daemon and receive the corresponding logs
    """
    name: str
    directory: str
    target_info: dict
    dlt_daemon: Process
    logger: logging.Logger

    def __init__(
        self,
        connection_details: pytatoo.ConnectionDetails,
        cfg_file_path: str = "/opt/vrte/dev-aap-dlt/etc/ecu-cfg",
        custom_ipc_path: str = ""
    ):
        """
        set default values for rb-dltd process
        """
        self.name = "rb-dltd"
        self.directory = "/opt/vrte/dev-aap-dlt/bin/"
        self.target_info = testkit.get_variant_data()

        # If custom_ipc_path is not set, IPC path which is configured at cmake is used.
        arguments = []
        if custom_ipc_path != "":
            arguments.append(f"-t {custom_ipc_path}")

        self.connection_details = connection_details

        ssh_client = SshClient(self.connection_details)
        ssh_client.connect()
        # Define the process configuration
        self.process_config = ProcessConfiguration(
            name=self.name,
            executable_path=Path(f"{self.directory}/{self.name}"),
            arguments=arguments,
            log_to_file=True
        )
        self.process_config.set_environment_variable(name="LD_LIBRARY_PATH", value="/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/test/lib")
        self.process_config.set_environment_variable(name="ECUCFG_ENV_VAR_ROOTFOLDER", value=cfg_file_path)
        # Create the Process instance
        self.dlt_daemon = Process(ssh_client, process_configuration=self.process_config)
        self.dlt_daemon.append_stdout_callback(stdout_callback)
        self.dlt_daemon.append_stderr_callback(stderr_callback)

        self.logger = logging.getLogger()

    def start(self):
        """start dlt-daemon"""

        start_thread = threading.Thread(target=self.dlt_daemon.start)

        # Start the thread
        start_thread.start()
        self.dlt_daemon.wait_for_running()
        logging.info("dlt-daemon is started successfully")

    def kill(self, timeout: int = 1):
        """kill dlt-daemon"""

        self.dlt_daemon.stop()
        logging.info("dlt-daemon is killed successfully")

    def get_logs(self, proc_logs_dir: str = None, test_name: str = None):
        """get dlt-daemon logs to host"""

        if proc_logs_dir is None:
            proc_logs_dir = str(test_dir)

        if test_name is not None:
            proc_logs_dir = f"{proc_logs_dir}/{test_name}"

        if not os.path.exists(proc_logs_dir):
            os.mkdir(proc_logs_dir)

        copy_to_host(self.connection_details, f"/tmp/{self.name}.log", proc_logs_dir)
        copy_to_host(self.connection_details, f"/tmp/{self.name}-err.log", proc_logs_dir)

    def print_logs(
        self, proc_logs_dir: str = None, test_name: str = None
    ):
        """receive logs from target and print to console"""

        logger = logging.getLogger()

        try:
            self.get_logs(proc_logs_dir, test_name)

            print(f"{self.name}.log:")
            with open(
                f"{proc_logs_dir}/{self.name}.log", "r", encoding="utf-8"
            ) as file:
                for line in file:
                    print(line)

            print(f"{self.name}-err.log:")
            with open(
                f"{proc_logs_dir}/{self.name}-err.log", "r", encoding="utf-8"
            ) as file:
                for line in file:
                    print(line)
        except Exception as ex:
            logger.error(
                "Exception ocurred while printing process logs to console: %s", ex
            )
