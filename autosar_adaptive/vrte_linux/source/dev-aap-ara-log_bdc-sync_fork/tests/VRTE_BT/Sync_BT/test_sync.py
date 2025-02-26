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

import time
import re
import random
import signal
from funtatoo import utils
from funtatoo.dlt_daemon import DltDaemon
from pytatoo import DltReceive

# time to wait for dltreceive to get the logs from dlt-daemon in seconds
WAIT_FOR_DLT_RECEIVE = 3
NUM_MSGS = 10000
TIMEOUT = 50
DEBUG = False


def test_sync_console(connect_to_target):
    """Sync_Console_BT test verification"""

    # arrange
    name = "Sync_Console_BT"
    ctx_id = "SBCL"

    client, env, test_path, _ = connect_to_target

    # copy ecu config files for app to target
    cfg_path = utils.copy_app_cfg_to_target(client=client, test_name=name)

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    utils.mark_timeout(TIMEOUT)
    exit_status, stdout, stderr = utils.run_test(
        client, env=env, path=test_path, name=name
    )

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


def test_sync_network(connect_to_target, get_dlt):
    """Sync_Network_BT test verification"""

    # arrange
    name = "Sync_Network_BT"
    ctx_id = "SBNL"
    app_id = "SNBT"
    timeout = 50

    client, env, test_path, _ = connect_to_target

    # cleanup for dlt-daemon pipe
    utils.exec_cmd_on_target(client=client, cmd="rm -rf /tmp/dev-aap-dlt")

    # copy dlt config file to target
    dlt_cfg_path = utils.copy_dltd_cfg_to_target(client=client, test_name=name)

    # copy ecu config files for app to target
    cfg_path = utils.copy_app_cfg_to_target(client=client, test_name=name)

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(client=client, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.is_running is True

    dlt = None
    if DEBUG:
        dlt: DltReceive = get_dlt
        dlt.start_trace()

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    utils.mark_timeout(timeout)
    exit_status, stdout, stderr = utils.run_test(
        client, env=env, path=test_path, name=name
    )

    if DEBUG:
        print("STDOUT:\n", stdout)
        print("STDERR:\n", stderr)

    # disable the alarm
    signal.alarm(0)

    assert exit_status == 0
    assert len(stdout) != 0

    if DEBUG:
        time.sleep(WAIT_FOR_DLT_RECEIVE)
        dlt.stop_trace()

    # kill the dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.is_running is False

    assert re.search(r"{} : Log message".format(ctx_id), stdout) is None

    if DEBUG:
        app_messages = dlt.get_messages(app_id=app_id)
        random_value = random.randint(0, NUM_MSGS - 1)

        assert (
            utils.check_dlt_messages(
                app_messages, [f"{ctx_id} : Log message {random_value}"]
            )
            is True
        )


def test_sync_order(connect_to_target):
    """
    Test verification for Sync_Order_BT
    """
    # Arrange
    app_name = "Sync_Order_BT"
    cfg_test_name = "Sync_Console_BT"
    delimiter = "#$#$&*@"  # should be same as the one used in Sync_Order_BT.cpp file
    num_msgs = 100
    expected_log = "SyncMessage - Test message i ="

    client, env, test_path, _ = connect_to_target

    # Copy ecu config files for app to target
    cfg_path = utils.copy_app_cfg_to_target(client=client, test_name=cfg_test_name)

    # Act
    # Set environment variables and pass arguments to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    exit_status, stdout, stderr = utils.run_test(
        client, env=env, path=test_path, name=app_name
    )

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
