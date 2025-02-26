import logging
from pytatoo.target.machine_client import MachineClient
from conftest import BasicConfig
from utils import *
import pytest
from pathlib import Path

TEST_TIMEOUT = 300

# list of tests to execute
test_list = [
    'BT_MultiProcesses',
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = Path("_bt_fs_extra/share/tests/VRTE_BT")
test_list = keep_existing(test_list, host_base_path)


def run_single_test(test_name: str,
                    basic_config: BasicConfig,
                    machine_client_fs1: MachineClient,
                    report_extension: str = "xml"):

    logger = logging.getLogger()
    basic_config.current_test_name = test_name

    copy_config_flatcfg_files(basic_config, machine_client_fs1)

    test_app_list = []
    app_names = find_app_names(basic_config, 'FS1')
    for app_name in app_names:
        if "gtest" in app_name:
            test_app_list.append(create_app(
                basic_config, machine_client_fs1, app_name, report_extension=report_extension, gtest=True, extra_env={'PIPC_PREALLOCATE_THREADS': 'ON'}))
        else:
            create_app(basic_config, machine_client_fs1, app_name, extra_env={'PIPC_PREALLOCATE_THREADS': 'ON'})

    if not test_app_list:
        logger.error("No gtest app ('gtest' in filename) was found")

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
def test_run_BT_IPC(test_name: str,
                    basic_config: BasicConfig,
                    machine_client_fs1: MachineClient,
                    reset_machine_with_arapipcd_fs1_preallocate_threads_ON: App
                    # , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                    ):
    """Run IPC BTs with preallocation for the listener threads."""
    run_single_test(test_name, basic_config, machine_client_fs1, report_extension="preallocation_xml")
