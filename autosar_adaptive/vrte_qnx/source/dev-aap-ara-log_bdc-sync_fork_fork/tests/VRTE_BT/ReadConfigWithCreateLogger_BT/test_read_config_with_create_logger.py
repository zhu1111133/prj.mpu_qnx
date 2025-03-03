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

import re
import time
import heap_tracer
from dlt_daemon import DltDaemon
from pytatoo import DltMessage, DltReader
from pytatoo.dlt.filter import DltFilterAppId
from typing import List
import testkit

WAIT_FOR_DLT_READER = 3
DEBUG = False

def test_read_config_with_create_logger():
    """ReadConfigWithCreateLogger_BT test verification"""
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    # arrange
    name = "ReadConfigWithCreateLogger_BT"
    app_id = "RCCL"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    excluded_msgs = [
        "CTBI: verbose message before initialize",
    ]

    included_msgs = [
        "CTBI: debug message before initialize",
        "CTBI: fatal message before initialize",
        "CTBI: info message after initialize",
        "CTBI: warn message after initialize",
        "CTAI: warn message after initialize",
    ]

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

    my_dlt_reader = DltReader()
    my_dlt_reader.connect()

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path

    exit_status, stdout, stderr = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    assert exit_status == 0
    assert len(stdout) != 0

    time.sleep(WAIT_FOR_DLT_READER)
    my_dlt_reader.shutdown()

    # kill the dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.dlt_daemon.is_running() is False

    if DEBUG:
        print("STDOUT:\n", stdout)
        print("STDERR:\n", stderr)

    for msg in excluded_msgs:
        assert re.search(msg, stdout) is None

    for msg in included_msgs:
        assert re.search(msg, stdout) is not None

    app_messages: List[DltMessage] = my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id=app_id)])

    assert testkit.check_dlt_included_messages(app_messages, included_msgs, DEBUG) is True
    assert testkit.check_dlt_excluded_messages(app_messages, excluded_msgs, DEBUG) is True

    env.update(heap_tracer.finish(ht_state))