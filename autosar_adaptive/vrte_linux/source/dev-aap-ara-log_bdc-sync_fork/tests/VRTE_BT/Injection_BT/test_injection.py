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

SINK = "Remote"  # sink can be "Console" or "Remote"
DELTA = 2
LOGLEVEL = 3  # WARN
WAIT_FOR_DLT_RECEIVE = 2
DEBUG = False

DLT_USER_IPC_PATH = pathlib.Path("/tmp")
LMF = DLT_USER_IPC_PATH / "dlt"  # Log Message FIFO
USER_CONTROL_FIFO_DIR = ""


def check_log_message_fifo(client: paramiko.SSHClient):
    """ read data_fifo and validate"""

    time.sleep(DELTA)

    utils.exec_cmd_on_target(client, "rm /tmp/data_fifo_out")
    utils.exec_cmd_on_target(
        client, f"while :; do cat {LMF} >> /tmp/data_fifo_out ; done  &"
    )

    data_fifo_on_host = cfg.root_dir.joinpath("_bin", "dlt")
    utils.transfer_to_host(client, "/tmp/data_fifo_out",
                           str(data_fifo_on_host))

    if os.path.exists(data_fifo_on_host) and os.stat(f"{data_fifo_on_host}").st_size:
        with data_fifo_on_host.open("rb") as fifo:
            assert dlt_user.check_data_stream(fifo, "Injection_BT")
        os.remove(data_fifo_on_host)
    else:
        raise AssertionError("Unable to read and validate LOG Message FIFO\n")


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
        fifo.write(dlt_user.DltUserControlSetLogLevel(LOGLEVEL).pack(1))
        fifo.write(dlt_user.DltUserControlSetLogLevel(LOGLEVEL).pack(2))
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
    """ run Injection_BT """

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
    print("Injection_BT EXITED WITH STATUS: ", exit_status)

    stdout_str = "".join(stdout)
    stderr_str = "".join(stderr)

    if exit_status != 0 or debug:
        print("STDERR:\n", stderr_str)
        print("STDOUT:\n", stdout_str)

    assert exit_status == 0
    assert len(stdout_str) != 0

    return stdout_str, stderr_str


def setup_target(client: paramiko.SSHClient, name: str):
    """ setup target for Injection_BT with dlt-daemon running """

    # cleanup for dlt-daemon pipe
    utils.exec_cmd_on_target(client, f"rm -rf /tmp/dev-aap-dlt")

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


def test_injection(connect_to_target, get_dlt):
    """ Injection_BT test verification """

    # arrange
    name = "Injection_BT"
    client, env, test_path, _ = connect_to_target
    dlt_daemon = setup_target(client, name)

    if SINK == "Remote":
        dlt: DltReceive = get_dlt
        dlt.start_trace()

    # act
    # run Injection_BT
    check_log_message_fifo_thread = (
        threading.Thread(target=check_log_message_fifo, args=(client,))
        if DEBUG
        else None
    )
    channel_stdin_file, channel_stdout_file, channel_stderr_file = run_injection_test(
        client, env, test_path, name
    )
    if DEBUG:
        check_log_message_fifo_thread.start()

    # inject log level for a specified context (this context will be decided inside change_log_level() function)
    pid = int(channel_stdout_file.readline())
    control_fifo = DLT_USER_IPC_PATH / f"dlt{pid}"
    utils.waitfor(client, control_fifo)
    change_log_level(client, control_fifo, pid)

    # unlock Injection_BT
    time.sleep(DELTA)
    channel_stdin_file.write(b"x\n")
    channel_stdin_file.flush()
    time.sleep(DELTA)

    if SINK == "Remote":
        time.sleep(WAIT_FOR_DLT_RECEIVE)
        dlt.stop_trace()

    # kill dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.is_running is False

    # assert
    stdout_str, _ = get_test_data(channel_stdout_file, channel_stderr_file)
    if SINK == "Console":
        assert re.search(
            r"ECU1 INBT CHNG log fatal V 3 \[Fatal log #1\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CHNG log error V 3 \[Error log #1\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CHNG log warn V 3 \[Warn log #1\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CHNG log info V 3 \[Info log #1\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CHNG log fatal V 3 \[Fatal log #2\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CHNG log error V 3 \[Error log #2\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CHNG log warn V 3 \[Warn log #2\]", stdout_str)
        assert not re.search(
            r"ECU1 INBT CHNG log info V 3 \[Info log #2\]", stdout_str)

        assert re.search(
            r"ECU1 INBT CTX2 log fatal V 3 \[Fatal log_2 #1\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CTX2 log error V 3 \[Error log_2 #1\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CTX2 log debug V 3 \[Debug log_2 #1\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CTX2 log warn V 3 \[Warn log_2 #1\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CTX2 log info V 3 \[Info log_2 #1\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CTX2 log verbose V 3 \[Verbose log_2 #1\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CTX2 log fatal V 3 \[Fatal log_2 #2\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CTX2 log error V 3 \[Error log_2 #2\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CTX2 log warn V 3 \[Warn log_2 #2\]", stdout_str)
        assert not re.search(
            r"ECU1 INBT CTX2 log info V 3 \[Info log_2 #2\].*", stdout_str)

        assert not re.search(
            r"ECU1 INBT CTX3 log warn V 1 \[Warn log_3 #1\]", stdout_str)
        assert not re.search(
            r"ECU1 INBT CTX3 log info V 1 \[Info log_3 #1\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CTX3 log fatal V 1 \[Fatal log_3 #1\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CTX3 log warn V 1 \[Warn log_3 #2\]", stdout_str)
        assert re.search(
            r"ECU1 INBT CTX3 log fatal V 1 \[Fatal log_3 #2\]", stdout_str)
        assert not re.search(
            r"ECU1 INBT CTX3 log info V 1 \[Info log_3 #2\]", stdout_str)

    if DEBUG:
        check_log_message_fifo_thread.join()

    if SINK == "Remote":
        app_messages = dlt.get_messages(app_id='INBT')
        assert utils.check_dlt_messages(app_messages, [
                                        "Fatal log #1", "Error log #1", "Warn log #1", "Info log #1", "Fatal log #2", "Error log #2", "Warn log #2"], DEBUG) is True
        assert utils.check_dlt_messages(
            app_messages, ["Info log #2"], DEBUG) is False
        assert utils.check_dlt_messages(
            app_messages, ["Debug log #1"], DEBUG) is False
        assert utils.check_dlt_messages(
            app_messages, ["Debug log #2"], DEBUG) is False

        # NOTE: we can put DEBUG or "whatever value, which is different from True" inside check_dlt_messages() function to disable internal testing log
        assert utils.check_dlt_messages(app_messages, ["Fatal log_2 #1", "Error log_2 #1", "Warn log_2 #1", "Info log_2 #1",
                                        "Debug log_2 #1", "Verbose log_2 #1", "Fatal log_2 #2", "Error log_2 #2", "Warn log_2 #2"], DEBUG) is True
        assert utils.check_dlt_messages(
            app_messages, ["Info log_2 #2"], DEBUG) is False
        assert utils.check_dlt_messages(
            app_messages, ["Debug log_2 #2"], DEBUG) is False

        assert utils.check_dlt_messages(
            app_messages, ["Fatal log_3 #1"], DEBUG) is True
        assert utils.check_dlt_messages(
            app_messages, ["Warn log_3 #2"], DEBUG) is True
        assert utils.check_dlt_messages(
            app_messages, ["Fatal log_3 #2"], DEBUG) is True
        assert utils.check_dlt_messages(
            app_messages, ["Warn log_3 #1"], DEBUG) is False
        assert utils.check_dlt_messages(
            app_messages, ["Info log_3 #2"], DEBUG) is False
        assert utils.check_dlt_messages(
            app_messages, ["Debug log_3 #2"], DEBUG) is False
