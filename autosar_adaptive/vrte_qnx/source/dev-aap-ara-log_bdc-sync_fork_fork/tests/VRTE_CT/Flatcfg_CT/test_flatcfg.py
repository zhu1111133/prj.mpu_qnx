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

def test_flatcfg():
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "Flatcfg_CT"
    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]

    # copy ecu config files for app to target
    cfg_path = testkit.copy_app_cfg_to_target(connection_details, test_name=name)

    # set env variables & pass args to run the test
    env["ECUCFG_ENV_VAR_ROOTFOLDER"] = cfg_path

    exit_status, _, _ = testkit.run_tests_app(name=name, path=test_path, args=args, env=env, connection_details=connection_details)

    assert exit_status == 0
