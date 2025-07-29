#!/usr/bin/env python3
# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# (c) [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ============================================================================================

from pathlib import Path
import re
from dlt_daemon import DltDaemon
from pytatoo import ConnectionDetails
import heap_tracer
import testkit
DEBUG=False

class CreateLoggerTest:
    """
    Test class for CreateLogger_BT
    """

    # pylint: disable=too-many-instance-attributes
    name: str
    connection_details: ConnectionDetails
    env: testkit.typing.List
    test_path: Path
    test_report_dir: Path
    args: testkit.typing.List
    exit_status: int
    outlog: str
    errlog: str
    cfg_path: Path
    ipc_path: Path
    data_fifo: Path
    dlt_daemon: DltDaemon
    ht_state: heap_tracer.HeapTracerState

    def __init__(self):
        self.name = "CreateLogger_BT"
        self.ipc_path_base = testkit.IPC_PATH
        self.ipc_path = f"{self.ipc_path_base}"
        self.data_fifo = f"{self.ipc_path}/dlt"
        self.args = None
        self.exit_status = -1
        self.outlog, self.errlog = "", ""
        self.connection_details = testkit.create_connection_details()
        self.env, self.test_path, self.test_report_dir = testkit.initialize_test_environment()
        self.ht_state = heap_tracer.start(self.name, self.connection_details, self.test_path, self.test_report_dir)
        self.env.update(heap_tracer.get_env(self.ht_state)) 

    def _run_dlt_daemon(self):
        # copy dlt config file to target
        dlt_cfg_path = testkit.copy_dltd_cfg_to_target(
            connection_details=self.connection_details, test_name=self.name
        )
        # start dlt daemon process on the target
        self.dlt_daemon = DltDaemon(self.connection_details, cfg_file_path=dlt_cfg_path)
        self.dlt_daemon.start()
        assert self.dlt_daemon.dlt_daemon.is_running() is True

    def _kill_dlt_daemon(self):
        """
        Kill dlt-daemon
        """
        self.dlt_daemon.kill()
        assert self.dlt_daemon.dlt_daemon.is_running() is False

    def exec_command(self, cmd: str, debug: bool = False):
        """
        Execute a command.
        """
        exit_status, stdout, stderr = testkit.exec_command_blocking_fun(
            connection_details=self.connection_details, command=cmd, timeout=1200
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
        self.cfg_path = testkit.copy_app_cfg_to_target(
            connection_details=self.connection_details, test_name=self.name
        )

        # set env variables & pass args to run the test
        self.env["ECUCFG_ENV_VAR_ROOTFOLDER"] = self.cfg_path

        # enable log internal
        self.env[
            "ENABLE_INTERNAL_LOG"
        ] = "ON"  # NOTE: Any value except "ON" will disable internal log

        self.exit_status, self.outlog, self.errlog = testkit.run_tests_app(
            name=self.name,
            path=self.test_path,
            args=self.args,
            env=self.env,
            connection_details=self.connection_details
        )

        if run_dltd:
            self._kill_dlt_daemon()

        self.env.update(heap_tracer.finish(self.ht_state))

def test_create_logger():
    """
    Test verification without any fifo related directory.
    """
    create_logger = CreateLoggerTest()

    create_logger.run(run_dltd=True)

    assert create_logger.exit_status == 0

    ## somehow create_logger.errlog doesn't have standerd error and create_logger.outlog has standerd error.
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


def test_create_logger_with_fifo():
    """
    Test verification with fifo for log communication.
    """
    create_logger_with_fifo = CreateLoggerTest()

    # clean up ipc directory
    # There are some system files in /tmp. You just don't remove the /tmp
    # Specially if log related file is removed, dlt-qnx-system test will fails.
    commands = [
        f"rm -rf {create_logger_with_fifo.ipc_path_base}/dlt*",
        f"/opt/vrte/test/utils/mkfifo {create_logger_with_fifo.data_fifo}",
        f"waitfor {create_logger_with_fifo.data_fifo} 2", # waitfor <path:  {create_logger_with_fifo.data_fifo}> <second: 2>
        f"cat {create_logger_with_fifo.data_fifo} &",
    ]

    for cmd in commands:
        create_logger_with_fifo.exec_command(cmd, DEBUG)

    create_logger_with_fifo.run()

    # verifies that the application is not blocking indefinitely with an existing backend FIFO
    assert create_logger_with_fifo.exit_status == 0

def test_create_logger_without_fifo():
    """
    Test verification without fifo for log communication.
    """
    create_logger_without_fifo = CreateLoggerTest()

    # clean up ipc directory
    # There are some system files in /tmp. You just don't remove the /tmp
    # Specially if log related file is removed, dlt-qnx-system test will fails.
    commands = [
        f"rm -rf {create_logger_without_fifo.ipc_path_base}/dlt*",
    ]

    for cmd in commands:
        create_logger_without_fifo.exec_command(cmd, DEBUG)

    create_logger_without_fifo.run()

    # verifies that the application is not blocking indefinitely without an exisisting backend FIFO
    assert create_logger_without_fifo.exit_status == 0
