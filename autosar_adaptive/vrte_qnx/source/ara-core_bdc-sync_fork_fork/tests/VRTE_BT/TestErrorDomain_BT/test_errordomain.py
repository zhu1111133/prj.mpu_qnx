#!/usr/bin/env python3
# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy,
# use or distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ================================================================================

import re
import testkit

def assertions(stdout):
    assert len(stdout) != 0
    assert re.search(r"Name: Test", stdout)
    assert re.search(r"Message: Example error", stdout)
    assert re.search(r"SupportData: 0", stdout)
    assert re.search(r"Value: 999", stdout)
    assert re.search(r"Size of TestErrorDomain Identifier: 64 bits", stdout)
    assert re.search(r"Class TestErrorDomain is of literal type\? true", stdout)
    assert re.search(r"Exception message: Example error", stdout)

def test_errordomain():

    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "TestErrorDomain_BT"
    args = ""

    exit_status, stdout, stderr = testkit.run_tests_app(name, test_path, args, env, connection_details)

    assert exit_status == 0
    assertions(stdout)
