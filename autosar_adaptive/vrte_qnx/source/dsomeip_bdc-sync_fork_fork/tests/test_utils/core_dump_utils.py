# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =====================================================================================

import subprocess
import os
import logging
from pathlib import Path

from pytatoo.target.connection_details import ConnectionDetails
from typing import NamedTuple

SSH_IGNORE_KEY='-o StrictHostKeyChecking=no -o UserKnownHostsFile=/dev/null'
CORE_DUMPS_PATH="/opt/vrte/core_dumps"

logger = logging.getLogger(__name__)


def find_dependent_lib_paths(test_type: str):
    lib_paths = set()
    if test_type == "Binary":
        root_lib_path = "_bt_tools"
    elif test_type == "Unit":
        root_lib_path = "../_ut_tools"
    for root, _, files in os.walk(root_lib_path):
        for file in files:
            if file.find(".so") != -1:
                lib_paths.add(root)
    if test_type == "Unit":
        lib_paths.add("../_build/lib")
    return lib_paths


def download_core_dumps(reports_dir, connection_details: ConnectionDetails, test_type: str):
    dump_dir = Path(reports_dir) / 'core_dumps'
    dump_dir.mkdir(parents=True, exist_ok=True)

    username = connection_details.username
    remote_host = connection_details.hostname
    port = connection_details.port
    password = connection_details.password
    remote_file_path = CORE_DUMPS_PATH + '/*'
    try:
        command = f'sshpass -p {password} scp -r -q {SSH_IGNORE_KEY} -P {port} {username}@{remote_host}:{remote_file_path} {dump_dir}'
        os.system(command)
    except Exception as e:
        logger.warning(f"Failed to download core dumps. =>{str(e)}")
    print_core_dumps(dump_dir, test_type)


def process_core_dump(debugger: str, executable: str, dump_file: str, sys_root: str, test_type: str):
    lib_paths = ':'.join(find_dependent_lib_paths(test_type))
    if executable is not None:
        gdb_cmd = f"{debugger} {executable} {dump_file} -q -iex 'set auto-load off' -iex 'set sysroot {sys_root}' -iex 'set solib-search-path {lib_paths}' -ex 'bt full' -ex 'q'"
        if test_type == "Binary":
            gdb_cmd = gdb_cmd.replace("_bt_tools/com-someip/lib", "_bin/lib")
        logger.info("Getting core dump information: %s", gdb_cmd)
        out = os.popen(gdb_cmd).read()
        logger.info(out)
        with open(f'{dump_file}.txt', 'w') as f:
            f.write(out)
    else:
        logger.warning(f"Could not find executable for: {dump_file}")


def print_core_dumps(dump_dir, test_type: str):
    sys_root = os.getenv('OECORE_TARGET_SYSROOT')
    if sys_root:
        os_name = 'Linux'
    else:
        sys_root = os.getenv('QNX_TARGET')
        if sys_root:
            os_name = 'QNX'
    if os_name == 'Linux':
        if os.path.exists(dump_dir):
            for filename in os.listdir(dump_dir):
                if not str(filename).endswith('.core'):
                    continue
                dump_file = os.path.join(dump_dir, filename)
                if os.path.isfile(dump_file):
                    logger.warning(f" >>>>>>>>>>>>>>>>>>>> {dump_file} <<<<<<<<<<<<<<<<<<<< ")
                    executable = get_executable_name_linux(dump_file, test_type)
                    process_core_dump("x86_64-boschdenso-linux-gdb", executable, dump_file, sys_root, test_type)
    elif os_name == 'QNX':
        sys_root = os.getenv('QNX_TARGET')
        if os.path.exists(dump_dir):
            for filename in os.listdir(dump_dir):
                if not str(filename).endswith('.core'):
                    continue
                dump_file = os.path.join(dump_dir, filename)
                if os.path.isfile(dump_file):
                    logger.warning(f" >>>>>>>>>>>>>>>>>>>> {dump_file} <<<<<<<<<<<<<<<<<<<< ")
                    executable = get_executable_name_qnx(dump_file, test_type)
                    process_core_dump("ntox86_64-gdb", executable, dump_file, sys_root, test_type)
    else:
        logger.error("Unknown OS!")


def get_executable_name_qnx(coredump_file_name: str, test_type: str):
    """
    Return the name of the executable that caused the core dump.
    """
    out = subprocess.check_output(('coreinfo', '-l', coredump_file_name)).decode('ascii')

    # To determine the executable name, we look for "soname: PIE"
    # and then we read the executable path from the next line that
    # looks like "path: /opt/vrte/share/tests/.../<exe>"
    # For example:
    #   0: load base: 0x0000001e08d6a000
    #         soname: PIE
    #           path: /opt/vrte/share/tests/BTs_DSOMEIP/IT_DSOMEIP_Dynamic_3_1_RequestResponse_UDP_and_TCP/bin/FS2/IT_DSOMEIP_Dynamic_3_1_RequestResponse_UDP_and_TCP_Fusion_BTs_DSOMEIP
    #       build id: (GNU) a4948928faa29a7ae99412f047755b14
    #   1: load base: 0x00000029f472e000
    #         soname: librb-aralog-if.so
    #           path: /opt/vrte/lib/librb-aralog-if.so
    #       build id: (GNU) 3edc40dae5837ec6318e384b52c0f994

    pie = "soname: PIE"
    if pie in out:
        out = out[out.index(pie) + len(pie):].lstrip()
        path = "path: "
        if out.startswith(path):
            rest_string = out[len(path):]
            if "\n" in rest_string:
                rest_string = rest_string[:rest_string.index("\n")]
                logger.info("rest_string: " + rest_string)
                if test_type == "Binary":
                    if "tests" in rest_string:
                        exe_name = rest_string.replace('/opt/vrte/', '_bin/')
                    else:
                        exe_name = rest_string.replace('/opt/vrte/', '_bin/rb-com/')
                elif test_type == "Unit":
                    exe_name = '../_build/bin/' + os.path.basename(rest_string)
                return exe_name
    return None


def get_executable_name_linux(coredump_file_name: str, test_type: str):
    """
    Return the name of the executable that caused the core dump.
    """
    out = subprocess.check_output(['file', coredump_file_name]).decode('ascii')

    # To determine the executable path, we check the "execfn: '/opt/vrte/.../<exe>'"
    # in the output of the file command.

    start_string = "execfn: '"
    if start_string in out:
        rest_string = out[out.index(start_string) + len(start_string):]
        if "'" in rest_string:
            exe_name = rest_string[:rest_string.index("'")]
            if test_type == "Binary":
                if "tests" in exe_name:
                    exe_name = exe_name.replace('/opt/vrte/', '_bin/')
                else:
                    exe_name = exe_name.replace('/opt/vrte/', '_bin/rb-com/')
            elif test_type == "Unit":
                    exe_name = rest_string.replace('../', '../_build/bin/')
                    exe_name = exe_name.replace("', platform: 'x86_64'", "")
                    exe_name = exe_name.strip()
            return exe_name
    return None
