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

import re
import random
import signal
import time
import heap_tracer
from dlt_daemon import DltDaemon
from pytatoo import DltMessage, DltReader
from pytatoo.dlt.filter import DltFilterAppId
from typing import List
import testkit

WAIT_FOR_DLT_READER = 3

NUM_MSGS = 10000
TIMEOUT = 50
DEBUG = False


def test_sync_console():
    """Sync_Console_BT test verification"""
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    # arrange
    name = "Sync_Console_BT"
    ctx_id = "SBCL"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    # copy ecu config files for app to target
    cfg_path = testkit.copy_app_cfg_to_target(connection_details=connection_details, test_name=name)

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    testkit.mark_timeout(TIMEOUT)

    exit_status, stdout, stderr = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)


    if DEBUG:
        print("STDOUT:\n", stdout)
        print("STDERR:\n", stderr)

    # disable the alarm
    signal.alarm(0)

    assert exit_status == 0
    assert len(stdout) != 0

    random_value = random.randint(0, NUM_MSGS - 1)
    assert (
        re.search(r"{} : Log message {}".format(ctx_id, random_value), stdout)
        is not None
    )

    env.update(heap_tracer.finish(ht_state))


def test_sync_network():
    """Sync_Network_BT test verification"""
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    # arrange
    name = "Sync_Network_BT"
    ctx_id = "SBNL"
    app_id = "SNBT"
    timeout = TIMEOUT

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))


    # cleanup for dlt-daemon pipe
    testkit.exec_cmd_on_target(connection_details=connection_details, cmd=testkit.get_rm_ipc_cmd())

    # copy dlt config file to target
    dlt_cfg_path = testkit.copy_dltd_cfg_to_target(connection_details=connection_details, test_name=name)

    # copy ecu config files for app to target
    cfg_path = testkit.copy_app_cfg_to_target(connection_details=connection_details, test_name=name)

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(connection_details, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.dlt_daemon.is_running() is True

    if DEBUG:
        my_dlt_reader = DltReader()
        my_dlt_reader.connect()

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    testkit.mark_timeout(timeout)

    exit_status, stdout, stderr = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    if DEBUG:
        print("STDOUT:\n", stdout)
        print("STDERR:\n", stderr)

    # disable the alarm
    signal.alarm(0)

    assert exit_status == 0
    assert len(stdout) != 0

    if DEBUG:
        time.sleep(WAIT_FOR_DLT_READER)
        my_dlt_reader.shutdown()

    # kill the dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.dlt_daemon.is_running() is False

    assert re.search(r"{} : Log message".format(ctx_id), stdout) is None

    if DEBUG:
        app_messages: List[DltMessage] = my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id=app_id)])
        random_value = random.randint(0, NUM_MSGS - 1)

        assert (
            testkit.check_dlt_messages(
                app_messages, [f"{ctx_id} : Log message {random_value}"]
            )
            is True
        )

    env.update(heap_tracer.finish(ht_state))



def test_sync_order():
    """
    Test verification for Sync_Order_BT
    """
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    # Arrange
    app_name = "Sync_Order_BT"
    cfg_test_name = "Sync_Console_BT"
    delimiter = "#$#$&*@"  # should be same as the one used in Sync_Order_BT.cpp file
    num_msgs = 100
    expected_log = "SyncMessage - Test message i ="

    ht_state = heap_tracer.start(app_name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    # Copy ecu config files for app to target
    cfg_path = testkit.copy_app_cfg_to_target(connection_details=connection_details, test_name=cfg_test_name)

    # Act
    # Set environment variables and pass arguments to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path

    exit_status, stdout, stderr = testkit.run_tests_app(name=app_name, path=test_path, args=[], env=env, connection_details=connection_details)

    if DEBUG:
        print("STDOUT:\n", stdout)
        print("STDERR:\n", stderr)

    # Assert
    assert exit_status == 0, f"Test {app_name} failed with exit status {exit_status}"
    assert len(stdout) != 0, f"No output received from {app_name}"

    output_log_messages = stdout.split(delimiter)
    assert (
        len(output_log_messages) == 2
    ), f"Delimiter log message: {delimiter} is not streamed to console"

    logs_before_delim, logs_after_delim = output_log_messages

    # Verify if the log messages are correctly streamed before delimiter
    num_output_msgs_before_delim = len(re.findall(expected_log, logs_before_delim))
    assert (
        num_output_msgs_before_delim == num_msgs // 2
    ), f"The number of log messages before delimiter should be {num_msgs//2} but {num_output_msgs_before_delim} were available"

    random_value = random.randint(0, num_msgs // 2 - 1)
    assert re.search(
        rf"{expected_log} {random_value}", logs_before_delim
    ), f"Expected log message {expected_log} {random_value} not found in logs before delimiter"

    # Verify if the log messages are correctly streamed after delimiter
    num_output_msgs_after_delim = len(re.findall(expected_log, logs_after_delim))
    assert (
        num_output_msgs_after_delim == num_msgs // 2
    ), f"The number of log messages after delimiter should be {num_msgs//2} but {num_output_msgs_after_delim} were available"

    random_value = random.randint(50, num_msgs - 1)
    assert re.search(
        rf"{expected_log} {random_value}", logs_after_delim
    ), f"Expected log message {expected_log} {random_value} not found in logs after delimiter"

    env.update(heap_tracer.finish(ht_state))
