#!/usr/bin/env python3
# =============================================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================================

import testkit

def test_logcfgadaptor():
    name = "LogCfgAdaptor_CT"
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml", ""]

    exit_status, stdout, stder = testkit.run_tests_app(name, test_path, args, env, connection_details)

    assert exit_status == 0
