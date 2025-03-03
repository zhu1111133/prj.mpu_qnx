import logging
from sys import stdout
from unicodedata import name
from pytatoo import App, AppConfig, AppState, FileInterfaceSsh, MachineClient
from pathlib import Path
import time
from utils import *
import pytest
import concurrent.futures

TEST_TIMEOUT = 30

# list of tests to execute
test_list = [
    'pub_sub_BT',
    'pub_sub_loan_BT',
    'rpc_BT',
    'rpc_ff_BT',
    'rpc_loan_BT',
    'rpc_loan_ff_BT',
    'sd_disconnect_BT',
    'sd_loopback_BT',
    'sd_multi_pub_sub_BT',
    'sd_pub_sub_BT',
    'sd_pub_sub_loan_BT',
    'sd_rpc_BT',
    'sd_rpc_loan_BT'
]


@pytest.mark.timeout(TEST_TIMEOUT)  # timeout for each test
@pytest.mark.parametrize("test_name", test_list)
def test_run_BTs(test_name,
                 machine_config_fs1: AppConfig,
                 machine_client_fs1: MachineClient,
                 kill_apps_and_daemon_fs1,
                 ssh_fs1,
                 pipcd_config: AppConfig,
                 root_test_location):
    """Test executor for Binary Tests"""

    logger = logging.getLogger()

    test_app_list = []

    create_pipcd_daemon(machine_client_fs1, pipcd_config)

    machine_client_fs1.start_all_daemons(timeout=30, pullrate=0.01)

    app_names = find_app_names(test_name, root_test_location)
    for app_name in app_names:
        app_config = create_app_config(test_name, root_test_location, app_name, gtest=True)
        test_app_list.append(machine_client_fs1.create_app(app_config))

    # apps are fast, standard pullrate of 0.5 was not sufficient
    machine_client_fs1.start_all_apps(pullrate=0.005)

    # wait for all test apps to complete. Test passed if all of them exited normally
    results = concurrent.futures.wait(
        collect_futures_from_test_apps(test_app_list))
    success = True
    for future in results[0]:
        success &= (future.result() == 0)

    # check if test was passed for overall pytest result
    assert success is True
