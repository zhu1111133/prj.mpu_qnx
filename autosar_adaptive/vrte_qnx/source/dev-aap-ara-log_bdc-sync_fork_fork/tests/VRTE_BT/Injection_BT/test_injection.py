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

import os
import pathlib
import re
import threading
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

SINK = "Remote"  # sink can be "Console" or "Remote"
DELTA = 2
LOGLEVEL = 3  # WARN
WAIT_FOR_DLT_READER = 2
WAIT_FOR_READING_MSG = 0.5
DEBUG = False

DLT_USER_IPC_PATH = pathlib.Path(testkit.IPC_PATH)
LMF = DLT_USER_IPC_PATH / "dlt"  # Log Message FIFO

LOGGER: logging.Logger = logging.getLogger(__name__)

def check_log_message_fifo(connection_details):
    """ read data_fifo and validate"""

    time.sleep(DELTA)

    testkit.exec_cmd_on_target(connection_details, "rm /tmp/data_fifo_out") # This is not required to be changed when changing IPC path
    testkit.exec_cmd_on_target(
        connection_details, f"while :; do cat {LMF} >> /tmp/data_fifo_out ; done  &"
    ) # This is not required to be changed when changing IPC path

    data_fifo_on_host = cfg.root_dir.joinpath("_bin", "dlt")
    testkit.copy_to_host(connection_details, "/tmp/data_fifo_out",
                           str(data_fifo_on_host)) # This is not required to be changed when changing IPC path

    if os.path.exists(data_fifo_on_host) and os.stat(f"{data_fifo_on_host}").st_size:
        with data_fifo_on_host.open("rb") as fifo:
            assert dlt_user.check_data_stream(fifo, "Injection_BT")
        os.remove(data_fifo_on_host)
    else:
        raise AssertionError("Unable to read and validate LOG Message FIFO\n")


def change_log_level(connection_details, control_fifo: pathlib.Path, pid: str, pos: int):
    """ set loglevel and write data to control_fifo """

    control_fifo_on_host = cfg.root_dir.joinpath("_bin", f"dlt{pid}")

    with control_fifo_on_host.open("wb") as fifo:
        # NOTE: "DltUserControlSetLogLevel(LOGLEVEL).pack(1)" actually means: set log
        # level of context, which is at 2nd postion in context array, to this LOGLEVEL.
        # FYI: we actually passing 1 as offset/LogLevel pos to funtion pack(). Tracing
        # upward in ara::log implementation as well as testing framework, we could
        # find out offset is taken as "index of context" inside the context array.
        # decide a context (e.g., context at "offset is 1") to change_log_level.
        fifo.write(dlt_user.DltUserControlSetLogLevel(LOGLEVEL).pack(pos))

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
    print("Injection_BT EXITED WITH STATUS: ", exit_status)

    stdout_str = stdout
    stderr_str = stderr

    if exit_status != 0 or debug:
        print("STDERR:\n", stderr_str)
        print("STDOUT:\n", stdout_str)

    assert exit_status == 0
    assert len(stdout_str) != 0

    return stdout_str, stderr_str


def setup_target(connection_details, my_dlt_reader, name: str):
    """ setup target for Injection_BT with dlt-daemon running """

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

def test_injection():
    """ Injection_BT test verification """

    if SINK == "Remote":
        my_dlt_reader = DltReader()

    # arrange
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "Injection_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    dlt_daemon = setup_target(connection_details, my_dlt_reader, name)

    # act
    # run Injection_BT
    check_log_message_fifo_thread = (
        threading.Thread(target=check_log_message_fifo, args=(connection_details,))
        if DEBUG
        else None
    )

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
    if DEBUG:
        check_log_message_fifo_thread.start()

    while not channel_stdout_file.channel.exit_status_ready():
        if channel_stdout_file.channel.recv_ready():
            content = channel_stdout_file.channel.recv(1024)
            print("[DEBUG] channel_stdout_file content: ", content)
            pid = int(content)
            break

    control_fifo = DLT_USER_IPC_PATH / f"dlt{pid}"
    testkit.waitfor(connection_details, control_fifo)

    # change the log level to Warn for position 0. Please check explanation in change_log_level().
    change_log_level(connection_details, control_fifo, pid, 0)
    # sleep for reding control message by application
    time.sleep(WAIT_FOR_READING_MSG)
    # change the log level to Warn for position 1
    change_log_level(connection_details, control_fifo, pid, 1)
    time.sleep(WAIT_FOR_READING_MSG)
    # change the log level to Warn for position 2
    change_log_level(connection_details, control_fifo, pid, 2)

    # unlock Injection_BT
    time.sleep(DELTA)
    channel_stdin_file.write(b"x\n")
    channel_stdin_file.flush()
    time.sleep(DELTA)

    if SINK == "Remote":
        time.sleep(WAIT_FOR_DLT_READER)
        my_dlt_reader.shutdown()

    # kill dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.dlt_daemon.is_running() is False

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
        app_messages: List[DltMessage] = my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id='INBT')])
        assert testkit.check_dlt_messages(app_messages, [
                                        "Fatal log #1", "Error log #1", "Warn log #1", "Info log #1", "Fatal log #2", "Error log #2", "Warn log #2"], DEBUG) is True
        assert testkit.check_dlt_messages(
            app_messages, ["Info log #2"], DEBUG) is False
        assert testkit.check_dlt_messages(
            app_messages, ["Debug log #1"], DEBUG) is False
        assert testkit.check_dlt_messages(
            app_messages, ["Debug log #2"], DEBUG) is False

        # NOTE: we can put DEBUG or "whatever value, which is different from True" inside check_dlt_messages() function to disable internal testing log
        assert testkit.check_dlt_messages(app_messages, ["Fatal log_2 #1", "Error log_2 #1", "Warn log_2 #1", "Info log_2 #1",
                                        "Debug log_2 #1", "Verbose log_2 #1", "Fatal log_2 #2", "Error log_2 #2", "Warn log_2 #2"], DEBUG) is True
        assert testkit.check_dlt_messages(
            app_messages, ["Info log_2 #2"], DEBUG) is False
        assert testkit.check_dlt_messages(
            app_messages, ["Debug log_2 #2"], DEBUG) is False

        assert testkit.check_dlt_messages(
            app_messages, ["Fatal log_3 #1"], DEBUG) is True
        assert testkit.check_dlt_messages(
            app_messages, ["Warn log_3 #2"], DEBUG) is True
        assert testkit.check_dlt_messages(
            app_messages, ["Fatal log_3 #2"], DEBUG) is True
        assert testkit.check_dlt_messages(
            app_messages, ["Warn log_3 #1"], DEBUG) is False
        assert testkit.check_dlt_messages(
            app_messages, ["Info log_3 #2"], DEBUG) is False
        assert testkit.check_dlt_messages(
            app_messages, ["Debug log_3 #2"], DEBUG) is False

    env.update(heap_tracer.finish(ht_state))
