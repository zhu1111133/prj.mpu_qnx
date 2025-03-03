#!/usr/bin/env python3
# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# Copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy,
# use or distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ================================================================================

import testkit

def test_InitDeinitSuccess():

    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "InitDeinit_BT_success"
    args = ["--gtest_output=xml:" + report_dir +"InitDeinit_success_BT_report.xml"]

    exit_status, stdout, stderr = testkit.run_tests_app(name, test_path, args, env, connection_details)

    assert exit_status == 0


def test_InitFailure():

    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "InitDeinit_BT_failure"
    args = ["--gtest_output=xml:" + report_dir + "InitDeinit_failure_BT_report.xml"]

    exit_status, stdout, stderr = testkit.run_tests_app(name, test_path, args, env, connection_details)

    assert exit_status == 0

def test_DeInitFailure():

    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "InitDeinit_BT_deinit_failure"
    args = ["--gtest_output=xml:" + report_dir + "InitDeinit_deinit_failure_BT_report.xml"]

    exit_status, stdout, stderr = testkit.run_tests_app(name, test_path, args, env, connection_details)

    assert exit_status == 0

def test_InitDependency():

    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "InitDeinit_BT_init_dependency"
    args = ["--gtest_output=xml:" + report_dir + "InitDeinit_init_dependency_BT_report.xml"]

    exit_status, stdout, stderr = testkit.run_tests_app(name, test_path, args, env, connection_details)

    assert exit_status == 0

def test_InitDuplicate():

    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "InitDeinit_BT_init_dup"
    args = ["--gtest_output=xml:" + report_dir + "InitDeinit_init_dup_BT_report.xml"]

    exit_status, stdout, stderr = testkit.run_tests_app(name, test_path, args, env, connection_details)

    assert exit_status == 0

def test_InitEmpty():

    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "InitDeinit_BT_empty"
    args = ["--gtest_output=xml:" + report_dir + "InitDeinit_empty_BT_report.xml"]

    exit_status, stdout, stderr = testkit.run_tests_app(name, test_path, args, env, connection_details)

    assert exit_status == 0

def test_InitOrder():

    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "InitDeinit_BT_init_order"
    args = ["--gtest_output=xml:" + report_dir + "InitDeinit_init_order_BT_report.xml"]

    exit_status, stdout, stderr = testkit.run_tests_app(name, test_path, args, env, connection_details)

    assert exit_status == 0
