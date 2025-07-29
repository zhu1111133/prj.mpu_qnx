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
import heap_tracer
import testkit

def test_logging_with_default_config():
    """ LoggingWithDefaultConfig_BT test verification """
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()

    name = "LoggingWithDefaultConfig_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    # unset env path variable to flatcfg config file if already exists
    env.pop("ECUCFG_ENV_VAR_ROOTFOLDER", None)
    testkit.exec_cmd_on_target(connection_details, "unset ECUCFG_ENV_VAR_ROOTFOLDER")
    testkit.exec_cmd_on_target(connection_details, "rm -rf /tmp/*bin")

    exit_status, stdout, _ = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    assert exit_status == 0
    assert len(stdout) != 0

    assert re.search(r"Ctx1 Default Logging with Verbose level", stdout)
    assert re.search(r"Ctx1 Default Logging with Debug level", stdout)
    assert re.search(r"Ctx1 Default Logging with Info level", stdout)
    assert re.search(r"Ctx1 Default Logging with Warn level", stdout)
    assert re.search(r"Ctx1 Default Logging with Error level", stdout)
    assert re.search(r"Ctx1 Default Logging with Fatal level", stdout)

    assert not re.search(r"Ctx2 Default Logging with Verbose level", stdout)
    assert not re.search(r"Ctx2 Default Logging with Debug level", stdout)
    assert not re.search(r"Ctx2 Default Logging with Info level", stdout)
    assert re.search(r"Ctx2 Default Logging with Warn level", stdout)
    assert re.search(r"Ctx2 Default Logging with Error level", stdout)
    assert re.search(r"Ctx2 Default Logging with Fatal level", stdout)

    env.update(heap_tracer.finish(ht_state))  
