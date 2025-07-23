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
import time
import dlt_user
import globals as cfg
import heap_tracer
from dlt_daemon import DltDaemon
from dlt_system import DltSystem
from dlt_receive import DltReceive
from pytatoo import DltReader
import testkit

SINK = "Remote"  # sink can be "Console" or "Remote"
DELTA = 2
LOGLEVEL = 3  # WARN
WAIT_FOR_DLT_READER = 2
WAIT_FOR_READING_MSG = 0.5
DEBUG = False

DLT_USER_IPC_PATH = pathlib.Path(testkit.IPC_PATH)
LMF = DLT_USER_IPC_PATH / "dlt"  # Log Message FIFO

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

def test_injection_dlt_system():
    """ Injection_BT test verification for dlt-system/dlt-qnx-system """
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()

    if SINK == "Remote":
        my_dlt_reader = DltReader()

    target_info = testkit.get_variant_data()

    # arrange
    name = "Injection_DLT_SYSTEM_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    # reuse Injection_BT flatbuffer configuration for Injection_BT_SYSTEM
    dlt_daemon = setup_target(connection_details, my_dlt_reader, "Injection_BT")

    # start dlt-receive
    dlt_receive = DltReceive(connection_details)
    dlt_receive.start()
    assert dlt_receive.dlt_receive.is_running() is True

    # start dlt-system/dlt-qnx-system
    dlt_system = DltSystem(connection_details)
    dlt_system.start()
    assert dlt_system.dlt_system.is_running() is True

    # inject log level for a specified context (this context will be decided inside change_log_level() function)
    process_info = dlt_system.dlt_system.process_info
    control_fifo = DLT_USER_IPC_PATH / f"dlt{process_info.pid}"
    if DEBUG:
        print("Control FIFO:\n", control_fifo)

    testkit.waitfor(connection_details, control_fifo)

    # prepare the log message command
    first_message = "FirstMessage_Info"
    first_command = ""
    second_message = "SecondMessage_Info"
    second_command = ""
    context_pos = 0

    if target_info.get('domain') == "VRTEonQNX":
        # use echo command and output the log as console log
        first_command = f"echo {first_message} > /dev/console"
        second_command = f"echo {second_message} > /dev/console"
        # offset for console log is 4.
        context_pos = 4
        # collected slogger name
        system_log = ("pci_server", "random", "devb_virtio", "iopkt", "console")

    else:  # VRTEonLinux
        # use logger command to output the log as journal log
        first_command = f"logger {first_message}"
        second_command = f"logger {second_message}"
        # offset for journal log is 1.
        context_pos = 1
        # collected journal name
        system_log = (r"SYS- JOUR.+kernel: Informational:", r"SYS- JOUR.+systemd-journal\[\d+\]", r"SYS- JOUR.+systemd\[\d+\]",
                      r"SYS- JOUR.+systemd-logind\[\d+\]", r"SYS- JOUR.+logger\[\d+\]")

    # add the many logs to update dlt-receive.log
    # sometime it is not updated immediately with few logs.
    for i in range(10):
        # Log message for system log. Log level is Info.
        testkit.exec_cmd_on_target(connection_details, first_command)
    # change the log level to Warn from Info
    change_log_level(connection_details, control_fifo, process_info.pid, context_pos)

    for i in range(10):
        # Log messge for system log. Log level is Info.
        testkit.exec_cmd_on_target(connection_details, second_command)

    # wait writing file
    time.sleep(DELTA)

    if SINK == "Remote":
        time.sleep(WAIT_FOR_DLT_READER)
        my_dlt_reader.shutdown()

    # kill dlt-system, process
    dlt_system.kill()
    assert dlt_system.dlt_system.is_running() is False

    # kill dlt-receive, process
    dlt_receive.kill()
    assert dlt_receive.dlt_receive.is_running() is False

    # kill dlt-daemon, process
    dlt_daemon.kill()
    assert dlt_daemon.dlt_daemon.is_running() is False

    # download dlt log file created by dlt_receive module
    testkit.copy_to_host(connection_details, f"/tmp/{dlt_receive.log_file}", f"{cfg.test_dir}")

    with open(f"{cfg.test_dir}/{dlt_receive.log_file}") as file:
        output = file.read()
        if DEBUG:
            print("TRACE:\n", output)
        assert re.search(
            first_message, output)
        assert not re.search(
            second_message, output)
        for log in system_log:
            assert re.search(
                log, output)

    env.update(heap_tracer.finish(ht_state))
