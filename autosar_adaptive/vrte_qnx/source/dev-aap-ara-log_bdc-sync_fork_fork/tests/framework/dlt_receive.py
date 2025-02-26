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
from pytatoo import SshClient, Process, ProcessConfiguration
from pathlib import Path
import pytatoo
import threading
from testkit import copy_to_host, env_command, exec_cmd_on_target
from globals import test_dir
from typing import List

class DltReceive:
    """
    DltReceive class
    To start, kill dlt-receive and receive the corresponding logs
    """
    name: str
    directory: str
    dlt_file: str
    log_file: str
    arguments: List[str]
    dlt_receive: Process
    logger: logging.Logger

    def __init__(
        self,
        connection_details: pytatoo.ConnectionDetails,
    ):
        """
        set default values for dlt-receive
        """
        self.name = "dlt-receive"
        self.directory = "/opt/vrte/dev-aap-dlt/utils"
        self.dlt_file = "dlt-receive-out.dlt"
        self.log_file = "dlt-receive-out.log"
        # Output the dlt file with "-o" option
        self.arguments = ["-a", "-o", f"/tmp/{self.dlt_file}", "localhost"]
        self.connection_details = connection_details

        ssh_client = SshClient(self.connection_details)
        ssh_client.connect()

        # Define the process configuration
        self.process_config = ProcessConfiguration(
            name=self.name,
            executable_path=Path(f"{self.directory}/{self.name}"),
            arguments=self.arguments,
            # This option enables the feature to output stdout and stderr by pytatoo
            # But sometimes file are not reflected immediately. So we recommed to you refer to dlt-receive-out.log.
            log_to_file=True
        )

        self.process_config.set_environment_variable(name="LD_LIBRARY_PATH", value="/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/test/lib")
        self.dlt_receive = Process(ssh_client, process_configuration=self.process_config)

        self.logger = logging.getLogger()

    def start(self):
        """start dlt-receive"""

        start_thread = threading.Thread(target=self.dlt_receive.start)

        # Start the thread
        start_thread.start()
        self.dlt_receive.wait_for_running()
        logging.info("dlt_receive is started successfully")

    def kill(self, timeout: int = 1):
        """kill dlt_receive"""

        # Create log file by dlt-convert before stop.
        # dlt-convert is packed with dlt-receive
        env_cmd = env_command({"LD_LIBRARY_PATH" : "/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/test/lib"})
        command = f"{env_cmd} {self.directory}/dlt-convert -a /tmp/{self.dlt_file} > /tmp/{self.log_file}"
        exec_cmd_on_target(self.connection_details, command)
        
        self.dlt_receive.stop()
        logging.info("dlt_receive is killed successfully")

    def get_logs(self, proc_logs_dir: str = None, test_name: str = None):
        """get dlt_receive logs to host"""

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

