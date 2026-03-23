# SPDX-License-Identifier: GPL-2.0+

import pytest


@pytest.mark.boardspec('j6x')
@pytest.mark.buildconfigspec('hb_reboot_reason')
def test_reboot_reason(u_boot_console):
    reset_reason_table = [
        ["reboot_reason_test set 0", "get reboot reason:0xdead0001"],
        ["reboot_reason_test set 1", "get reboot reason:0xdead0002"],
    ]
    for reason in reset_reason_table:

        success_str = reason[1]
        response = u_boot_console.run_command(reason[0])
        assert('success' in response)
        response = u_boot_console.run_command('reboot_reason_test get')
        assert response == success_str
