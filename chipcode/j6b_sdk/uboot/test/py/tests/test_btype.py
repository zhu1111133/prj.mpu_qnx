# SPDX-License-Identifier: GPL-2.0
# Copyright (c) 2023 ming.yu@horizon.cc

# Test btype info manipulation commands.
# Test set boardinfo to dtb for kernel
import pytest

teststr_list = ["bootdevice_name",
                "soc_uid",
                "ddr_type",
                "ddr_vender",
                "chip_id",
                "adc_boardid"]
kernel_boardinfo_dir = "/proc/device-tree/soc/boardinfo/"


@pytest.mark.buildconfigspec('cmd_btype')
def test_board_type_info(u_boot_console):
    """Test the btype info command."""

    output = u_boot_console.run_command('btype info')
    for teststr in teststr_list:
        assert teststr in output

    lines = output.strip().split('\n')
    variables = {}
    for line in lines:
        if ": " not in line:
            continue
        variable, value = line.replace('\r', '').split(': ')
        if value != "" :
            variables[variable] = value

    u_boot_console.p.timeout = 60000
    u_boot_console.run_command("boot")
    for teststr in teststr_list:
        output = u_boot_console.run_command("cat " +
                                            kernel_boardinfo_dir + teststr)
        assert variables[teststr] in output
    u_boot_console.restart_uboot()


@pytest.mark.buildconfigspec('cmd_btype')
def test_QT_S02E02C18_00006(u_boot_console):

    test_board_type_info(u_boot_console)