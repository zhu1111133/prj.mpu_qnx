#!/usr/bin/env python3
# ============================================================================
# C O P Y R I G H T
# ----------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH and DENSO corporation. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ============================================================================

import os
import pathlib
import re
import threading
import time
import typing

import paramiko
from funtatoo import dlt_user
from funtatoo import globals as cfg
from funtatoo import utils
from funtatoo.dlt_daemon import DltDaemon
from pytatoo import DltReceive

DELTA = 3
LOGLEVEL = 3  # WARN
WAIT_FOR_DLT_RECEIVE = 8
DEBUG = False

DLT_USER_IPC_PATH = pathlib.Path("/tmp")
LMF = DLT_USER_IPC_PATH / "dlt"  # Log Message FIFO
USER_CONTROL_FIFO_DIR = ""

def validate_stdout(stdout):
    assert not re.search('Ctx2 Logging with Verbose level', stdout)
    assert not re.search('Ctx2 Logging with Debug level', stdout)
    assert re.search('Ctx2 Logging with Info level', stdout)
    assert re.search('Ctx2 Logging with Warn level', stdout)
    assert re.search('Ctx2 Logging with Error level', stdout)
    assert re.search('Ctx2 Logging with Fatal level', stdout)

def validate_dlt(dlt_msgs):
    assert utils.check_dlt_included_messages(dlt_msgs,["Ctx1 Logging with Verbose level","Ctx1 Logging with Warn level","Ctx1 Logging with Error level","Ctx1 Logging with Fatal level"])
    assert utils.check_dlt_excluded_messages(dlt_msgs,["Ctx1 Logging with Debug level","Ctx1 Logging with Info level"])

def change_log_level(client: paramiko.SSHClient, control_fifo: pathlib.Path, pid: str):
    """ set loglevel and write data to control_fifo """

    control_fifo_on_host = cfg.root_dir.joinpath("_bin", f"dlt{pid}")

    with control_fifo_on_host.open("wb") as fifo:
        # NOTE: "DltUserControlSetLogLevel(LOGLEVEL).pack(1)" actually means: set log
        # level of context, which is at 2nd postion in context array, to this LOGLEVEL.
        # FYI: we actually passing 1 as offset/LogLevel pos to funtion pack(). Tracing
        # upward in ara::log implementation as well as testing framework, we could
        # find out offset is taken as "index of context" inside the context array.
        fifo.write(dlt_user.DltUserControlSetLogLevel(LOGLEVEL).pack(0))
        # decide a context (e.g., context at "offset is 1") to change_log_level.
        # fifo.write(dlt_user.DltUserControlSetLogLevel(LOGLEVEL).pack(1))
        # fifo.write(dlt_user.DltUserControlSetLogLevel(LOGLEVEL).pack(2))
        if os.stat(f"{control_fifo_on_host}").st_size:
            raise AssertionError("control fifo on host is empty")

    if os.path.isfile(control_fifo_on_host):
        utils.transfer_to_target(
            client, control_fifo_on_host, str(control_fifo))
        os.remove(control_fifo_on_host)
    else:
        raise AssertionError(
            "Unable to write control data to Application Control FIFO\n"
        )


def run_injection_test(
    client: paramiko.SSHClient, env: typing.Dict, test_path: pathlib.Path, name: str
):
    """ run InjectionMulSinkDiffLvl_BT """

    # copy ecu config files for app to target
    cfg_path = utils.copy_app_cfg_to_target(client=client, test_name=name)
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    env = utils.env_command(env)

    command = f"{env} echo $$; exec {test_path}{name}"
    channel_stdin_file, channel_stdout_file, channel_stderr_file = client.exec_command(
        command
    )

    print("COMMAND: ", command)
    return channel_stdin_file, channel_stdout_file, channel_stderr_file


def get_test_data(channel_stdout_file, channel_stderr_file, debug: bool = False):
    """ get stdout, stderr """

    stdout = channel_stdout_file.readlines()
    stderr = channel_stderr_file.readlines()
    exit_status = channel_stdout_file.channel.recv_exit_status()
    print("InjectionMulSinkDiffLvl_BT EXITED WITH STATUS: ", exit_status)

    stdout_str = "".join(stdout)
    stderr_str = "".join(stderr)

    if exit_status != 0 or debug:
        print("STDERR:\n", stderr_str)
        print("STDOUT:\n", stdout_str)

    assert exit_status == 0
    assert len(stdout_str) != 0

    return stdout_str, stderr_str


def setup_target(client: paramiko.SSHClient, name: str):
    """ setup target for InjectionMulSinkDiffLvl_BT with dlt-daemon running """

    # cleanup for dlt-daemon pipe
    utils.exec_cmd_on_target(client=client, cmd="rm -rf /tmp/dev-aap-dlt")

    # copy dlt config file to target
    dlt_cfg_path = utils.copy_dltd_cfg_to_target(client=client, test_name=name)


    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(client=client, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.is_running is True

    # NOTE: dlt-daemon will create the LMF
    # utils.exec_cmd_on_target(client, f"mkfifo {LMF}")
    # utils.waitfor(client, LMF)

    return dlt_daemon


def test_injection_multiple_sink_levels(connect_to_target, get_dlt):
    """ InjectionMulSinkDiffLvl_BT test verification """

    # arrange
    name = "InjectionMulSinkDiffLvl_BT"
    client, env, test_path, _ = connect_to_target
    dlt_daemon = setup_target(client, name)

    dlt: DltReceive = get_dlt
    dlt.start_trace()

    channel_stdin_file, channel_stdout_file, channel_stderr_file = run_injection_test(
        client, env, test_path, name
    )

    # inject log level for a specified context (this context will be decided inside change_log_level() function)
    pid = int(channel_stdout_file.readline())
    control_fifo = DLT_USER_IPC_PATH / f"dlt{pid}"
    utils.waitfor(client, control_fifo)

    change_log_level(client, control_fifo, pid)

    # unlock InjectionMulSinkDiffLvl_BT
    time.sleep(DELTA)
    channel_stdin_file.write(b"x\n")
    channel_stdin_file.flush()
    time.sleep(DELTA)

    time.sleep(WAIT_FOR_DLT_RECEIVE)
    dlt.stop_trace()

    # kill dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.is_running is False

    app_messages = dlt.get_messages(app_id='MSAP')
    stdout_str, _ = get_test_data(channel_stdout_file, channel_stderr_file)

    # assert
    validate_stdout(stdout_str)
    validate_dlt(app_messages)
    
