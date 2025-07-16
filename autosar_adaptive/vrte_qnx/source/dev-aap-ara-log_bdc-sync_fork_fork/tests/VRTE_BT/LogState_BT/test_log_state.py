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

import pathlib
import re
import typing
import heap_tracer
from dlt_daemon import DltDaemon
from pytatoo import ConnectionDetails, SshClient
import testkit

DEBUG = True


def run_log_state_test(
    connection_details: ConnectionDetails,
    env: typing.Dict,
    test_path: pathlib.Path,
    name: str,
    timeout: float = 100.0,
):
    """run LogState_BT"""

    # copy ecu config files for app to target
    cfg_path = testkit.copy_app_cfg_to_target(connection_details=connection_details, test_name=name)
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    env["ENABLE_INTERNAL_LOG"] = "ON"
    env = testkit.env_command(env)

    ssh_client = SshClient(connection_details)
    ssh_client.connect()

    command = f"{env} echo $$; exec {test_path}{name}"
    exit_status, stdout_str, stderr_str = ssh_client.exec_command_blocking(
        command, timeout = timeout
    )

    print("COMMAND: ", command)
    return exit_status, stdout_str, stderr_str


def test_log_state():
    """LogState_BT test verification"""
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    test = "LogState_BT"

    ht_state = heap_tracer.start(test, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    # cleanup for dlt-daemon pipe
    testkit.exec_cmd_on_target(connection_details=connection_details, cmd=testkit.get_rm_ipc_cmd())

    # copy dlt config file to target
    dlt_cfg_path = testkit.copy_dltd_cfg_to_target(connection_details=connection_details, test_name=test)

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(connection_details, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.dlt_daemon.is_running() is True

    exit_status, stdout_str, stderr_str = run_log_state_test(
        connection_details, env, test_path, test, timeout=250.0
    )
    if exit_status == 0:
        print ("test_log_state: LogState_BT is completed, dlt_deamon can be terminated ... ")
    else:
        print("test_log_state: Timeout Error", exit_status)

    # kill dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.dlt_daemon.is_running() is False

    assert (
        re.search(r"LogState_BT: callback\[1\]: No remote client detected", stdout_str)
        is not None
    ), stdout_str
    assert (
        re.search(r"LogState_BT: callback\[2\]: Remote client is connected", stdout_str)
        is not None
    ), stdout_str

    env.update(heap_tracer.finish(ht_state))

