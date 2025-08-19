#!/usr/bin/env python3
# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

from funtatoo import utils


def test_future(connect_to_target):

    name = "Future_SCT"
    client, env, path, report_dir = connect_to_target

    args = ["--gtest_output=xml:" + report_dir + name + "_report.xml", ""]
    exit_status, _, _ = utils.run_test(client, env=env, path=path, name=name, args=args)

    assert exit_status == 0
