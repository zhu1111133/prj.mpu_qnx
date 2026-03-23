# SPDX-License-Identifier: GPL-2.0+

import pytest


@pytest.mark.boardspec('j6x')
@pytest.mark.buildconfigspec('hb_reboot_mode')
def test_reboot_mode(u_boot_console):
    reset_mode_table = [
        ["reboot_mode_test set normal", "get reboot mode:normal"],
        ["reboot_mode_test set recovery", "get reboot mode:recovery"],
        ["reboot_mode_test set bootloader", "get reboot mode:bootloader"],
        ["reboot_mode_test set whole", "get reboot mode:whole"],
        ["reboot_mode_test set osoff", "get reboot mode:osoff"],
        ["reboot_mode_test set wholeoff", "get reboot mode:wholeoff"],
    ]
    for mode in reset_mode_table:
        success_str = mode[1]
        response = u_boot_console.run_command(mode[0])
        assert('success' in response)
        response = u_boot_console.run_command('reboot_mode_test get')
        assert response == success_str
