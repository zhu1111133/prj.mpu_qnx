# SPDX-License-Identifier: GPL-2.0
# Copyright (c) 2015 Stephen Warren
# Copyright (c) 2016, NVIDIA CORPORATION. All rights reserved.

def test_bootm_i_z(u_boot_console):
    """Test that the "help" command can be executed."""

    response = u_boot_console.run_command('help bootm')
    assert("bootm - boot application image from memory" in response)
    response = u_boot_console.run_command('help booti')
    assert("booti - boot Linux kernel 'Image' format from memory" in response)
    response = u_boot_console.run_command('help bootz')
    assert("bootz - boot Linux zImage image from memory" in response)   