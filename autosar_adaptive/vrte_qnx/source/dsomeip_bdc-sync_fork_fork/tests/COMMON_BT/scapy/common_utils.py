"""
Utilities for fixtures in conftest.py
"""

from pytatoo.target.machine_client import MachineClient
from typing import NamedTuple
import logging


logger = logging.getLogger(__name__)

def validate_CPU_meter_output(file_path: str) -> bool:
    with open(file_path, 'r') as file:
        lines = file.read().splitlines()

        if len(lines) == 0:
            return True

        if '' in lines:
            logger.critical('CPU load is not performing any output! Logs contain empty lines!')
            return False
    return True

class OsInfo(NamedTuple):
    """os information"""
    name: str
    release: str


def get_os_info(machine_client: MachineClient):
    _, stdout, _ = machine_client.ssh_client.exec_command(
        "uname -sr", get_pty=False)   # nosec B601:paramiko_calls
    info = stdout.readline()
    logger.info("Getting os info: %s", info)
    name, release = info.split()
    os_info = OsInfo(name, release)
    return os_info
