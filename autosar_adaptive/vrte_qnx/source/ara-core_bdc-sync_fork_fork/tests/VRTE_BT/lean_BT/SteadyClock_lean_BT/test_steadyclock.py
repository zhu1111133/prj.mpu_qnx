#!/usr/bin/env python3
# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# Copyright (c) 2024 by ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of ETAS GmbH and DENSO CORPORATION. Any unauthorized copy,
# use or distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ================================================================================

import testkit
from setup_common import upload_file

def test_steadyclock_lean():
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "SteadyClock_lean_BT"
    env["LD_PRELOAD"] = "/opt/vrte/test/lib/libban_heap.so"
    args = ""
    exit_status, stdout, stderr = testkit.run_tests_app(name, test_path, args, env, connection_details)

    assert exit_status == 0
