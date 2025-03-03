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

import testkit
import heap_tracer

def test_lib_queue_size_large():
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "LibQueueSize_Large_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    # copy ecu config files for Injection_CT to target
    cfg_path = testkit.copy_app_cfg_to_target(connection_details=connection_details, test_name=name)

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    env["ENABLE_INTERNAL_LOG"] = "ON"

    exit_status, stdout, _ = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    env.update(heap_tracer.finish(ht_state))

    assert exit_status == 0
    assert len(stdout) != 0


def test_lib_queue_size_small():
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "LibQueueSize_Small_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    # copy ecu config files for Injection_CT to target
    cfg_path = testkit.copy_app_cfg_to_target(connection_details=connection_details, test_name=name)

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path
    env["ENABLE_INTERNAL_LOG"] = "ON"

    exit_status, stdout, _ = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    env.update(heap_tracer.finish(ht_state))

    assert exit_status == 0
    assert len(stdout) != 0
