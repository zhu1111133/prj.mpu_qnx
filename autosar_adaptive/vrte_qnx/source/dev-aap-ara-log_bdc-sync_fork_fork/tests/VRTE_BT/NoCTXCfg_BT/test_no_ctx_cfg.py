#!/usr/bin/env python3
# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# (c) [2024] ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ============================================================================================

import heap_tracer
from pytatoo import DltMessage, DltReader
from pytatoo.dlt.filter import DltFilterAppId
from typing import List
import time
import testkit
import re

WAIT_FOR_DLT_READER = 3

def test_no_ctx_cfg():
    """ NoCTXCfg_BT test verification """
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "NoCTXCfg_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    # cleanup for dlt-daemon pipe
    testkit.exec_cmd_on_target(connection_details=connection_details, cmd=testkit.get_rm_ipc_cmd())

    # copy dlt config file to target
    dlt_cfg_path = testkit.copy_dltd_cfg_to_target(connection_details=connection_details, test_name=name)

    # copy ecu config files for app to target
    cfg_path = testkit.copy_app_cfg_to_target(connection_details=connection_details, test_name=name)

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    env["ENABLE_INTERNAL_LOG"] = "ON"

    exit_status, stdout, stderr = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    assert exit_status == 0
    assert len(stdout) != 0

    assert re.search(r"Configuration is loaded, but channel config is NOT FOUND for CTXID: LTOE, LogMode: File", stderr)
    assert re.search(r"Configuration is loaded, but channel config is NOT FOUND for CTXID: LTOE, LogMode: Remote", stderr)
    assert re.search(r"Configuration is loaded, but channel config is NOT FOUND for CTXID: LTOE, LogMode: Console", stderr)

    env.update(heap_tracer.finish(ht_state))
