#!/usr/bin/env python3
from funtatoo import utils


def test_initdeinit(connect_to_target):

    name="TestErrorDomain_BT"
    client, env, path, report_dir = connect_to_target

    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml",""]
    exit_status, stdout, _ = utils.run_test(client ,env=env, path=path, name=name, args=args)

    assert exit_status == 0
    assert len(stdout) != 0
