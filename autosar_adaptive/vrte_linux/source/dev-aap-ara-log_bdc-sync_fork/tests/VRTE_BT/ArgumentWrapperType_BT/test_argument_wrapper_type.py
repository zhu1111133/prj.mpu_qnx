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


def test_argument_wrapper_type(connect_to_target):

    name = "ArgumentWrapperType_BT"
    client, env, path, report_dir = connect_to_target

    args = [f"--gtest_output=xml:{report_dir}{name}_report.xml", ""]

    exit_status, stdout, _ = utils.run_test(
        client, env=env, args=args, path=path, name=name
    )

    assert exit_status == 0
    assert len(stdout) != 0

    assert re.search(r"\[boolean:0\]", stdout)
    assert re.search(r"\[1\]", stdout)
    assert re.search(r"\[stringview:StringView\]", stdout)
    assert re.search(r"\[StringView\]", stdout)
    assert re.search(r"\[const char\*:This data is used for testing\]", stdout)
    assert re.search(r"\[span<byte>:2a'2b'2c'2d\]", stdout)
    assert re.search(r"\[2a'2b'2c'2d\]", stdout)
    assert re.search(r"\[ui8:127:units\]", stdout)
    assert re.search(r"\[ui16:32767:units\]", stdout)
    assert re.search(r"\[ui32:2147483647:units\]", stdout)
    assert re.search(r"\[ui64:9223372036854775807:units\]", stdout)
    assert re.search(r"\[i8:-127:units\]", stdout)
    assert re.search(r"\[i16:-32767:units\]", stdout)
    assert re.search(r"\[i32:-2147483647:units\]", stdout)
    assert re.search(r"\[i64:-9223372036854775807:units\]", stdout)
    assert re.search(r"\[float:12.7124:units\]", stdout)
    assert re.search(r"\[double:1.27891e\+07:units\]", stdout)
    assert re.search(r"\[ui8:127\]", stdout)
    assert re.search(r"\[127\]", stdout)
    assert re.search(r"\[i8:-127\]", stdout)
    assert re.search(r"\[-127\]", stdout)
    assert re.search(r"\[float:12.7124\]", stdout)
    assert re.search(r"\[12.7124\]", stdout)
    assert re.search(r"\[double:1.27891e\+07\]", stdout)
    assert re.search(r"\[double:1.27891e\+07\]", stdout)
    assert re.search(r"\[Area:17:m\/s\]", stdout)
    assert re.search(r"\[Amount:17091\]", stdout)
    assert re.search(r"\[19\]", stdout)
    assert re.search(r"\[Area:17:m/s\]", stdout)
