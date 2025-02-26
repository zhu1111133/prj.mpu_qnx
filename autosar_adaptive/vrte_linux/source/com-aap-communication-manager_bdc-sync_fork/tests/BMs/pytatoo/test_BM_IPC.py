import logging
from pytatoo import AppConfig, FileInterfaceSsh, MachineClient
import time
from conftest import BasicConfig
from utils import *
import pytest
import concurrent.futures

TEST_TIMEOUT = 300


test_list = [
    'BM_IPC'
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BMs"
test_list = keep_existing(test_list, host_base_path)


@pytest.mark.skipif(not test_list, reason="No test in test_list to execute")
@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_BM_IPC(test_name,
                    basic_config: BasicConfig,
                    machine_client_fs1: MachineClient,
                    reset_machine_with_arapipcd_fs1: App):

    logger = logging.getLogger()
    root_test_location = basic_config.root_test_location
    basic_config.current_test_name = test_name

    copy_config_flatcfg_files(
        machine_client_fs1, test_name, root_test_location)

    test_app_list = []
    app_names = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs1, test_name, root_test_location, app_name, benchmark=True))
        else:
            create_app(machine_client_fs1, test_name,
                       root_test_location, app_name)

    if not test_app_list:
        logger.error("No gtest app ('main' in filename) was found")

    machine_client_fs1.start_all_daemons(pullrate=0.005)
    machine_client_fs1.start_all_apps(pullrate=0.005)

    # wait for all test apps to complete. Test passed if all of them exited normally
    results = concurrent.futures.wait(
        collect_futures_from_test_apps(test_app_list))
    success = True
    for future in results[0]:
        success &= (future.result() == 0)

    # check if test was passed for overall pytest result
    assert success == True
