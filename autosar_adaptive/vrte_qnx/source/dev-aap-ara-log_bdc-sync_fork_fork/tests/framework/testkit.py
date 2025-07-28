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
import re
import sys
import socket
import paramiko
import typing
import contextlib
import pytatoo
import shutil
import subprocess
import signal
import logging
from pathlib import Path
import inspect
import globals as cfg
from typing import Tuple
import configparser

from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pytatoo.dlt.messages import DltMessage
from pytatoo import ConnectionDetailsFactory


LOGGER: logging.Logger = logging.getLogger(__name__)
PROJECT_ROOT: str = os.getcwd()
DEBUG = False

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

    # Ignore Non-instrumented code and interceptors_accesses. Ref: https://github.com/google/sanitizers/wiki/ThreadSanitizerCppManual
    env: dict = {
        "LD_LIBRARY_PATH": "/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/lib:/opt/vrte/test/lib" ,
        "TSAN_OPTIONS": '"no_huge_pages_for_shadow=0 ignore_interceptors_accesses=1 ignore_noninstrumented_modules=1 suppressions=/opt/vrte/test/tsan_suppressions.txt"'
    }

    return env, path, report_dir

def prepare_target_setup(variant_data):
    """set up connection for VRTEonQNX, VRTEonLinux"""

    connection_details = create_connection_details()
    startup_commands = ["mkdir -p /root", "mkdir -p /tmp/etc", "mkdir -p /usr/bin/"]

    for cmd in startup_commands:
        exec_cmd_on_target(
            connection_details=connection_details, cmd=cmd
        )

    if variant_data.domain == "VRTEonLinux":
        exec_cmd_on_target(
            connection_details=connection_details, cmd="chmod 755 /opt/vrte/test/utils/waitfor"
        )
        exec_cmd_on_target(
            connection_details=connection_details, cmd="cp /opt/vrte/test/utils/waitfor /usr/bin"
        )

def run_tests_app(name, path, args, env, connection_details, timeout=1200):
    env = env_command(env)
    args = " ".join(args) if args is not None else ""

    command = f"{env} {path}{name} {args}"

    print("COMMAND: ", command)
    exit_status, stdout_str, stderr_str = exec_cmd_on_target(connection_details, command, timeout)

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
    ctc_coverage_threshold = "95"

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

def exec_command_blocking_fun(connection_details,
                            command: str,
                            timeout: float = None,
                            use_pty: bool = False,
                            env: typing.Optional[typing.Dict[str, str]] = None) -> typing.Tuple[int, str, str]:
    """Execute a command blocking on the remote system.

    Args:
        command (str): The command to execute.
        timeout (float, optional): Timeout for the SSH connection. Defaults to None.
        use_pty (bool, optional): Should a pseudo-terminal be requested from the server. Defaults to False.
        env (Optional[Dict[str, str]], optional): Provide environment variables for the command execution. Defaults to None.

    Returns:
        Tuple: Tuple of exit_code as int, stdout and stderr as str.
    """
    ssh_client: paramiko.SSHClient = paramiko.SSHClient()
    ssh_client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    ssh_client.connect(hostname=connection_details.hostname,
                                  port=connection_details.port,
                                  username=connection_details.username,
                                  password=connection_details.password,
                                  allow_agent=True,
                                  look_for_keys=False,
                                  timeout=timeout,
                                  auth_timeout=timeout,
                                  channel_timeout=timeout,
                                  banner_timeout=timeout)
    try:
        _, stdout, stderr = ssh_client.exec_command(command,  # nosec B601:paramiko_calls
                                                            timeout=timeout,
                                                            get_pty=use_pty,
                                                            environment=env)
        stdout.channel.status_event.wait(timeout=timeout)
        exit_code = stdout.channel.exit_status
        if not stdout.channel.eof_received:
            stdout.channel.close() # NOTE: this will make sure the channel is close when no EOF is received
        ssh_client.close() # NOTE: since we connect, we close

        return exit_code, stdout.read().decode('utf-8'), stderr.read().decode('utf-8')

    except socket.timeout:
        ssh_client.close() # NOTE: since we connect, we close
        return -1, "", ""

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

def get_current_src_path():
    """
    Determines the file path of the calling file.

    :return: file path to calling file
    """
    caller_frame = inspect.stack()[1]
    return Path(caller_frame.filename).parent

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

def copy_to_host(connection_details: pytatoo.ConnectionDetails, src: str, dest: str, filter: str = "", skip_last_folder: bool = False):
    """
    Get files from target to host

    :param: connection_details: The connection details of a protocol connection to a remote target.
    :param: src: source path on host
    :param: dest: destination path on target
    """
    with pytatoo.FsRemoteScp(connection_details) as scp_client:
        scp_client.download(remote_path=Path(src), local_path=Path(dest), file_filter=filter, skip_last_folder=skip_last_folder)
        scp_client.close()

def copy_app_cfg_to_target(connection_details: pytatoo.ConnectionDetails, test_name: str):
    """
    Transfer flatcfg config file of a test application to target

    :param: connection_details: The connection details of a protocol connection to a remote target.
    :param: test_name: name of the test application

    :return: flatcfg config path on target
    """

    cfg_path = f"/tmp/etc/{test_name}/process"
    exec_cmd_on_target(connection_details, f"mkdir -p {cfg_path}")
    cfg_path_on_host = cfg.flatcfg_dir.joinpath(test_name)
    copy_to_target(connection_details=connection_details, src=cfg_path_on_host, dest="/tmp/etc", timeout=300)

    return cfg_path

def copy_dltd_cfg_to_target(connection_details: pytatoo.ConnectionDetails, test_name: str):
    """
    Transfer flatcfg dlt daemon config file to target

    :param: connection_details: The connection details of a protocol connection to a remote target.
    :param: test_name: name of the test application

    :return: flatcfg config path of dlt daemon on target
    """

    dlt_cfg_path = f"/tmp/etc/{test_name}/dltd"
    exec_cmd_on_target(connection_details, f"mkdir -p {dlt_cfg_path}")
    cfg_path_on_host = cfg.flatcfg_dir.joinpath(test_name)
    copy_to_target(connection_details=connection_details, src=cfg_path_on_host, dest="/tmp/etc", timeout=300)

    return dlt_cfg_path

def generate_flatcfg_bin_file(arxml_path: str, dest_dir_name: str):
    """
    generate flatcfg bin file from arxml data

    :param: arxml_path: path to arxml directory containing 'machine' and 'swcl' as
                       subdirectories
    :param: dest_dir_name: destination directory name
    """

    # NOTE: arxml_path should have both machine, swcl directories
    dest_dir = cfg.flatcfg_dir.joinpath(dest_dir_name, "dltd")
    out_folder = cfg.flatcfg_dir.joinpath(dest_dir_name, "")
    vrte_fs = Path(os.environ["VRTEB_FS_PROCESSOR_CLI_HOME"])/"vrte_fs"

    conanbuildinfo = configparser.ConfigParser(allow_no_value=True)
    if not conanbuildinfo.read('conanbuildinfo.txt'):
        raise RuntimeError('Could not load conanbuildinfo.txt!')
    provided_dsl = conanbuildinfo.get(f"USER_log-ecucfg-adaptor", "dsls", fallback=None)
    if provided_dsl is None:
        print ("!!! WARNING: No DSL file found from log-ecucfg-adaptor pkg, using default one !!!")
        swcl_dslpath = cfg.dsl_dir.joinpath("LOG_SWCL.ecucfgdsl")
    else:
        ucms_dsl_list = provided_dsl.split(',')
        for dsl_file in ucms_dsl_list:
            pure_string = dsl_file.replace("[","").replace("]","").replace("'","").replace(" ","")
            if "LOG_SWCL.ecucfgdsl" in pure_string:
                swcl_dslpath = Path(pure_string)
                break

    if arxml_path.match("cfg_wrong_version"):
        swcl_dslpath = cfg.root_dir.joinpath("tests", "VRTE_UT", "log_config_flatcfg_UT", "etc", "LOG_SWCL_CORRUPTED.ecucfgdsl")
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

def mark_timeout(timeout: int):
    """
    assert when the given timeout exceeds

    :param: timeout: maximum allowed execution time in seconds
    """

    # define a signal handler which executes when SIGALRM is raised
    def handler(signum, stack):
        raise AssertionError(f"ERROR: Timeout exceeded. Execution time > {timeout}s.")

    # register a signal handler
    signal.signal(signal.SIGALRM, handler)

    # raise a alarm signal when timeout is reached
    signal.alarm(timeout)

variant_data = {}

def store_variant_data(variant_data_obj):
    global variant_data
    variant_data['variant'] = variant_data_obj.variant
    variant_data['domain'] = variant_data_obj.domain
    variant_data['path_profiles'] = variant_data_obj.path_profiles

def get_variant_data():
    return variant_data

IPC_PATH="/tmp"

def get_rm_ipc_cmd( dlt_user_ipc_path: str = IPC_PATH):
    """
    remove existing ipc folder

    :param dlt_user_ipc_path: directory to ipc path

    :return: remove ipc folder command
    """

    cmd_arg = "rm -f "+ dlt_user_ipc_path +"/dlt*" # e.g., rm -f /tmp/dlt*
    return cmd_arg

def check_dlt_included_messages(
    messages: typing.List[DltMessage],
    find_matches: typing.List[str],
    log=False,
):
    """
    Wrapper of check_dlt_messages. This function is used for checking all matched string

    :param: messages: List of DltLogMessages received from DltReader
    :param: find_matches: List of expected messages/matches
    :param: log: Logs all the received messages if set. (used for debugging)

    :return: True if all match is found
    """

    return check_dlt_messages(messages, find_matches, log)


def check_dlt_excluded_messages(
    messages: typing.List[DltMessage],
    find_unmatches: typing.List[str],
    log=False,
):
    """
    Wrapper of check_dlt_messages. This function is used for checking all unmatched string

    :param: messages: List of DltLogMessages received from DltReader
    :param: find_unmatches: List of unexpected messages or unmatches
    :param: log: Logs all the received messages if set. (used for debugging)

    :return: True if all unmatch is crossed checked
    """

    logger = logging.getLogger()
    for find_unmatch in find_unmatches:
        if check_dlt_messages(messages, [find_unmatch], log):
            logger.error("Excluded_message found: '%s'\n", find_unmatch)
            return False
    return True


def check_dlt_messages(
    messages: typing.List[DltMessage],
    find_matches: typing.List[str],
    log=False,
):
    """
    Check content of DLT messages. This function returns boolean state for matched strings

    :param: messages: List of DltLogMessages received from DltReader
    :param: find_matches: List of expected messages/matches
    :param: log: Logs all the received messages if set. (used for debugging)

    :return: True if match is found
    """

    logger = logging.getLogger()
    matches_found = 0

    if log is True:
        logger.info("Received messages:")
        for message in messages:
            logger.info(message.payload.get_payload_as_string())
        logger.info("Received messages - END")

    for message in messages:
        payload = message.payload.get_payload_as_string()
        for match in find_matches:
            if re.search(match, payload) is not None:
                logger.info("Matching message found for : '%s'", match)
                logger.info(payload)
                matches_found += 1

    if matches_found < len(find_matches):
        logger.info("NO matching message found for : '%s'", "', '".join(find_matches))

    return matches_found >= len(find_matches)

def get_dlt_messages_timestamp(
    messages: typing.List[DltMessage],
    match: str,
    log=False,
):
    """
    Check timestamp of DLT messages. This function returns timestamp for matched strings

    :param: messages: List of DltLogMessages received from DltReader
    :param: match: expected message/match
    :param: log: Logs all the received messages if set. (used for debugging)

    :return: True if match is found
    """

    logger = logging.getLogger()
    matches_found = 0
    timestamp = 0

    if log is True:
        logger.info("Received messages:")
        for message in messages:
            logger.info(message.payload.get_payload_as_string())
        logger.info("Received messages - END")

    for message in messages:
        payload = message.payload.get_payload_as_string()
        if re.search(match, payload) is not None:
            logger.info(payload)
            matches_found += 1
            timestamp = message.header.timestamp
            if DEBUG:
                logger.info("Matching message found for : '%s', timestamp: %.11f", match, timestamp)

    if matches_found < 1:
        logger.info("NO matching message found for : '%s'", "', '".join(match))

    return timestamp

def waitfor(
    connection_details: pytatoo.ConnectionDetails,
    path: Path,
    wait_max: float = 0.5,
    delta: float = 10,
):
    """
    wait for a specific path to be available
    :param: connection_details: The connection details of a protocol connection to a remote target.
    :param: path: name of the test application
    :param: wait_max: the maximum time in seconds, that you want to wait for
    :param: delta: the number of millseconds to delay between checks
    """
    _, stdout, stderr = exec_cmd_on_target(connection_details, f"waitfor {path} {wait_max} {delta}")

    if len(stdout) != 0:
        raise AssertionError(f"waitfor command failed with error: {stdout}")

    if len(stderr) != 0:
        raise AssertionError(f"waitfor command failed with error: {stderr}")

def read_until(channel: paramiko.Channel, match: bytes, timeout: float = None):
    buf = b""
    try:
        if timeout is not None:
            channel.settimeout(timeout)
        while True:
            data = channel.recv(1)
            sys.stdout.buffer.write(data)
            buf += data
            if len(data) == 0:
                raise EOFError
            if buf.endswith(match):
                return buf

    except Exception as ex:
        print(f"Exception in read_until: {ex}")
        return buf
