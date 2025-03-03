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
import logging

def test_pub_interface():
    connection_details = testkit.create_connection_details()
    env, test_path, report_dir = testkit.initialize_test_environment()
    name="Public_Interface_BT"

    ht_state = heap_tracer.start(name, connection_details, test_path, report_dir)
    env.update(heap_tracer.get_env(ht_state))

    exit_status, stdout, _ = testkit.run_tests_app(name=name, path=test_path, args=[], env=env, connection_details=connection_details)

    assert exit_status == 0
    assert len(stdout) != 0
    logging.info(stdout)

    assert re.search(r"\[Hello World!\]", stdout)
    assert re.search(r"\[String\]", stdout)
    assert re.search(r"\[StringView\]", stdout)
    assert re.search(r"\[Test_InstanceSpecifier\]", stdout)
    assert re.search(r"\[Public_Interface_BT.cpp:10 payload\]", stdout)
    assert not re.search(r"Public_Interface_BT.cpp:20", stdout)
    assert re.search(r"\[1 ns\]", stdout)
    assert re.search(r"\[2 us\]", stdout)
    assert re.search(r"\[3 ms\]", stdout)
    assert re.search(r"\[4 cs\]", stdout)
    assert re.search(r"\[4 ds\]", stdout)
    assert re.search(r"\[4 s\]", stdout)
    assert re.search(r"\[4 min\]", stdout)
    assert re.search(r"\[5 h\]", stdout)
    assert re.search(r"\[6.2 d\]", stdout)
    assert re.search(r"\[7.8 weeks\]", stdout)
    assert re.search(r"\[-3.14 mo\]", stdout)
    assert re.search(r"\[138100000000 a\]", stdout)
    assert re.search(r"\[2a'2b'2c'2d\]", stdout)
    assert re.search(r"\[\]", stdout)
    assert re.search(r"\[2a\]", stdout)
    assert re.search(r"([0-9]+([A-Za-z]+[0-9]+)+)", stdout)
    assert not re.search(r"\[spanByte\]", stdout)
    assert not re.search(r"\[emptySpanByte\]", stdout)
    assert not re.search(r"\[oneEleSpanByte\]", stdout)

    env.update(heap_tracer.finish(ht_state))
