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
    "daemon_BT",
    "field_loan_BT",
    "keyword_check_BT",
    "lib_BT",
    "linux_uds_BT",
    "pimp_multiproducer_BT",
    "pipc_sa_BT",
    "pub_sub_BT",
    "pub_sub_loan_BT",
    "pub_sub_loan_check_memory_BT",
    "pub_sub_loan_maxSampleCount_BT",
    "rpc_BT",
    "rpc_ff_BT",
    "rpc_loan_BT",
    "rpc_loan_ff_BT",
    "rpc_loan_check_memory_BT",
    "sd_check_peer_uid_BT",
    "sd_disconnect_BT",
    "sd_loopback_BT",
    "sd_multi_pub_sub_BT",
    "sd_pub_sub_BT",
    "sd_pub_sub_loan_BT",
    "sd_pub_sub_notification_BT",
    "sd_rpc_BT",
    "sd_rpc_loan_BT",
    "sd_rpc_loan_abort_BT",
    "sd_rpc_loan_AppErr_BT",
]

test_list_no_pipcd: List[str] = [
    "proc_reg_BT",
]
# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path: Path = Path("_bin/tests/VRTE_BT")
test_list: List[str] = keep_existing(test_list, host_base_path)
test_list_no_pipcd: List[str] = keep_existing(test_list_no_pipcd, host_base_path)

@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_BTs_with_reset(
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
    assert success is True

@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list_no_pipcd)
def test_run_BTs_without_reset(
    test_name: str,
    basic_config: BasicConfig,
    machine_client_fs1: MachineClient,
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
    assert success is True
