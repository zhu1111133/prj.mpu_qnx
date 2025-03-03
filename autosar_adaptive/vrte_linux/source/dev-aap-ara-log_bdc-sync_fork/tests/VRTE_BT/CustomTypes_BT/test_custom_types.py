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


def test_custom_types(connect_to_target):

    client, env, path, _ = connect_to_target
    exit_status, stdout, _ = utils.run_test(
        client, env=env, path=path, name="CustomTypes_BT"
    )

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
