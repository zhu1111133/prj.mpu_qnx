#!/usr/bin/env python3
# ===================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------
# (c) [2024] ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ===================================================================

import time
import logging
from exceptions import UnknownOSError
import heap_tracer
from dlt_daemon import DltDaemon
from dlt_system import DltSystem
from pytatoo import DltMessage, DltReader, SshClient
from pytatoo.dlt.filter import DltFilterAppId, DltFilterContextId
from typing import List
import testkit
DEBUG = True

# time to wait for dltreader to get the logs from dlt-daemon in seconds
WAIT_TIME = 12

def check_systemlog(my_dlt_reader, filters_app_id, filters_context_id):
    all_messages: List[DltMessage] = my_dlt_reader.get_list_filtered()
    if DEBUG:
        print("ALL MSG: ", all_messages)
        print("filters_app_id: ", filters_app_id)
        print("filters_context_id: ", filters_context_id)

    system_messages: List[DltMessage] = my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id),
                                                                                            DltFilterContextId(filters_context_id)])

    # check message existing
    assert len(system_messages) > 0
    assert testkit.check_dlt_messages(system_messages, [r"This is system log info\."]) is True
    assert testkit.check_dlt_messages(system_messages, [r"This is system log notice\."]) is True
    assert testkit.check_dlt_messages(system_messages, [r"This is system log info \[AFTER pause\]\."]) is True
    assert testkit.check_dlt_messages(system_messages, [r"This is system log notice \[AFTER pause\]."]) is True

    # check time stamp
    time_info_before = testkit.get_dlt_messages_timestamp(system_messages, r"This is system log info\.")
    time_notice_before = testkit.get_dlt_messages_timestamp(system_messages, r"This is system log notice\.")
    time_info_after = testkit.get_dlt_messages_timestamp(system_messages, r"This is system log info \[AFTER pause\]\.")
    time_notice_after = testkit.get_dlt_messages_timestamp(system_messages, r"This is system log notice \[AFTER pause\]\.")

    assert time_info_before < time_info_after
    assert time_notice_before < time_notice_after


def test_dlt_system_logging():
    """ SystemLogger_BT test verification """
    connection_details = testkit.create_connection_details()
    env, test_path, _ = testkit.initialize_test_environment()
    name = "SystemLogger_BT"

    # cleanup for dlt-daemon pipe
    testkit.exec_cmd_on_target(connection_details=connection_details, cmd=testkit.get_rm_ipc_cmd())

    # test app (run until pause), slog2, dlt-daemon, resume test app
    env_var = testkit.env_command(env)
    ssh_client = SshClient(connection_details)
    ssh_client.connect()
    command = f"{env_var} echo $$; exec {test_path}{name}"
    channel_stdin_file, channel_stdout_file, channel_stderr_file = ssh_client.exec_command_non_blocking(
        command
    )
    if DEBUG:
        print("COMMAND: ", command)

    # copy dlt config file to target
    dlt_cfg_path = testkit.copy_dltd_cfg_to_target(connection_details=connection_details, test_name=name)

    # wait for application to log message to slog2/journal
    time.sleep(WAIT_TIME)

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(connection_details, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.dlt_daemon.is_running() is True

    dlt_system = DltSystem(connection_details, cfg_file_path=dlt_cfg_path)
    dlt_system.start()
    assert dlt_system.dlt_system.is_running() is True

    my_dlt_reader = DltReader()
    my_dlt_reader.connect()

    # unlock SystemLogger_BT
    time.sleep(WAIT_TIME)
    channel_stdin_file.write(b"x\n")
    channel_stdin_file.flush()
    time.sleep(WAIT_TIME)
    my_dlt_reader.shutdown()

    # kill the dlt daemon process
    dlt_system.kill()
    assert dlt_system.dlt_system.is_running() is False

    dlt_daemon.kill()
    assert dlt_daemon.dlt_daemon.is_running() is False

    target_info = testkit.get_variant_data()
    filters_app_id = ""
    filters_context_id = ""
    if target_info.get("domain") == "VRTEonQNX":
        filters_app_id = "QSYM"
        filters_context_id = "QSLA"
    elif target_info.get("domain") == "VRTEonLinux":
        filters_app_id = "SYS"
        filters_context_id = "JOUR"
    else:
        logging.error(
            "target domain name doesn't match with VRTEonQNX or VRTEonLinux"
        )
        raise UnknownOSError("Unknown operating system")

    check_systemlog(my_dlt_reader, filters_app_id, filters_context_id)


def test_dlt_system_timing():
    """ SystemLogger_BT test verification """
    connection_details = testkit.create_connection_details()
    env, test_path, _ = testkit.initialize_test_environment()
    name = "SystemLogger_BT"

    # cleanup for dlt-daemon pipe
    testkit.exec_cmd_on_target(connection_details=connection_details, cmd=testkit.get_rm_ipc_cmd())

    # test app (run until pause), slog2, dlt-daemon, resume test app
    env_var = testkit.env_command(env)
    ssh_client = SshClient(connection_details)
    ssh_client.connect()
    command = f"{env_var} echo $$; exec {test_path}{name}"
    channel_stdin_file, channel_stdout_file, channel_stderr_file = ssh_client.exec_command_non_blocking(
        command
    )
    if DEBUG:
        print("COMMAND: ", command)

    # copy dlt config file to target
    dlt_cfg_path = testkit.copy_dltd_cfg_to_target(connection_details=connection_details, test_name=name)

    # copy dlt-qnx-system.conf or dlt-system.conf for test
    cwd = str(testkit.get_current_src_path())
    target = "/opt/vrte/dev-aap-dlt/etc"
    target_info = testkit.get_variant_data()
    confs = []
    if target_info.get("domain") == "VRTEonQNX":
        confs.append("dlt-qnx-system.conf")
        confs.append("dlt-slog2ctxt.json")
    elif target_info.get("domain") == "VRTEonLinux":
        confs.append("dlt-system.conf")
    else:
        logging.error(
            "target domain name doesn't match with VRTEonQNX or VRTEonLinux"
        )
        raise UnknownOSError("Unknown operating system")

    for conf in confs:
        testkit.copy_to_target(connection_details, f"{cwd}/configuration_mod/{conf}", target)

    # wait for application to log message to slog2/journal
    time.sleep(WAIT_TIME)

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(connection_details, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.dlt_daemon.is_running() is True

    dlt_system = DltSystem(connection_details, cfg_file_path=dlt_cfg_path)
    dlt_system.start()
    assert dlt_system.dlt_system.is_running() is True

    # copy original dlt-qnx-system.conf or dlt-system.conf
    for conf in confs:
        testkit.copy_to_target(connection_details, f"{cwd}/configuration_orignal/{conf}", target)

    my_dlt_reader = DltReader()
    my_dlt_reader.connect()

    # Pause SystemLogger_BT
    time.sleep(WAIT_TIME)

    # Unpause SystemLogger_BT
    channel_stdin_file.write(b"x\n")
    channel_stdin_file.flush()
    time.sleep(WAIT_TIME)
    my_dlt_reader.shutdown()

    # kill the dlt daemon process
    dlt_system.kill()
    assert dlt_system.dlt_system.is_running() is False

    dlt_daemon.kill()
    assert dlt_daemon.dlt_daemon.is_running() is False

    # application id and context id configured by configuration file
    filters_app_id = "TEST" # taking effect of dlt-qnx-system.conf/dlt-system.conf
    filters_context_id = ""
    if target_info.get("domain") == "VRTEonQNX":
        filters_context_id = "SLBT" # taking effect of dlt-slog2ctxt.json
    elif target_info.get("domain") == "VRTEonLinux":
        filters_context_id = "ADPT"
    else:
        logging.error(
            "target domain name doesn't match with VRTEonQNX or VRTEonLinux"
        )
        raise UnknownOSError("Unknown operating system")

    check_systemlog(my_dlt_reader, filters_app_id, filters_context_id)
