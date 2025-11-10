# SPDX-License-Identifier: GPL-2.0+

import pytest


@pytest.mark.boardspec('j6x')
@pytest.mark.buildconfigspec('hb_power_test')
def test_power(u_boot_console):
    reset_mode_table = [
        ["power_test power"],
        ["power_test clock"],
        ["power_test reset"],
    ]
    for mode in reset_mode_table:
        response = u_boot_console.run_command(mode[0])
        assert('success' in response)
