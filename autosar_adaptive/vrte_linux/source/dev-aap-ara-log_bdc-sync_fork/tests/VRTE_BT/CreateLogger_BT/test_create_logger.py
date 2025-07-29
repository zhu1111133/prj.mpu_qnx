#!/usr/bin/env python3
# ============================================================================
# C O P Y R I G H T
# ----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ============================================================================

import pathlib
import re

from funtatoo import utils
from funtatoo.dlt_daemon import DltDaemon


class CreateLoggerTest:
    """
    Test class for CreateLogger_BT
    """

    # pylint: disable=too-many-instance-attributes
    name: str
    client: utils.paramiko.SSHClient
    env: utils.typing.List
    test_path: pathlib.Path
    test_report_dir: pathlib.Path
    args: utils.typing.List
    exit_status: int
    outlog: str
    errlog: str
    cfg_path: pathlib.Path
    ipc_path: pathlib.Path
    data_fifo: pathlib.Path
    dlt_daemon: DltDaemon

    def __init__(self, connect_to_target):
        self.name = "CreateLogger_BT"
        self.ipc_path_base = "/tmp/dev-aap-dlt"
        self.ipc_path = f"{self.ipc_path_base}/data/dlt-sockets"
        self.data_fifo = f"{self.ipc_path}/dlt"
        self.args, self.env = None, None
        self.exit_status = -1
        self.outlog, self.errlog = "", ""
        self.client, self.env, self.test_path, self.test_report_dir = connect_to_target

    def _run_dlt_daemon(self):
        # copy dlt config file to target
        dlt_cfg_path = utils.copy_dltd_cfg_to_target(
            client=self.client, test_name=self.name
        )

        # start dlt daemon process on the target
        self.dlt_daemon = DltDaemon(client=self.client, cfg_file_path=dlt_cfg_path)
        self.dlt_daemon.start()
        assert self.dlt_daemon.is_running is True

    def _kill_dlt_daemon(self):
        """
        Kill dlt-daemon
        """
        self.dlt_daemon.kill()
        assert self.dlt_daemon.is_running is False

    def exec_command(self, cmd: str, debug: bool = False):
        """
        Execute a command.
        """
        exit_status, stdout, stderr = utils.exec_cmd_on_target(
            client=self.client, cmd=cmd
        )
        if debug:
            print("\nCMD: ", cmd)
            print("EXIT_STATUS: ", exit_status)
            print("STDOUT: ", stdout)
            print("STDERR: ", stderr)

    def run(self, run_dltd: bool = False):
        """
        Run a test program with dlt-daemon.
        """
        if run_dltd:
            self._run_dlt_daemon()

        # copy ecu config files for app to target
        self.cfg_path = utils.copy_app_cfg_to_target(
            client=self.client, test_name=self.name
        )

        # set env variables & pass args to run the test
        self.env["ECUCFG_ENV_VAR_ROOTFOLDER"] = self.cfg_path

        # enable log internal
        self.env[
            "ENABLE_INTERNAL_LOG"
        ] = "ON"  # NOTE: Any value except "ON" will disable internal log

        self.exit_status, self.outlog, self.errlog = utils.run_test(
            client=self.client,
            env=self.env,
            path=self.test_path,
            name=self.name,
            args=self.args,
        )

        if run_dltd:
            self._kill_dlt_daemon()


def test_create_logger(connect_to_target):
    """
    Test verification without any fifo related directory.
    """
    create_logger = CreateLoggerTest(connect_to_target)

    # clean up ipc directory
    commands = [
        f"rm -rf {create_logger.ipc_path_base}",
    ]

    for cmd in commands:
        create_logger.exec_command(cmd)

    create_logger.run(run_dltd=True)

    assert create_logger.exit_status == 0

    assert re.search(
        r"CreateLogContext: ara::log::CreateLogger\(CN_0\) used before ara::core::Initialize\(\),"\
        " logging configuration could be wrong.",
        create_logger.errlog,
    )
    assert re.search(
        r"CreateLogContext: ara::log::CreateLogger\(CN_1\) used before ara::core::Initialize\(\),"\
        " logging configuration could be wrong.",
        create_logger.errlog,
    )


def test_create_logger_with_fifo(connect_to_target):
    """
    Test verification with fifo for log communication.
    """
    create_logger_with_fifo = CreateLoggerTest(connect_to_target)

    # clean up ipc directory and create fifo
    commands = [
        f"rm -rf {create_logger_with_fifo.ipc_path_base}",
        f"mkdir -p {create_logger_with_fifo.ipc_path}",
        f"/opt/vrte/test/utils/mkfifo {create_logger_with_fifo.data_fifo}",
        f"waitfor {create_logger_with_fifo.data_fifo} 2 10",
        f"cat {create_logger_with_fifo.data_fifo} &",
    ]

    for cmd in commands:
        create_logger_with_fifo.exec_command(cmd)

    create_logger_with_fifo.run()

    # verifies that the application is not blocking indefinitely with an existing backend FIFO
    assert create_logger_with_fifo.exit_status == 0


def test_create_logger_without_fifo(connect_to_target):
    """
    Test verification without fifo for log communication.
    """
    create_logger_without_fifo = CreateLoggerTest(connect_to_target)

    # clean up ipc directory and create a fifo directory for communication
    commands = [
        f"rm -rf {create_logger_without_fifo.ipc_path_base}",
        f"mkdir -p {create_logger_without_fifo.ipc_path}",
    ]

    for cmd in commands:
        create_logger_without_fifo.exec_command(cmd)

    create_logger_without_fifo.run()

    # verifies that the application is not blocking indefinitely without an exisisting backend FIFO
    assert create_logger_without_fifo.exit_status == 0
