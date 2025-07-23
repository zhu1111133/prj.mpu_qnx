"""
Start/Restart Process
"""
import logging
import os
import typing
import paramiko
import time
import pytest

class OsInfo(): # pylint: disable=too-few-public-methods
    """
    Operating System Info
    """
    name: str
    def __init__(self):
        self.name = ""

class Process(): # pylint: disable=too-few-public-methods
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
    force_shutdown: bool

    def __init__(self):
        self.identifier = ""
        self.bin_name = ""
        self.bin_folder = ""
        self.start_arguments = ""
        self.env_variables = []
        self.optional = False
        self.force_shutdown = False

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
        _, _, pipe_err = ssh.exec_command(f"ls {process.bin_folder}{process.bin_name}")
        if pipe_err.readline() != "":
            logger.info("Skipping start of %s", process.bin_name)
            skip_start = True
            proc_started = True

    if skip_start is False:
        for env_variable in process.env_variables:
            variable, value = env_variable
            env_command += f"{variable}={value} "

        logger.info("Starting %s ...", process.bin_name)

        ssh.exec_command(f"\
            . /opt/vrte/phm_setup.sh; \
            PROCESSIDENTIFIER={process.identifier} \
            {env_command} \
            {process.bin_folder}{process.bin_name} {process.start_arguments} \
            2> /tmp/{process.bin_name}-err.log > /tmp/{process.bin_name}.log")

        # Startup in pipeline may take a long time
        for _ in range(3):
            time.sleep(1)
            if os_info.name == "QNX":
                _, pipe_out, _ = ssh.exec_command(f"pidin | grep {process.bin_name}")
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
                raise Exception("Unknown operating system")

            if proc_started:
                break

        if not proc_started:
            _, pipe_out, pipe_err = ssh.exec_command(f"cat /tmp/{process.bin_name}-err.log")
            for out in pipe_out:
                logger.error(out[:-1])
            for err in pipe_err:
                logger.error(err[:-1])

    return proc_started

def is_process_running(ssh: paramiko.SSHClient, process: Process, os_info: OsInfo) -> bool:
    """
    Check if a process is running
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
        raise Exception("Unknown operating system")

    return running, pid

def terminate_process(ssh: paramiko.SSHClient, process: Process, os_info: OsInfo, cleanup_shmem = True, retries : int = 1):
    """
    Terminate all processes with the given binary name
    """
    running, _ = is_process_running(ssh, process, os_info)
    if running is True:
        send_terminate_signal(ssh, process, os_info, cleanup_shmem)
    # Only cat *-err.log file if it exists, to avoid unnecessary warning messages.
    # If file does not exist, not error occurred for this process
    _, pipe_out, pipe_err = ssh.exec_command(f"test -f /tmp/{process.bin_name}-err.log && cat /tmp/{process.bin_name}-err.log")
    for out in pipe_out:
        logging.warning(out[:-1])
    for err in pipe_err:
        logging.warning(err[:-1])

    while running and retries > 0:
        retries = retries -1
        time.sleep(1)
        running, _ = is_process_running(ssh, process, os_info)
    assert not running

def get_shared_memory_path(os_info: OsInfo):
    """
    Helper to verify the OS and to get the shared memory path.

    Args:
    os_info : The OS information
    """
    shared_memory_path = ''
    os_info_parsed = True
    if os_info.name == 'QNX':
        shared_memory_path = '/dev/shmem/phm_*'
    elif os_info.name == 'LINUX':
        shared_memory_path = '/dev/shm/phm_*'
    else:
        os_info_parsed = False
        assert os_info_parsed, "OS not supported"

    return shared_memory_path

def remove_shmem_files(ssh: paramiko.SSHClient, os_info: OsInfo):
    """
    Cleanup any phm related shared memory files

    Args:
     :param ssh: SSH connection
     :param os_info: OS information
    """
    shmem_path = get_shared_memory_path(os_info)
    if os_info.name == "QNX":
        _, _, pipe_err = ssh.exec_command(f'rm -rf {shmem_path}')
        if pipe_err.readline() != "":
            raise Exception("Cannot delete shared memory files")
    elif os_info.name == "LINUX":
        _, _, pipe_err = ssh.exec_command(f'rm -rf {shmem_path}')
        if pipe_err.readline() != "":
            raise Exception("Cannot delete shared memory files")
    else:
        raise Exception("Unknown operating system")

def send_terminate_signal(ssh: paramiko.SSHClient, process: Process, os_info: OsInfo, cleanup_shmem : bool = True, shutdown_signal : str ="SIGTERM"):
    """
    Send termination signal to process

    Args:
     :param ssh: SSH connection
     :param process: The process information. Use SIGKILL if process.force_shutdown=True, else shutdown_signal parameter
     :param os_info: OS information
     :param cleanup_shmem: If true, cleanup any phm-related shmem files
     :param shutdown_signal: Signal to sent to the process if shutdown is not forced
    """
    if os_info.name == "QNX":
        if process.force_shutdown is True:
            if cleanup_shmem:
                remove_shmem_files(ssh, os_info)
            logging.warning(f"Forcefully killing process {process.bin_name}")
            ssh.exec_command(f"slay -f -s SIGKILL {process.bin_name}")
        else:
            ssh.exec_command(f"slay -f -s {shutdown_signal} {process.bin_name}")
    elif os_info.name == "LINUX":
        if process.force_shutdown is True:
            if cleanup_shmem:
                remove_shmem_files(ssh, os_info)
            logging.warning(f"Forcefully killing process {process.bin_name}")
            ssh.exec_command(f"killall -SIGKILL {process.bin_name}")
        else:
            ssh.exec_command(f"killall -{shutdown_signal} {process.bin_name}")
    else:
        raise Exception("Unknown operating system")

def restart_process(ssh: paramiko.SSHClient, process: Process, os_info: OsInfo) -> bool:
    """
    Restart process
    Start a given process and confirm it via pidin command
    """
    terminate_process(ssh, process, os_info)
    return start_process(ssh, process, os_info)

def watchdog_enable(ssh: paramiko.SSHClient, watchdog_device: str):
    dummy_text : str = 'h'
    _, pipe_out, pipe_err = ssh.exec_command(f'echo {dummy_text} >> {watchdog_device}')
    if pipe_err.readline() != "":
        raise Exception("Cannot enable watchdog")