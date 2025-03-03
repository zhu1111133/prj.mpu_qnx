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

def test_custom_types():
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name="CustomTypes_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    exit_status, stdout, _ = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    assert exit_status == 0
    assert len(stdout) != 0

    assert re.search(
        r"\[Representation of 8 bit hexadecimal value \( 127 \): 0x7f\]", stdout
    )
    assert re.search(
        r"\[Representation of 16 bit hexadecimal value \( 14 \): 0x000e\]", stdout
    )
    assert re.search(
        r"\[Representation of 32 bit hexadecimal value \( 10 \): 0x0000000a\]", stdout
    )
    assert re.search(
        r"\[Representation of 64 bit hexadecimal value \( 9223372036854775807 \): 0x7fffffffffffffff\]",
        stdout,
    )
    assert re.search(
        r"\[Representation of 8 bit binary value \( 127 \): 0b0111 1111\]", stdout
    )
    assert re.search(
        r"\[Representation of 16 bit binary value \( 14 \): 0b0000 0000 0000 1110\]",
        stdout,
    )
    assert re.search(
        r"\[Representation of 32 bit binary value \( 10 \): 0b0000 0000 0000 0000 0b0000 0000 0000 1010\]",
        stdout,
    )
    assert re.search(
        r"\[Representation of 64 bit binary value \( 9223372036854775807 \): 0b0111 1111 1111 1111 0b1111 1111 1111 1111 0b1111 1111 1111 1111 0b1111 1111 1111 1111\]",
        stdout,
    )

    env.update(heap_tracer.finish(ht_state))  
