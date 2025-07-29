"""
Pytest fixtures for Unit Tests
"""

import logging
import os
import shutil
import time
import typing
from pathlib import Path
import paramiko
import pytatoo
import pytest

logger = logging.getLogger()


class Process():  # pylint: disable=too-few-public-methods
    """
    Data class Process
    Collects attributes which are required to start a process
    """
    identifier: str
    bin_name: str
    bin_folder: str
    start_arguments: str
    env_variables: typing.List
    optional: bool

    def __init__(self):
        self.identifier = ""
        self.bin_name = ""
        self.bin_folder = ""
        self.start_arguments = ""
        self.env_variables = []
        self.optional = False


@pytest.fixture(name="start_qemu", scope="session")
def fixture_start_qemu(basic_config, get_ut):
    """
    Fixture: Start qemu
    """

    test_dir: Path = basic_config.ut_dir

    shutil.copy(test_dir.joinpath("qemu-disk.qcow2"),
                test_dir.joinpath("qemu-disk-tmp.qcow2"))

    qemu = pytatoo.QemuCtrl(f"{str(test_dir)}/qemu-config.json")
    if get_ut is None:
        qemu.start()

    yield qemu


@pytest.fixture(name="get_ssh", scope="session")
def fixture_get_ssh(start_qemu) -> paramiko.SSHClient:
    """
    Fixture: Get SSH connection
    """
    ssh_timeout = 30.0
    ssh = paramiko.SSHClient()
    ssh.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    ssh.connect("127.0.0.1", "2210", "root", "root", timeout=ssh_timeout,
                auth_timeout=ssh_timeout, banner_timeout=ssh_timeout, allow_agent=False, look_for_keys=False)

    yield ssh


class OsInfo():  # pylint: disable=too-few-public-methods
    """
    Operating System Info
    """
    name: str

    def __init__(self):
        self.name = ""


@pytest.fixture(name="get_os_info", scope="session")
def fixture_get_os_info(get_ssh):
    """
    Fixture: Get OS info
    """
    ssh: paramiko.SSHClient = get_ssh
    os_info = OsInfo()

    _, pipe_out, pipe_err = ssh.exec_command("cat /etc/issue")
    if pipe_err.readline() != "":
        raise Exception(
            "Cannot determine os issue info file '/etc/issue' does not exist!")
    info = pipe_out.readline()
    if "QNX" in info:
        os_info.name = "QNX"
    elif "LINUX" in info:
        os_info.name = "LINUX"
    else:
        raise Exception("Unkown operating system")

    yield os_info


def start_process(ssh: paramiko.SSHClient, process: Process, os_info: OsInfo) -> bool:
    """
    Start process
    Start a given process and confirm it via pidin command
    """
    proc_started = False
    skip_start = False
    env_command = ""
    logger = logging.getLogger()

    if process.optional is True:
        _, _, pipe_err = ssh.exec_command(
            f"ls {process.bin_folder}{process.bin_name}")
        if pipe_err.readline() != "":
            logger.info("Skipping start of %s", process.bin_name)
            skip_start = True
            proc_started = True

    if skip_start is False:
        for env_variable in process.env_variables:
            variable, value = env_variable
            env_command += f"{variable}={value} "

        logger.info("Starting %s ...", process.bin_name)

        time.sleep(0.5)
        ssh.exec_command(f"\
            LD_LIBRARY_PATH=/opt/vrte/lib:/usr/lib:/lib:/proc/boot \
            PROCESSIDENTIFIER={process.identifier} \
            {env_command} \
            {process.bin_folder}{process.bin_name} {process.start_arguments} \
            2> /tmp/{process.bin_name}-err.log > /tmp/{process.bin_name}.log")

        time.sleep(1)

        if os_info.name == "QNX":
            _, pipe_out, _ = ssh.exec_command(
                f"pidin | grep {process.bin_name}")
            for out in pipe_out:
                if process.bin_name in out[:-1]:
                    logger.info(out[:-1])
                    proc_started = True
        elif os_info.name == "LINUX":
            _, pipe_out, _ = ssh.exec_command(f"pidof {process.bin_name}")
            for out in pipe_out:
                logger.info("Pid of %s is %s", process.bin_name, out[:-1])
                proc_started = True
        else:
            raise Exception("Unkown operating system")

        if not proc_started:
            _, pipe_out, pipe_err = ssh.exec_command(
                f"cat /tmp/{process.bin_name}-err.log")
            for out in pipe_out:
                logger.error(out[:-1])
            for err in pipe_err:
                logger.error(err[:-1])

    return proc_started


def restart_process(ssh: paramiko.SSHClient, process: Process, os_info: OsInfo) -> bool:
    """
    Restart process
    Start a given process and confirm it via pidin command
    """
    running = False
    pid = ""

    if os_info.name == "QNX":
        _, pipe_out, _ = ssh.exec_command(f"pidin | grep {process.bin_name}")
        for out in pipe_out:
            if process.bin_name in out[:-1]:
                running = True
    elif os_info.name == "LINUX":
        _, pipe_out, _ = ssh.exec_command(f"pidof {process.bin_name}")
        for out in pipe_out:
            pid = out[:-1]
            running = True
    else:
        raise Exception("Unkown operating system")

    if running is True:
        if os_info.name == "QNX":
            ssh.exec_command(f"slay {process.bin_name}")
        elif os_info.name == "LINUX":
            ssh.exec_command(f"kill {pid}")
        else:
            raise Exception("Unkown operating system")

    return start_process(ssh, process, os_info)
