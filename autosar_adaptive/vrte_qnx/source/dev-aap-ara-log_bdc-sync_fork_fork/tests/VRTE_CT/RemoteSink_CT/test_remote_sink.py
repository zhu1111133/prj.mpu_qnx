#!/usr/bin/env python3
# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# (c) [2020-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ============================================================================================

import re
import testkit

def test_remote_sink():
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()

    name = "RemoteSink_CT"
    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml", ""]

    exit_status, stdout, _ = testkit.run_tests_app(name=name, path=test_path, args=args, env=env, connection_details=connection_details)

    # verifies that all the tests are passed without any errors
    assert exit_status == 0
    assert len(stdout) != 0

    assert len(re.findall(r"File successfully opened", stdout)) == 12
    assert re.search(r"File successfully deleted", stdout)
