# SPDX-License-Identifier: GPL-2.0
# Copyright 2022 Horizon LLC
# Written by Zhaohui Shi <zhaohui.shi@horizon.ai>

import pytest


@pytest.mark.buildconfigspec('cmd_reset_reason_test')
def test_reset_reason_set(u_boot_console):
    """Execute a "reset_reason" subtest.
    """
    reset_reason_table = [
        ["reboot_reason_test get",
            "get timestamp"],
        ["reboot_reason_test set 0",
            "set reboot reason 0 success"],
        ["reboot_reason_test set 1",
            "set reboot reason 1 success"],
    ]
    for reason in reset_reason_table:

        success_str = reason[1]
        response = u_boot_console.run_command(reason[0])
        assert response == success_str
        try:
            cons = u_boot_console
            cons.restart_uboot()
            response = u_boot_console.run_command('reset_reason_test info')
            assert response == success_str
        finally:
            # Restart afterward  test is run next.
            u_boot_console.restart_uboot()
