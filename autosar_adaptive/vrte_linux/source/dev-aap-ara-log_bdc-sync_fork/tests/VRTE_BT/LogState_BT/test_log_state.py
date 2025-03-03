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

import os
import pathlib
import re
import time
import typing

import paramiko
from funtatoo import dlt_user
from funtatoo import globals as cfg
from funtatoo import utils
from funtatoo.dlt_daemon import DltDaemon

DEBUG = True


def run_log_state_test(
    client: paramiko.SSHClient,
    env: typing.Dict,
    test_path: pathlib.Path,
    name: str,
    timeout: float = 100.0,
):
    """run LogState_BT"""

    # copy ecu config files for app to target
    cfg_path = utils.copy_app_cfg_to_target(client=client, test_name=name)
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    env["ENABLE_INTERNAL_LOG"] = "ON"
    env = utils.env_command(env)

    command = f"{env} echo $$; exec {test_path}{name}"
    channel_stdin_file, channel_stdout_file, channel_stderr_file = client.exec_command(
        command, timeout=timeout
    )

    print("COMMAND: ", command)
    return channel_stdin_file, channel_stdout_file, channel_stderr_file


def change_log_state(
    client: paramiko.SSHClient, control_fifo: pathlib.Path, pid: str, client_state: int
):
    """change logstate and write data to control_fifo"""

    control_fifo_on_host = cfg.root_dir.joinpath("_bin", f"dlt{pid}")

    with control_fifo_on_host.open("wb") as fifo:
        if DEBUG:
            print("Setting client state: ", client_state)
        fifo.write(dlt_user.DltUserControlSetLogState(client_state).pack())
        if os.stat(f"{control_fifo_on_host}").st_size:
            raise AssertionError("control fifo on host is empty")

    if os.path.isfile(control_fifo_on_host):
        utils.transfer_to_target(client, str(control_fifo_on_host), str(control_fifo))
        os.remove(control_fifo_on_host)
    else:
        raise AssertionError(
            "Unable to write control data to Application Control FIFO\n"
        )


def get_test_data(channel_stdout_file, channel_stderr_file, debug: bool = False):
    """get stdout, stderr"""

    stdout = channel_stdout_file.readlines()
    stderr = channel_stderr_file.readlines()
    exit_status = channel_stdout_file.channel.recv_exit_status()
    print("LogState_BT EXITED WITH STATUS: ", exit_status)

    stdout_str = "".join(stdout)
    stderr_str = "".join(stderr)

    if exit_status != 0 or debug:
        print("STDERR:\n", stderr_str)
        print("STDOUT:\n", stdout_str)

    assert exit_status == 0
    assert len(stdout_str) != 0

    return stdout_str, stderr_str


def test_log_state(connect_to_target):
    """LogState_BT test verification"""

    DELTA = 2
    DLT_USER_IPC_PATH = pathlib.Path("/tmp")
    USER_CONTROL_FIFO_DIR = ""
    NAME = "LogState_BT"

    client, env, test_path, _ = connect_to_target

    # cleanup for dlt-daemon pipe
    utils.exec_cmd_on_target(client=client, cmd="rm -rf /tmp/dev-aap-dlt")

    # copy dlt config file to target
    dlt_cfg_path = utils.copy_dltd_cfg_to_target(client=client, test_name=NAME)

    utils.exec_cmd_on_target(
        client, f"rm {DLT_USER_IPC_PATH}/dlt*"
    )

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(client=client, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.is_running is True

    _, channel_stdout_file, channel_stderr_file = run_log_state_test(
        client, env, test_path, NAME, timeout=250.0
    )
    pid = int(channel_stdout_file.readline())
    control_fifo = DLT_USER_IPC_PATH / f"dlt{pid}"

    # inject log state to invoke first_callback
    client_state = 0  # 'kNotConnected' Client is not connected to DLT Daemon
    change_log_state(client, control_fifo, pid, client_state)

    # waiting for receiver thread to read the ACF and update client_state
    time.sleep(DELTA * 3)

    # inject log state to invoke second_callback
    client_state = 1  # 'kConnected' Client connected to DLT Daemon
    change_log_state(client, control_fifo, pid, client_state)

    # waiting for receiver thread to read the ACF and update client_state
    time.sleep(DELTA)

    # kill dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.is_running is False

    stdout_str, _ = get_test_data(channel_stdout_file, channel_stderr_file, DEBUG)
    assert (
        re.search(r"LogState_BT: callback\[1\]: No remote client detected", stdout_str)
        is not None
    ), stdout_str
    assert (
        re.search(r"LogState_BT: callback\[2\]: Remote client is connected", stdout_str)
        is not None
    ), stdout_str
