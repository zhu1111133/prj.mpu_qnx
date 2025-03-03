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

from funtatoo.fun_test import FunTest


def test_injection(connect_to_target):

    # arrange
    test_config = {
        "name": "Injection_SCT",
        "args": ["localhost", "3490"],
        "timeout": 10,
    }
    injection_test = FunTest(connect_to_target, **test_config)

    # act
    injection_test.run(run_dltd=True)

    # assert
    assert re.search(r"\[Warn log #1\]", injection_test.outlog)
    assert re.search(r"\[Info log #1\]", injection_test.outlog)
    assert re.search(r"\[Warn log #2\]", injection_test.outlog)
    assert not re.search(r"\[Info log #2\]", injection_test.outlog)
