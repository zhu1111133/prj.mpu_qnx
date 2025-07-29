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

import os
import pathlib
import re
import time
import dlt_user
import globals as cfg
import heap_tracer
from dlt_daemon import DltDaemon
from pytatoo import DltMessage, SshClient, DltReader
from pytatoo.dlt.filter import DltFilterAppId
from typing import List
import logging
import testkit

DELTA = 3
LOGLEVEL = 3  # WARN
WAIT_FOR_DLT_READER = 8
DEBUG = False

DLT_USER_IPC_PATH = pathlib.Path(testkit.IPC_PATH)
LMF = DLT_USER_IPC_PATH / "dlt"  # Log Message FIFO
LOGGER: logging.Logger = logging.getLogger(__name__)

def validate_stdout(stdout):
    assert not re.search('Ctx2 Logging with Verbose level', stdout)
    assert not re.search('Ctx2 Logging with Debug level', stdout)
    assert re.search('Ctx2 Logging with Info level', stdout)
    assert re.search('Ctx2 Logging with Warn level', stdout)
    assert re.search('Ctx2 Logging with Error level', stdout)
    assert re.search('Ctx2 Logging with Fatal level', stdout)

def validate_dlt(dlt_reader):

    app_messages: List[DltMessage] = dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id='MSAP')])

    assert testkit.check_dlt_included_messages(app_messages,["Ctx1 Logging with Verbose level","Ctx1 Logging with Warn level","Ctx1 Logging with Error level","Ctx1 Logging with Fatal level"])
    assert testkit.check_dlt_excluded_messages(app_messages,["Ctx1 Logging with Debug level","Ctx1 Logging with Info level"])

def change_log_level(connection_details, control_fifo: pathlib.Path, pid: str):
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
        testkit.copy_to_target(
            connection_details, control_fifo_on_host, DLT_USER_IPC_PATH)
        os.remove(control_fifo_on_host)
    else:
        raise AssertionError(
            "Unable to write control data to Application Control FIFO\n"
        )

def get_test_data(channel_stdout_file, channel_stderr_file, debug: bool = False):
    """ get stdout, stderr """

    stdout = channel_stdout_file.readlines()
    stderr = channel_stderr_file.readlines()
    exit_status = channel_stdout_file.channel.recv_exit_status()
    print("InjectionMulSinkDiffLvl_BT EXITED WITH STATUS: ", exit_status)

    stdout_str = str(stdout)
    stderr_str = str(stderr)

    if exit_status != 0 or debug:
        print("STDERR:\n", stderr_str)
        print("STDOUT:\n", stdout_str)

    assert exit_status == 0
    assert len(stdout_str) != 0

    return stdout_str, stderr_str


def setup_target(connection_details, my_dlt_reader, name: str):
    """ setup target for InjectionMulSinkDiffLvl_BT with dlt-daemon running """

    # cleanup for dlt-daemon pipe
    testkit.exec_cmd_on_target(connection_details, cmd=testkit.get_rm_ipc_cmd())

    # copy dlt config file to target
    dlt_cfg_path = testkit.copy_dltd_cfg_to_target(connection_details, test_name=name)

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(connection_details, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.dlt_daemon.is_running() is True

    my_dlt_reader.connect()

    # NOTE: dlt-daemon will create the LMF
    # testkit.exec_cmd_on_target(client, f"mkfifo {LMF}")
    # testkit.waitfor(client, LMF)

    return dlt_daemon


def test_injection_multiple_sink_levels():
    """ InjectionMulSinkDiffLvl_BT test verification """

    my_dlt_reader = DltReader()

    # arrange
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "InjectionMulSinkDiffLvl_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    dlt_daemon = setup_target(connection_details, my_dlt_reader, name)

    # copy ecu config files for app to target
    cfg_path = testkit.copy_app_cfg_to_target(connection_details, test_name=name)
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    env_var = testkit.env_command(env)

    ssh_client = SshClient(connection_details)
    ssh_client.connect()

    command = f"{env_var} echo $$; exec {test_path}{name}"
    channel_stdin_file, channel_stdout_file, channel_stderr_file = ssh_client.exec_command_non_blocking(
        command
    )
    print("COMMAND: ", command)

    while not channel_stdout_file.channel.exit_status_ready():
        if channel_stdout_file.channel.recv_ready():
            content = channel_stdout_file.channel.recv(1024)
            print("[DEBUG] channel_stdout_file content: ", content)
            pid = int(content)
            break

    control_fifo = DLT_USER_IPC_PATH / f"dlt{pid}"
    testkit.waitfor(connection_details, control_fifo)

    change_log_level(connection_details, control_fifo, pid)

    # unlock InjectionMulSinkDiffLvl_BT
    channel_stdin_file.write(b"x\n")
    channel_stdin_file.flush()
    time.sleep(DELTA)

    time.sleep(WAIT_FOR_DLT_READER)
    my_dlt_reader.shutdown()

    # kill dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.dlt_daemon.is_running() is False

    stdout_str, _ = get_test_data(channel_stdout_file, channel_stderr_file)

    # assert
    validate_stdout(stdout_str)
    validate_dlt(dlt_reader=my_dlt_reader)

    env.update(heap_tracer.finish(ht_state))

