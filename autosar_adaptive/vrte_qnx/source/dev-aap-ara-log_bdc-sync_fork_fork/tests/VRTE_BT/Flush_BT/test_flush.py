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
import heap_tracer
import testkit

def test_flush():
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name = "Flush_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    if "ECUCFG_ENV_VAR_ROOTFOLDER" in env:
        del env["ECUCFG_ENV_VAR_ROOTFOLDER"]

    if "ENABLE_INTERNAL_LOG" in env:
        del env["ENABLE_INTERNAL_LOG"]

    exit_status, stdout, _ = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    assert exit_status == 0
    assert len(stdout) != 0

    assert (
        re.search(
            r"FLSH log warn V 4 \[Flush_BT: This is a single message with value: 248\]",
            stdout,
        )
        is not None
    )
    assert (
        re.search(
            r"FLSH log warn V 3 \[Flush_BT: This is a new message after Flush and before LogStream object went out of scope\]",
            stdout,
        )
        is not None
    )

    env.update(heap_tracer.finish(ht_state))
