# © [2023] DENSO CORPORATION. All rights reserved.

"""
vsomeip-related fixtures.
"""

import signal
import pytest

from pytatoo.target.machine_client import MachineClient

from ..utils import logger
from .vsomeip_utils import SSH_IGNORE_KEY, SOURCE_DIR, TARGET_DIR, TARGET_LIB_PATH, copy_vsomeip_artifacts_to_machine


@pytest.fixture(name="copy_vsomeip_artifacts_fs1", scope='module')
def fixture_copy_vsomeip_artifacts_fs1(machine_client_fs1):
    """Copy vsomeip artifacts to machine 1."""
    copy_vsomeip_artifacts_to_machine(machine_client_fs1)


@pytest.fixture(name="copy_vsomeip_artifacts_fs2", scope='module')
def fixture_copy_vsomeip_artifacts_fs2(machine_client_fs2):
    """Copy vsomeip artifacts to machine 2."""
    copy_vsomeip_artifacts_to_machine(machine_client_fs2)


def kill_vsomeip_apps(machine_client: MachineClient):
    """Kill all vsomeip apps on the machine."""
    machine_client.kill_all_apps(signal=signal.SIGINT)
    machine_client.purge_terminated()


@pytest.fixture(name="kill_vsomeip_apps_fs1")
def kill_vsomeip_apps_fs1(machine_client_fs1: MachineClient):
    """Kill all vsomeip apps machine 1."""
    kill_vsomeip_apps(machine_client_fs1)


@pytest.fixture(name="kill_vsomeip_apps_fs2")
def kill_vsomeip_apps_fs2(machine_client_fs2: MachineClient):
    """Kill all vsomeip apps machine 2."""
    kill_vsomeip_apps(machine_client_fs2)
