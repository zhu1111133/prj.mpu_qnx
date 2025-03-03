# SPDX-License-Identifier: GPL-2.0
# Copyright (c) 2023 zidong.wang@horizon.cc

# Test U-Boot's "memdump" commands.
import pytest
import re

dev = 0
partition = "userdata"


@pytest.mark.buildconfigspec('memdump')
@pytest.mark.buildconfigspec('cmd_memdump')
def test_memdump_flash(u_boot_console):
    response = u_boot_console.run_command(
        'memdump init mmc {} {}'.format(dev, partition))
    assert response == ''
    response = u_boot_console.run_command('setenv memdump_test 1')
    response = u_boot_console.run_command('echo $memdump_test')
    assert response == '1'
    response = u_boot_console.run_command('memdump dumpall')
    u_boot_console.run_command('setenv memdump_test 0')
    assert("memdump failed!" not in response)


@pytest.mark.buildconfigspec('memdump')
@pytest.mark.buildconfigspec('cmd_memdump')
def test_memdump_userdata(u_boot_console):
    response = u_boot_console.run_command('setenv memdump_test 1')
    response = u_boot_console.run_command('echo $memdump_test')
    assert response == '1'
    response = u_boot_console.run_command('memdump userdata')
    u_boot_console.run_command('setenv memdump_test 0')
    # assert("Fail to write ramdump to userdata" not in response)
    # assert("bytes written in" in response)
    dumpfile = r'dumpfile\s+=\s+([\w\.]+),\s+from memory\s(0x[0-9A-Fa-f]+),\s'
    dumpfile += r'length=(\d+)'
    dumpfile_match = re.search(dumpfile, response)
    if dumpfile_match:
        file_name = dumpfile_match.group(1)
        memory_addr = dumpfile_match.group(2)
        memory_size = hex(int(dumpfile_match.group(3)))
    else:
        raise ValueError("dumpfile match failture")

    # Get the userdata part number
    response = u_boot_console.run_command(
        "part number mmc {} userdata userdata_part".format(dev))
    response = u_boot_console.run_command("echo $userdata_part")
    part = response.strip()[2:]

    # Compare file sizes
    response = u_boot_console.run_command("ext4size mmc {}:{} {}"
                                          .format(dev, part, file_name))
    response = u_boot_console.run_command("echo $filesize")
    assert memory_size[2:] == response

    # Get the dump address md5
    response = u_boot_console.run_command(
        "md5sum {} {}".format(memory_addr, memory_size))
    expected_md5 = response.split("==>")[1].strip()

    # Compare dump files md5
    response = u_boot_console.run_command(
        "ext4load mmc {}:{} $kernel_addr_r {}".format(dev, part, file_name))
    assert("Failed to load" not in response)
    response = u_boot_console.run_command(
        "md5sum -v $kernel_addr_r {} {}".format(memory_size, expected_md5))
    assert("** ERROR **" not in response)
