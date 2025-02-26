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
import time
import heap_tracer
from dlt_daemon import DltDaemon
from pytatoo import  DltMessage, DltReader
from pytatoo.dlt.filter import DltFilterAppId
from typing import List
import testkit

WAIT_FOR_DLT_READER = 3
DEBUG = True

def verify_console_logs(stdout):
    """ Verify logs for console sink where loglevel is kInfo"""

    assert not re.search(r"Ctx1 LoggingWithoutDltContext with Verbose level", stdout)
    assert not re.search(r"Ctx1 LoggingWithoutDltContext with Debug level", stdout)
    assert re.search(r"Ctx1 LoggingWithoutDltContext with Info level", stdout)
    assert re.search(r"Ctx1 LoggingWithoutDltContext with Warn level", stdout)
    assert re.search(r"Ctx1 LoggingWithoutDltContext with Error level", stdout)
    assert re.search(r"Ctx1 LoggingWithoutDltContext with Fatal level", stdout)

    assert not re.search(r"Ctx2 LoggingWithoutDltContext with Verbose level", stdout)
    assert not re.search(r"Ctx2 LoggingWithoutDltContext with Debug level", stdout)
    assert re.search(r"Ctx2 LoggingWithoutDltContext with Info level", stdout)
    assert re.search(r"Ctx2 LoggingWithoutDltContext with Warn level", stdout)
    assert re.search(r"Ctx2 LoggingWithoutDltContext with Error level", stdout)
    assert re.search(r"Ctx2 LoggingWithoutDltContext with Fatal level", stdout)


def verify_remote_logs(remote_output):
    """ Verify logs for remote sink where loglevel is kError"""

    assert (
        testkit.check_dlt_included_messages(
            remote_output,
            ["Ctx2 LoggingWithoutDltContext with Error level", "Ctx2 LoggingWithoutDltContext with Fatal level", "Ctx1 LoggingWithoutDltContext with Error level", "Ctx1 LoggingWithoutDltContext with Fatal level"],
            DEBUG,
        )
        is True
    )

    assert (
        testkit.check_dlt_excluded_messages(
            remote_output,
            [
                "Ctx1 LoggingWithoutDltContext with Verbose level",
                "Ctx1 LoggingWithoutDltContext with Debug level",
                "Ctx1 LoggingWithoutDltContext with Info level",
                "Ctx1 LoggingWithoutDltContext with Warn level",
                "Ctx2 LoggingWithoutDltContext with Verbose level",
                "Ctx2 LoggingWithoutDltContext with Debug level",
                "Ctx2 LoggingWithoutDltContext with Info level",
                "Ctx2 LoggingWithoutDltContext with Warn level",
            ],
            DEBUG,
        )
        is True
    )


def test_logging_without_dltcontext():
    """ LoggingWithoutDltContext_BT test verification """
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "LoggingWithoutDltContext_BT"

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

    my_dlt_reader = DltReader()
    my_dlt_reader.connect()

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    exit_status, stdout, _ = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    if DEBUG:
        print("CONSOLE OUTPUT:\n", stdout)

    assert exit_status == 0
    assert len(stdout) != 0

    time.sleep(WAIT_FOR_DLT_READER)
    my_dlt_reader.shutdown()

    # kill the dlt daemon process
    dlt_daemon.kill()
    assert dlt_daemon.dlt_daemon.is_running() is False

    app_messages: List[DltMessage] = my_dlt_reader.get_list_filtered(filters=[DltFilterAppId(filters_app_id='LWDC')])

    verify_console_logs(stdout)
    verify_remote_logs(app_messages)

    env.update(heap_tracer.finish(ht_state))  

