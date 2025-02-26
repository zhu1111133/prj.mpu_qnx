#!/usr/bin/env python3
# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# (c) [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ============================================================================================

import re
import fun_test
import testkit

def test_injection():
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()

    # Arrange
    test_config = {
        "name": "Injection_CT",
        "args": ["localhost", "3490"]
    }
    env["WAIT_TIME"] = 5 # 5 = 5 mins. This is for checking FIFO
    env["TEST_CTRL_FIFO_PATH"] = "/tmp/dlt"
    injection_test = fun_test.FunTest(connection_details, env, test_path, report_dir, timeout_no_assertion=300, **test_config)

    # Act: retry if ssh connection has issue
    for x in range(4):
        injection_test.run(run_dltd=True, debug=True)
        if (injection_test.outlog):
            break

    # Assert
    assert re.search(r"\[Warn log #1\]", injection_test.outlog)
    assert re.search(r"\[Info log #1\]", injection_test.outlog)
    assert re.search(r"\[Warn log #2\]", injection_test.outlog)
    assert not re.search(r"\[Info log #2\]", injection_test.outlog)
