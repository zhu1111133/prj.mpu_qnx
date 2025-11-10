# SPDX-License-Identifier: GPL-2.0
# Copyright (c) 2023 zidong.wang@horizon.cc

# Test U-Boot's tee function.
import pytest


@pytest.mark.buildconfigspec('CMD_AUTOSENSE')
def test_autosense_set(u_boot_console):
    """Execute a "autosense" subtest.
    """
    response = u_boot_console.run_command("autosense read 3")
    assert ("bank3" in response)
    # Todo: verify chip id