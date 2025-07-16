import logging
from pytatoo.target.machine_client import MachineClient
from pytatoo.target.app import App
from conftest import BasicConfig
from utils import *
import pytest
from pathlib import Path

TEST_TIMEOUT = 300

# list of tests to execute
test_list = [
    'BM_IPC'
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = Path("_bin/share/tests/BMs")
test_list = keep_existing(test_list, host_base_path)


def run_single_test(test_name: str,
                    basic_config: BasicConfig,
                    machine_client_fs1: MachineClient):
    """Generic helper function to run a single test."""
    logger = logging.getLogger()
    root_test_location = basic_config.root_test_location
    test_app_list = []

    copy_config_flatcfg_files(
        machine_client_fs1, test_name, root_test_location)

    app_names = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names:
        if "benchmark" in app_name:
            test_app_list.append(create_app(
                machine_client_fs1, test_name, root_test_location, app_name, benchmark=True))
        else:
            create_app(machine_client_fs1, test_name,
                       root_test_location, app_name)

    if not test_app_list:
        logger.error("No gtest app ('benchmark' in filename) was found")

    machine_client_fs1.start_all_daemons(pullrate=0.005)
    machine_client_fs1.start_all_apps(pullrate=0.005)

    # Consolidate all exit codes of all gtest applications
    success = True
    for test_app in test_app_list:
        success &= (test_app.result() == 0)

    # check if test was passed for overall pytest result
    assert success == True


@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_BM_IPC(test_name: str,
                    basic_config: BasicConfig,
                    machine_client_fs1: MachineClient,
                    reset_machine_with_arapipcd_fs1: App):
    run_single_test(test_name,
                    basic_config,
                    machine_client_fs1)
