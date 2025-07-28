#!/usr/bin/env python3
# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# (c) [2024] ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy,
# use or distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ================================================================================

import glob
import os
import typing
import contextlib
import pytatoo
import shutil
import subprocess
import signal
import logging
from pathlib import Path
import globals as cfg

from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pytatoo import ConnectionDetailsFactory

LOGGER: logging.Logger = logging.getLogger(__name__)
PROJECT_ROOT: str = os.getcwd()

def create_connection_details():
    """Create and return connection details."""
    return ConnectionDetailsFactory() \
        .with_name('qemu') \
        .with_hostname('127.0.0.1') \
        .with_port(2210) \
        .with_credentials_from_variants() \
        .build()

def initialize_test_environment():
    """Set up environment variables and directories."""
    path = "/opt/vrte/test/bin/"
    report_dir = "/tmp/"

    env: dict = {
        "LD_LIBRARY_PATH": "/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/test/lib",
        "TSAN_OPTIONS" : '"no_huge_pages_for_shadow=0 allocator_may_return_null=1 suppressions=/opt/vrte/test/tsan_suppressions.txt"',
        "ASAN_OPTIONS" : '"allocator_may_return_null=1"'
    }

    return env, path, report_dir

def prepare_target_setup():
    """set up connection for VRTEonQNX, VRTEonLinux"""

    connection_details = create_connection_details()
    startup_commands = ["mkdir -p /root", "mkdir -p /tmp/etc", "mkdir -p /usr/bin/"]

    for cmd in startup_commands:
        exec_cmd_on_target(
            connection_details=connection_details, cmd=cmd
        )

def run_tests_app(name, path, args, env, connection_details):
    env = env_command(env)
    args = " ".join(args) if args is not None else ""

    command = f"{env} {path}{name} {args}"

    exit_status, stdout_str, stderr_str = exec_cmd_on_target(connection_details, command)

    print("COMMAND: ", command)
    print("EXITED WITH STATUS: ", exit_status)

    if exit_status != 0:
        print("STDERR:\n", stderr_str)
        print("STDOUT:\n", stdout_str)

    # disable the alarm
    signal.alarm(0)

    return exit_status, stdout_str, stderr_str

def generate_codecoverage_reports(variant_data):
    LOGGER.info(120 * "-")
    # skipping code coverage generation for VRTEonLinux
    if variant_data.domain == "VRTEonLinux":
        LOGGER.info("-------->@skipping_codecoverage_generation_step")
        return

    LOGGER.info("-------->@generate_codecoverage_reports")
    LOGGER.info("Project root directory is %s", PROJECT_ROOT)

    ctc_sym_file = f"{PROJECT_ROOT}/_bin/tests/unit/coverage/ALL.sym"
    ctc_mon_txt_file = f"{PROJECT_ROOT}/_test_reports/ut_reports/MON.txt"

    ctc_mon_dat_file = f"{PROJECT_ROOT}/_test_reports/ut_reports/MON.dat"
    ctc_html_output = f"{PROJECT_ROOT}/CTCHTML"
    ut_coverage_dir = f"{PROJECT_ROOT}/_quality/CoverageReport"

    ctc_exclude_files = ["*/VRTE_UT/*", "*/mocklib/*", "*/mocks/*", "*/_build/*"]
    ctc_exclude_str = " ".join(f"-nf '{str}'" for str in ctc_exclude_files)

    # For details refer to CTC user guide
    # -ff       Function coverage
    # -fd       Decision coverage
    # -fc       Condition coverage
    # -fmcdc    MC/DC coverage
    ctc_coverage_setting = "-fd"
    # Coverage threshold
    ctc_coverage_threshold = "99"

    commands_gen_coverage = [
        ". ./activate.sh",
        "ctc -V",
        f"ctc2dat -i {str(ctc_mon_txt_file)} -o {str(ctc_mon_dat_file)}",
        f"ctcpost {ctc_coverage_setting} {str(ctc_sym_file)} {str(ctc_mon_dat_file)} {ctc_exclude_str} -p - | ctc2html -t {ctc_coverage_threshold} -nsb; "
        f"ctcpost -fd {str(ctc_sym_file)} {str(ctc_mon_dat_file)} {ctc_exclude_str} -x {ctc_html_output}/CTC_Index.xml",
    ]

    LOGGER.info("Generate code coverage ...")
    for command in commands_gen_coverage:
        LOGGER.info(command)

    try:
        command_gen_coverage = "; ".join(commands_gen_coverage)
        subprocess.run(command_gen_coverage, shell=True, check=True)
        if os.path.exists(ctc_html_output):
            shutil.copytree(ctc_html_output, ut_coverage_dir, dirs_exist_ok=True)
            shutil.rmtree(ctc_html_output)
            LOGGER.info(
                "Code coverage report generated into folder _quality/CoverageReport"
            )
    except Exception as ex:
        LOGGER.info("Code coverage could NOT be generated (ctc). Exception: %s", ex)

    # subprocess.run("rm MON.txt", shell=True, check=True)
    LOGGER.info(120 * "-")

def env_command(env: typing.Dict = None):
    """
    Constructs the command to set up the environment
    on the target.

    :param: env: key and value shall be strings e.g. env["LD_LIBRARY_PATH"]=\
        "/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/test/lib"
    :return: setup command as string
    """

    command: list = []
    for env_var, env_val in env.items():
        command.append(f"export {env_var}={env_val};")
    command = " ".join(command)

    return command

def exec_cmd_on_target(connection_details: pytatoo.ConnectionDetails, cmd: str, timeout: int = 1200):
    """
    Executes a command on the client

    :param: connection_details: The connection details of a protocol connection to a remote target. 
    :param: cmd: command
    :param: timeout: timeout to wait for closing channel

    :return: exit_status, stdout, stderr
    """
    channel_file = None
    channel_stderr_file = None
    stdout = ""
    stderr = ""
    exit_status = 0
    with pytatoo.SshClient(connection_details=connection_details, timeout = timeout) as ssh:
        exit_status, stdout_str, stderr_str = ssh.exec_command_blocking(command=cmd, timeout = timeout)
        
        print("COMMAND: ", cmd)
        print("EXITED WITH STATUS: ", exit_status)

    if exit_status != 0:
        print("STDERR:\n", stderr_str)
        print("STDOUT:\n", stdout_str)

    return exit_status, stdout_str, stderr_str

def find_up(search_path: cfg.Path):
    """Look for a path in the current and all parent directories"""

    cwd = Path.cwd()
    while True:
        path = cwd / search_path
        if path.exists():
            return path
        if str(cwd) == cwd.root:
            raise FileNotFoundError(
                f"Cannot find {search_path}, maybe a previous step was missing (e.g. setup_test.py)"
            )
        cwd = cwd.parent

def find_in(folder: cfg.Path, pattern: str = "*"):
    """
    Search for files in a directory.
    Comparable to the find -name GNU utility

    :param: folder: directory for the search
    :param: pattern: search pattern

    :retrun: list of all matches
    """

    test_file_paths = glob.glob(str(folder.joinpath(pattern)))
    files = []

    for file in test_file_paths:
        _, tail = os.path.split(file)
        files.append(tail)

    return files

@contextlib.contextmanager
def tmp_working_dir(tmp_cwd: cfg.Path):
    saved_cwd = Path.cwd()
    os.chdir(tmp_cwd)
    try:
        yield saved_cwd
    finally:
        os.chdir(saved_cwd)
