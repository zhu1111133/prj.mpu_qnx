import logging
from pytatoo.target.machine_client import MachineClient
from conftest import BasicConfig
from utils import *
import pytest
from pathlib import Path

TEST_TIMEOUT = 300

# list of tests to execute
test_list = [
    'BT_InstanceSpecifierStability_cfg_4', # Georg Rammé
    'BT_IPC_Explicit',
    'BT_IPC_Implicit',                     # Boboiciov Antoniu
    'BT_Slow_Event_Receivers',
    'BT_MultiProcesses',
    'BT_ServiceInterfaceMismatch',
    'BT_Methods_Request_Queue_Limits_IPC', # Ibrahim Shaa'ban
    'BT_ListenerThreadPool_Implicit'
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = Path("_bt_fs_extra/share/tests/VRTE_BT")
test_list = keep_existing(test_list, host_base_path)


def run_single_test(test_name: str,
                    basic_config: BasicConfig,
                    machine_client_fs1: MachineClient):

    logger = logging.getLogger()

    copy_config_flatcfg_files(basic_config, machine_client_fs1)

    test_app_list = []
    app_names = find_app_names(basic_config, 'FS1')
    for app_name in app_names:
        if "gtest" in app_name:
            test_app_list.append(create_app(
                basic_config, machine_client_fs1, app_name, gtest=True))
        else:
            create_app(basic_config, machine_client_fs1, app_name)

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
                    reset_machine_with_arapipcd_fs1: App
                    # , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                    ):
    """Run IPC BTs."""
    run_single_test(test_name, basic_config, machine_client_fs1)
