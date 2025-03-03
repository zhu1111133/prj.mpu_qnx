# SPDX-License-Identifier: GPL-2.0
# Copyright (c) 2023 zidong.wang@horizon.cc

# Test U-Boot's "fdt" commands.
import pytest


def is_matching_brackets(input_string):
    """Judge {} to be paired to verify that the device tree is complete"""

    stack = []
    opening_brackets = '{'
    closing_brackets = '}'
    for char in input_string:
        if char == opening_brackets:
            stack.append(char)
        elif char == closing_brackets:
            if not stack:
                return False
            else:
                stack.pop()
    return len(stack) == 0


@pytest.mark.buildconfigspec('cmd_fdt')
def test_QT_S02E02C15_00001(u_boot_console):
    """test fdt command."""

    fdt_addr = ""
    response = u_boot_console.run_command('bdinfo')
    lines = response.strip().split("\n")
    for line in lines:
        if "fdt_blob" in line:
            fdt_addr = line.split("=")[-1].strip()
            break
    assert fdt_addr != ""
    response = u_boot_console.run_command('print fdt_addr_r')
    fdt_test_addr = response.split("=")[-1].strip()

    response = u_boot_console.run_command('fdt addr {}'.format(fdt_addr))
    assert response == ''
    response = u_boot_console.run_command('fdt list')
    assert is_matching_brackets(response)

    # test fdt get
    u_boot_console.run_command('fdt get value v / model')
    response = u_boot_console.run_command('print v')
    assert "v=Horizon Robotics" in response

    # test fdt move and copy new fdt to change
    response = u_boot_console.run_command('fdt move {} {}'
                                          .format(fdt_addr, fdt_test_addr))
    assert response == ''
    response = u_boot_console.run_command('fdt addr {}'.format(fdt_test_addr))
    response = u_boot_console.run_command('fdt list')
    assert is_matching_brackets(response)

    # test fdt set
    response = u_boot_console.run_command('fdt set / model fdttest')
    assert response == ''
    response = u_boot_console.run_command('fdt print / model')
    assert response == 'model = "fdttest"'

    # test fdt mknode
    response = u_boot_console.run_command('fdt mknode / fdt_test')
    assert response == ''
    response = u_boot_console.run_command('fdt print /fdt_test')
    assert 'fdt_test' in response

    # test fdt rm
    response = u_boot_console.run_command('fdt rm /fdt_test')
    assert response == ''
    response = u_boot_console.run_command('fdt print /fdt_test')
    assert response == 'libfdt fdt_path_offset() returned FDT_ERR_NOTFOUND'
