#!/usr/bin/env python3
# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

import time
import logging
import paramiko
from funtatoo.utils import TargetInfo, get_target_info
from funtatoo.user_process import Process
from funtatoo.exceptions import UnknownOSError


class DltDaemon(Process):
    """
    DltDaemon class
    To start, kill dlt-daemon and receive the corresponding logs
    """

    target_info: TargetInfo
    dlt_daemon: Process
    is_running: bool
    logger: logging.Logger

    def __init__(
        self,
        client: paramiko.SSHClient,
        cfg_file_path: str = "/opt/vrte/dev-aap-dlt/etc/ecu-cfg",
        custom_ipc_path: str = "/tmp",
    ):
        """
        set default values for rb-dltd process
        """

        self.dlt_daemon = Process()
        self.dlt_daemon.identifier = "self.dlt_daemon"
        self.dlt_daemon.bin_folder = "/opt/vrte/dev-aap-dlt/bin/"
        self.dlt_daemon.bin_name = "rb-dltd"
        self.dlt_daemon.start_arguments = f"-t {custom_ipc_path}"
        self.target_info = get_target_info()
        self.client = client
        self.dlt_daemon.env_variables.append(
            ("ECUCFG_ENV_VAR_ROOTFOLDER", cfg_file_path)
        )
        self.is_running = False
        self.logger = logging.getLogger()

    def start(self):
        """start dlt-daemon"""

        if self.dlt_daemon.start_process(self.client, self.target_info):
            self.is_running = True
            logging.info("dlt-daemon is started successfully")

    def kill(self, timeout: int = 1):
        """kill dlt-daemon"""

        if self.is_running:
            if self.target_info.domain == "VRTEonQNX":
                self.client.exec_command(f"slay -f {self.dlt_daemon.bin_name}")
                time.sleep(timeout)
                self.is_running = False
                _, pipe_out, _ = self.client.exec_command(
                    f"pidin | grep {self.dlt_daemon.bin_name}"
                )
                for out in pipe_out:
                    if self.dlt_daemon.bin_name in out[:-1]:
                        self.is_running = True
                        logging.warning("Attempting to kill dlt-daemon is failed")
                        break
            elif self.target_info.domain == "VRTEonLinux":
                _, pipe_out, _ = self.client.exec_command(
                    f"pidof {self.dlt_daemon.bin_name}"
                )
                for out in pipe_out:
                    self.client.exec_command(f"kill {out}")
                    time.sleep(timeout)
                    self.is_running = False
                    break
                _, pipe_out, _ = self.client.exec_command(
                    f"pidof {self.dlt_daemon.bin_name}"
                )
                for out in pipe_out:
                    self.is_running = True
                    logging.warning("Attempting to kill dlt-daemon is failed")
                    break
            else:
                logging.error(
                    "target domain name doesn't match with VRTEonQNX or VRTEonLinux"
                )
                raise UnknownOSError("Unknown operating system")

            if not self.is_running:
                logging.info("dlt-daemon is killed successfully")

        assert self.is_running is False

    def get_logs(self, proc_logs_dir: str = None, test_name: str = None):
        """get dlt-daemon logs to host"""

        self.dlt_daemon.get_logs(self.client, proc_logs_dir, test_name)

    def print_logs(self, proc_logs_dir: str = None, test_name: str = None):
        """receive logs from target and print to console"""

        self.dlt_daemon.print_logs(self.client, proc_logs_dir, test_name)
