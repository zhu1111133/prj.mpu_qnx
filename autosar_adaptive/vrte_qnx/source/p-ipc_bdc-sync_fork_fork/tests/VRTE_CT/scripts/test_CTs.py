from pytatoo.target.app_config import AppConfig
from pytatoo.target.machine_client import MachineClient
from conftest import BasicConfig
from utils import *
import pytest
from typing import List
from pathlib import Path

TEST_TIMEOUT = 30

# list of tests to execute
test_list: List[str] = [
    "daemon_CT",
    "e2e_CT",
    "field_CT",
    "linux_CT",
    "loan_CT",
    "network_CT",
    "pimp_CT",
    "protocol_CT",
    "psx_CT",
    "pub_sub_CT",
    "qnx_CT",
    "queue_CT",
    "reg_CT",
    "rpc_CT",
    "rte_CT",
    "sd_CT",
    "session_CT",
    "shmem_CT",
    "shmemptr_CT",
    "transport_CT",
    "utils_CT"
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path: Path = Path("_bin/tests/VRTE_CT")
test_list: List[str] = keep_existing(test_list, host_base_path)


@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_CTs(
    test_name: str,
    basic_config: BasicConfig,
    machine_client_fs1: MachineClient,
    reset_machine_with_pipcd_fs1,
):
    basic_config.current_test_name = test_name

    test_app_list: List[str] = []
    app_names: List[str] = find_app_names(test_name, basic_config.root_test_location)
    for app_name in app_names:
        app_config: AppConfig = create_app_config(
            test_name, basic_config.root_test_location, app_name, gtest=True
        )
        test_app_list.append(machine_client_fs1.create_app(app_config))

    # apps are fast, standard pullrate of 0.5 was not sufficient
    machine_client_fs1.start_all_daemons(timeout=30, pullrate=0.01)
    machine_client_fs1.start_all_apps(pullrate=0.005)

    # wait for all test apps to complete. Test passed if all of them exited normally
    success: bool = True
    for test_app in test_app_list:
        success &= test_app.result() == 0

    # check if test was passed for overall pytest result
    assert success == True
