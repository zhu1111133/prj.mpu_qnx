#!/usr/bin/env python3
#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2024] ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

import testkit

def test_future_promise():
    name = "Future_Promise_CT"
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    args = ""

    exit_status, stdout, stder = testkit.run_tests_app(name, test_path, args, env, connection_details)
    assert exit_status == 0

def test_future_promise_memory_consumption():
    name = "Future_Promise_Memory_Consumption_CT"
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    env["LD_PRELOAD"] = "/opt/vrte/test/lib/libban_heap.so"
    args = ""

    exit_status, stdout, stder = testkit.run_tests_app(name, test_path, args, env, connection_details)
    assert exit_status == 0

def test_future_promise_memory_requirement():
    name = "Future_Promise_Memory_Requirement_CT"
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml", ""]

    exit_status, stdout, stder = testkit.run_tests_app(name, test_path, args, env, connection_details)
    assert exit_status == 0
