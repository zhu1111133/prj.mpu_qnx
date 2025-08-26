#!/usr/bin/env python3
from funtatoo import utils


def test_AbortOperation(connect_to_target):

    name="AbortOperation_BT"
    client, env, path, report_dir = connect_to_target

    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml",""]
    exit_status, _, _ = utils.run_test(client ,env=env, path=path, name=name, args=args)

    assert exit_status == 0


def test_AbortOperationMultiThread(connect_to_target):

    name="AbortOperationMultiThread_BT"
    client, env, path, report_dir = connect_to_target

    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml",""]
    exit_status, _, _ = utils.run_test(client ,env=env, path=path, name=name, args=args)

    assert exit_status == 0


def test_AbortOperationWithoutHandler(connect_to_target):

    name="AbortOperationWithoutHandler_BT"
    client, env, path, report_dir = connect_to_target

    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml",""]
    exit_status, _, _ = utils.run_test(client ,env=env, path=path, name=name, args=args)

    assert exit_status == 0



def test_AbortSignalIsRaised(connect_to_target):

    name="AbortSignalIsRaised_BT"
    client, env, path, report_dir = connect_to_target

    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml",""]
    exit_status, _, _ = utils.run_test(client ,env=env, path=path, name=name, args=args)

    assert exit_status == 0
