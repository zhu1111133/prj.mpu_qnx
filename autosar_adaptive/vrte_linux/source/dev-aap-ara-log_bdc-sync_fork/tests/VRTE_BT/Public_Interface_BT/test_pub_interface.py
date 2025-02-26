#!/usr/bin/env python3
# ============================================================================
# C O P Y R I G H T
# ----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ============================================================================

import re

from funtatoo import utils


def test_pub_interface(connect_to_target):

    client, env, path, _ = connect_to_target
    exit_status, stdout, _ = utils.run_test(
        client, env=env, path=path, name="Public_Interface_BT"
    )

    assert exit_status == 0
    assert len(stdout) != 0

    assert re.search(r"\[Hello World!\]", stdout)
    assert re.search(r"\[String\]", stdout)
    assert re.search(r"\[StringView\]", stdout)
    assert re.search(r"\[Test_InstanceSpecifier\]", stdout)
    assert re.search(r"\[Public_Interface_BT.cpp:10 payload\]", stdout)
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
    assert not re.search(r"\[spanByte\]", stdout)
    assert not re.search(r"\[emptySpanByte\]", stdout)
    assert not re.search(r"\[oneEleSpanByte\]", stdout)
