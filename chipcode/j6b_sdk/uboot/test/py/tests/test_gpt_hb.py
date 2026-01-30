# SPDX-License-Identifier: GPL-2.0
# Copyright (c) 2023 ming.yu@horizon.cc

# Test GPT manipulation commands.

import pytest


@pytest.mark.buildconfigspec('cmd_gpt')
@pytest.mark.buildconfigspec('cmd_part')
def test_QT_S02E02C22_00001(u_boot_console):
    """Test the gpt read command."""

    output = u_boot_console.run_command('gpt read mmc 0')
    assert 'success!' in output
    output = u_boot_console.run_command('part list mmc 0')
    assert 'boot_a' in output
    assert 'boot_b' in output
    assert 'userdata' in output
    output = u_boot_console.run_command('gpt guid mmc 0')
    assert 'success!' in output

