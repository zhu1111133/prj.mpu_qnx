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
DEBUG = True

def create_connection_details():
    """Create and return connection details."""
    return ConnectionDetailsFactory() \
        .with_name('qemu') \
        .with_hostname('127.0.0.1') \
        .with_port(2210) \
        .with_credentials_from_variants() \
        .build()

def fetch_test_xml_reports():
    connection_details = create_connection_details()

    # Fetch the test .xml reports from the target.
    with FsRemoteScp(connection_details) as scp_client:
        scp_client.download(remote_path=Path('/tmp'),
                            local_path=cfg.test_rep_dir_ut,
                            file_filter='\\_UT_report.xml$',
                            recursive=False,
                            skip_last_folder=True)
        scp_client.download(remote_path=Path('/tmp'),
                            local_path=cfg.test_rep_dir_ct,
                            file_filter='\\_CT_report.xml$',
                            recursive=False,
                            skip_last_folder=True)
        scp_client.download(remote_path=Path('/tmp'),
                            local_path=cfg.test_rep_dir_bt,
                            file_filter='\\_BT_report.xml$',
                            recursive=False,
                            skip_last_folder=True)
        scp_client.close()

def fetch_mon_txt():
    connection_details = create_connection_details()
    with FsRemoteScp(connection_details) as scp_client:
        scp_client.download(remote_path=Path('/root/'),
                            local_path=cfg.test_rep_dir_ut,
                            file_filter='MON.txt',
                            recursive=False,
                            skip_last_folder=True)
        scp_client.close()

def initialize_test_environment():
    """Set up environment variables and directories."""
    path = "/opt/vrte/test/bin/"
    report_dir = "/tmp/"

    env: dict = {
        "LD_LIBRARY_PATH": "/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/test/lib"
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

def run_tests_app(name, path, args, env, connection_details, timeout=1200):
    env = env_command(env)
    args = " ".join(args) if args is not None else ""

    command = f"{env} {path}{name} {args}"

    exit_status, stdout_str, stderr_str = exec_cmd_on_target(connection_details, command, timeout)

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

    # Call fetch_mon_txt() explicitly to download MON.txt before generating code coverage
    fetch_mon_txt()

    ctc_sym_file = f"{PROJECT_ROOT}/_bin/tests/unit/coverage/ALL.sym"
    ctc_mon_txt_file = f"{PROJECT_ROOT}/_test_reports/_ut_reports/MON.txt"

    ctc_mon_dat_file = f"{PROJECT_ROOT}/_test_reports/_ut_reports/MON.dat"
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
    ctc_coverage_threshold = "100"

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

def exe_cmd_on_host(command: str):
    """
    execute a command on host

    :param: command: command to be executed
    """

    result = os.system(command)
    if result != 0:
        raise RuntimeError(f"Failed to execute command: {command}")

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

def copy_to_target(connection_details: pytatoo.ConnectionDetails, src: str, dest: str, timeout=30): # 30 secs are default in pytatoo
    """
    Copy files from host to target

    :param: connection_details: The connection details of a protocol connection to a remote target.
    :param: src: source path on host
    :param: dest: destination path on target
    """
    with FsRemoteScp(connection_details, timeout) as scp_client:
        scp_client.upload(local_path=Path(src), remote_path=Path(dest))
        scp_client.close()

def generate_flatcfg_bin_file(arxml_path: str, dest_dir_name: str, machine_dslpath: str, swcl_dslpath: str):
    """
    generate flatcfg bin file from arxml data

    :param: arxml_path: path to arxml directory containing 'machine' and 'swcl' as
                       subdirectories
    :param: dest_dir_name: destination directory name
    :param: machine_dslpath: path to LOG machine ecucfgdsl
    :param: swcl_dslpath: path to LOG swcl ecucfgdsl
    """

    # NOTE: arxml_path should have both machine, swcl directories
    dest_dir = cfg.flatcfg_dir.joinpath(dest_dir_name, "dltd")
    out_folder = cfg.flatcfg_dir.joinpath(dest_dir_name, "")
    vrte_fs = Path(os.environ["VRTEB_FS_PROCESSOR_CLI_HOME"])/"vrte_fs"
    machine_dslpath_lw = machine_dslpath.stem.lower()
    swcl_dslpath_lw = swcl_dslpath.stem.lower()

    if not out_folder.exists():
        out_folder.mkdir(parents=True)

    if DEBUG:
        arxml_files = glob.glob(f"{arxml_path}/*.arxml")
        arxml_options = []
        for arxml in arxml_files:
            arxml_options.append("-i")
            arxml_options.append(arxml)
            print(arxml)

        exec = [
            vrte_fs, "-d",
            ]+arxml_options+[
            "-vl", out_folder/f"{machine_dslpath_lw}.log",
            "flatbuffers",
                "-dsl", machine_dslpath,
                "-o", out_folder
        ]
        subprocess.run(exec)

    exec = [
        vrte_fs, "-nocache","-b", arxml_path, "-fp", "**.arxml", # Hint: -nocache will slow the process of flatc generation but recommened to use here because of using cache will overwrite slight difference btw arxml
            "flatc", "-b",
            "-dsl", machine_dslpath,
            "-o", out_folder,
    ]

    subprocess.run(exec)

    if DEBUG:
        arxml_files = glob.glob(f"{arxml_path}/*.arxml")
        arxml_options = []
        for arxml in arxml_files:
            arxml_options.append("-i")
            arxml_options.append(arxml)
            print(arxml)

        exec = [
            vrte_fs, "-d",
            ]+arxml_options+[
            "-vl", out_folder/f"{swcl_dslpath_lw}.log",
            "flatbuffers",
                "-dsl", swcl_dslpath,
                "-o", out_folder
        ]
        subprocess.run(exec)

    exec = [
        vrte_fs, "-nocache","-b", arxml_path, "-fp", "**.arxml", # Hint: -nocache will slow the process of flatc generation but recommended to use here because using the cache will ignore small differences between arxml files
            "flatc", "-b",
            "-dsl", swcl_dslpath,
            "-o", out_folder,
    ]
    subprocess.run(exec)

IPC_PATH="/tmp"

def get_rm_ipc_cmd( dlt_user_ipc_path: str = IPC_PATH):
    """
    remove existing ipc folder

    :param dlt_user_ipc_path: directory to ipc path

    :return: remove ipc folder command
    """

    cmd_arg = "rm -f "+ dlt_user_ipc_path +"/dlt*" # e.g., rm -f /tmp/dlt*
    return cmd_arg
