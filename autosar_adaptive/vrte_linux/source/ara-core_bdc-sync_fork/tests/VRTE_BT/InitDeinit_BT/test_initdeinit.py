#!/usr/bin/env python3
from funtatoo.utils import run_test


def test_InitDeinitSuccess(connect_to_target):
    client, env, path, report_dir = connect_to_target

    name = "InitDeinit_BT_success"
    args = ["--gtest_output=xml:" + report_dir +"InitDeinit_success_BT_report.xml"]

    exit_status, _, _ = run_test(client,
                                 env=env,
                                 path=path,
                                 name=name,
                                 args=args)
    assert exit_status == 0


def test_InitFailure(connect_to_target):
    client, env, path, report_dir = connect_to_target

    name = "InitDeinit_BT_failure"
    args = ["--gtest_output=xml:" + report_dir + "InitDeinit_failure_BT_report.xml"]

    exit_status, _, _ = run_test(client,
                                 env=env,
                                 path=path,
                                 name=name,
                                 args=args)
    assert exit_status == 0

def test_DeInitFailure(connect_to_target):
    client, env, path, report_dir = connect_to_target

    name = "InitDeinit_BT_deinit_failure"
    args = ["--gtest_output=xml:" + report_dir + "InitDeinit_deinit_failure_BT_report.xml"]

    exit_status, _, _ = run_test(client,
                                 env=env,
                                 path=path,
                                 name=name,
                                 args=args)
    assert exit_status == 0

def test_InitDependency(connect_to_target):
    client, env, path, report_dir = connect_to_target

    name = "InitDeinit_BT_init_dependency"
    args = ["--gtest_output=xml:" + report_dir + "InitDeinit_init_dependency_BT_report.xml"]

    exit_status, _, _ = run_test(client,
                                 env=env,
                                 path=path,
                                 name=name,
                                 args=args)
    assert exit_status == 0
