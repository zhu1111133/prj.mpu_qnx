#!/usr/bin/env python3
# =============================================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------------------------
# (c) [2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =============================================================================================

import logging
from pytatoo import SshClient, Process, ProcessConfiguration
from pathlib import Path
import pytatoo
import threading
import testkit

class AraTsyncDaemon:
    """
    AraTsyncDaemon class
    To start, kill ara_tsync_daemon and receive the corresponding logs
    """
    name: str
    directory: str
    target_info: dict
    ara_tsync_daemon: Process
    logger: logging.Logger

    def __init__(
        self,
        connection_details: pytatoo.ConnectionDetails,
        cfg_file_path: str = "/opt/vrte/etc",
    ):
        """
        set default values for rb-tsyncd process
        """
        self.name = "rb-tsyncd"
        self.directory = "/opt/vrte/test/bin/bin"
        self.target_info = testkit.get_variant_data()

        arguments = ["-d"]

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
        self.ara_tsync_daemon = Process(ssh_client, process_configuration=self.process_config)

        self.logger = logging.getLogger()

    def start(self):
        """start ara_tsync_daemon"""
        start_thread = threading.Thread(target=self.ara_tsync_daemon.start)

        # Start the thread
        start_thread.start()
        self.ara_tsync_daemon.wait_for_running()
        logging.info("ara_tsync_daemon is started successfully")

    def kill(self, timeout: int = 1):
        """kill ara_tsync_daemon"""
        self.ara_tsync_daemon.stop()
        logging.info("ara_tsync_daemon is killed successfully")
