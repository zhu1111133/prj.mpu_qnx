"""
Only required for - Alternative 2: Pytest with fixtures
Common pytest fixtures for
    - Unit Test
    - Component Test
    - Binary Test
"""

import time
from pytatoo import App, AppConfig, MachineConfig, QemuCtrl, MachineClient, FileInterfaceSsh
import logging
import os
from typing import List
import shutil
from pathlib import Path
import pytest
import signal


logger = logging.getLogger(__name__)

# @pytest.fixture(name="machine_client_fs2", scope="module")
# def fixture_machine_client_fs2(start_qemu_fs2, machine_config_fs2):
#     """Fixture: Machine client"""
#     with MachineClient(machine_config_fs2) as machine_client:
#         add_multicast_route(machine_client, '192.168.111.11')
#         yield machine_client
#         machine_client.kill_all_apps(signal.SIGKILL)
#         machine_client.kill_all_daemons(signal.SIGKILL)
