#!/usr/bin/env python3
from funtatoo import utils
import re


def test_errordomain(connect_to_target):

    name="TestErrorDomain_BT"
    client, env, path, report_dir = connect_to_target

    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml",""]
    exit_status, stdout, _ = utils.run_test(client ,env=env, path=path, name=name, args=args)

    assert exit_status == 0
    assert len(stdout) != 0
    assert re.search(r"Name: Test", stdout)
    assert re.search(r"Message: Example error", stdout)
    assert re.search(r"SupportData: 0", stdout)
    assert re.search(r"Value: 999", stdout)
    assert re.search(r"Size of TestErrorDomain Identifier: 64 bits", stdout)
    assert re.search(r"Class TestErrorDomain is of literal type\? true", stdout)
    assert re.search(r"Exception message: Example error", stdout)
