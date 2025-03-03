"""
Only required for - Alternative 2: Pytest with fixtures
Common pytest fixtures for
    - Unit Test
    - Component Test
    - Binary Test
"""

import time
import logging
import os
from typing import List
import shutil
from pathlib import Path
import pytest
import signal
from utils.cpu_load_utils import *
from pytatoo.target.machine_client import MachineClient
from pytatoo.target import App, AppConfig
from ..utils import *


logger = logging.getLogger(__name__)

@pytest.fixture(name="cpu_load_fs1", scope="module")
def fixture_cpu_load_fs1(machine_client_fs1: MachineClient):
    c = CPULoad(machine_client_fs1.ssh_client)
    yield c

@pytest.fixture(name="cpu_load_fs2", scope="module")
def fixture_cpu_load_fs2(machine_client_fs2: MachineClient):
    c = CPULoad(machine_client_fs2.ssh_client)
    yield c
    del c
    
@pytest.fixture(name="cpu_load_fs3", scope="module")
def fixture_cpu_load_fs3(machine_client_fs3: MachineClient):
    c = CPULoad(machine_client_fs3.ssh_client)
    yield c
    del c
    
@pytest.fixture(name="os_name_fs1", scope="module")
def fixture_os_name_fs1(machine_client_fs1: MachineClient):
    stdout, _, _ = machine_client_fs1.execute("uname")
    if len(stdout) > 0:
        yield "Linux" if "linux" in stdout[0].lower() else "QNX"
    else:
        yield "unknown_OS"
    
@pytest.fixture(name="os_name_fs2", scope="module")
def fixture_os_name_fs2(machine_client_fs2: MachineClient):
    stdout, _, _ = machine_client_fs2.execute("uname")
    if len(stdout) > 0:
        yield "Linux" if "linux" in stdout[0].lower() else "QNX"
    else:
        yield "unknown_OS"

@pytest.fixture(name="os_name_fs3", scope="module")
def fixture_os_name_fs3(machine_client_fs3: MachineClient):
    stdout, _, _ = machine_client_fs3.execute("uname")
    if len(stdout) > 0:
        yield "Linux" if "linux" in stdout[0].lower() else "QNX"
    else:
        yield "unknown_OS"

# @pytest.fixture(name="machine_client_fs2", scope="module")
# def fixture_machine_client_fs2(start_qemu_fs2, machine_config_fs2):
#     """Fixture: Machine client"""
#     with MachineClient(machine_config_fs2) as machine_client:
#         add_multicast_route(machine_client, '192.168.111.11')
#         yield machine_client
#         machine_client.kill_all_apps(signal.SIGKILL)
#         machine_client.kill_all_daemons(signal.SIGKILL)
