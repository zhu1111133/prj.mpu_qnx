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
import re
import time
import heap_tracer
from dlt_daemon import DltDaemon
from pytatoo import DltMessage, DltReader
import globals as cfg
from pytatoo.dlt.filter import DltFilterAppId
from typing import List
import testkit

WAIT_FOR_DLT_READER = 3
DEBUG = True

def verify_console_logs(console_output):
    """ Verify logs for console sink where loglevel is kInfo"""

    assert not re.search(r"Ctx1 Logging with Verbose level", console_output)
    assert not re.search(r"Ctx1 Logging with Debug level", console_output)
    assert re.search(r"Ctx1 Logging with Info level", console_output)
    assert re.search(r"Ctx1 Logging with Warn level", console_output)
    assert re.search(r"Ctx1 Logging with Error level", console_output)
    assert re.search(r"Ctx1 Logging with Fatal level", console_output)

    assert not re.search(r"Ctx2 Logging with Verbose level", console_output)
    assert not re.search(r"Ctx2 Logging with Debug level", console_output)
    assert not re.search(r"Ctx2 Logging with Info level", console_output)
    assert not re.search(r"Ctx2 Logging with Warn level", console_output)
    assert re.search(r"Ctx2 Logging with Error level", console_output)
    assert re.search(r"Ctx2 Logging with Fatal level", console_output)

def verify_remote_logs(remote_output):
    """ Verify logs for remote sink where loglevel is kError"""

    assert (
        testkit.check_dlt_included_messages(
            remote_output,
            [
                "Ctx1 Logging with Error level",
                "Ctx1 Logging with Fatal level",
                "Ctx2 Logging with Info level",
                "Ctx2 Logging with Warn level",
                "Ctx2 Logging with Error level",
                "Ctx2 Logging with Fatal level",
            ],
            DEBUG,
        )
        is True
    )

    assert (
        testkit.check_dlt_excluded_messages(
            remote_output,
            [
                "Ctx1 Logging with Verbose level",
                "Ctx1 Logging with Debug level",
                "Ctx1 Logging with Info level",
                "Ctx1 Logging with Warn level",
                "Ctx2 Logging with Verbose level",
                "Ctx2 Logging with Debug level",
            ],
            DEBUG,
        )
        is True
    )
def test_logging_with_multiple_sinks():
    """ LoggingWithMultipleSinks_BT test verification """
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "LoggingWithMultipleSinks_BT"
    use_custom_dlt_conf = True
    debug = True

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    # cleanup for dlt-daemon pipe
    testkit.exec_cmd_on_target(connection_details=connection_details, cmd=testkit.get_rm_ipc_cmd())

    # copy dlt config file to target
    dlt_cfg_path = testkit.copy_dltd_cfg_to_target(connection_details=connection_details, test_name=name)

    # copy ecu config files for app to target
    cfg_path = testkit.copy_app_cfg_to_target(connection_details=connection_details, test_name=name)

    if use_custom_dlt_conf:
        cwd = str(testkit.get_current_src_path())
        dlt_etc_dir = "/opt/vrte/dev-aap-dlt/etc"

        testkit.exec_cmd_on_target(connection_details, "chmod 755 /opt/vrte/dev-aap-dlt/etc/*")

    # start dlt daemon process on the target
    dlt_daemon = DltDaemon(connection_details, cfg_file_path=dlt_cfg_path)
    dlt_daemon.start()
    assert dlt_daemon.dlt_daemon.is_running() is True

    my_dlt_reader = DltReader()
    my_dlt_reader.connect()

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    exit_status, console_output, _ = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    if DEBUG:
        print("CONSOLE LOG OUTPUT :\n", console_output)

    assert exit_status == 0
    assert len(console_output) != 0

    time.sleep(WAIT_FOR_DLT_READER)
    my_dlt_reader.shutdown()

    # kill the dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.dlt_daemon.is_running() is False

    if debug:
        dltd_log_dir = str(cfg.test_dir_name) + f"/{name}"
        if not os.path.exists(dltd_log_dir):
            os.mkdir(dltd_log_dir)
        dlt_daemon.get_logs(dltd_log_dir)

        print("rb-dltd.log:")
        with open(f"{dltd_log_dir}/rb-dltd.log", 'r') as file:
            for line in file:
                print(line)

        print("rb-dltd-err.log:")
        with open(f"{dltd_log_dir}/rb-dltd-err.log", 'r') as file:
            for line in file:
                print(line)

    remote_output: List[DltMessage] = my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id='LWMS')])

    if DEBUG:
        print("REMOTE LOG OUTPUT:\n", remote_output)

    verify_console_logs(console_output)
    verify_remote_logs(remote_output)

    env.update(heap_tracer.finish(ht_state))  
