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
    'BT_GW_someip_mock'  # Boboiciov Antoniu
]


# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = Path("_bt_fs_extra/share/tests/VRTE_BT")
test_list = keep_existing(test_list, host_base_path)


def run_single_test(test_name: str,
                    basic_config: BasicConfig,
                    machine_client_fs1: MachineClient,
                    someip_domain_gateway_config: AppConfig,
                    report_extension: str = "xml"):
    """ Generic helper function to run a single test. """
    logger = logging.getLogger()
    test_app_list = []

    copy_config_flatcfg_files(basic_config, machine_client_fs1)

    create_someip_domain_gateway_daemon(
        basic_config, machine_client_fs1, someip_domain_gateway_config, use_mock_someip=True)

    machine_client_fs1.start_all_daemons(pullrate=0.005)

    app_names_fs1 = find_app_names(basic_config, 'FS1')
    for app_name in app_names_fs1:
        if "gtest" in app_name:
            test_app_list.append(create_app(
                basic_config, machine_client_fs1, app_name, gtest=True, report_extension=report_extension))
        else:
            create_app(basic_config, machine_client_fs1, app_name)

    if not test_app_list:
        logger.error("No gtest app ('gtest' in filename) was found")

    machine_client_fs1.start_all_apps(pullrate=0.005)

    # Consolidate all exit codes of all gtest applications
    success = True
    for test_app in test_app_list:
        success &= (test_app.result() == 0)
    
    # check if test was passed for overall pytest result
    assert success == True


@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_BT_SomeIp(test_name,
                       basic_config: BasicConfig,
                       machine_client_fs1: MachineClient,
                       reset_machine_with_arapipcd_fs1,
                       someip_domain_gateway_config: AppConfig
                       # , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                       ):
    """Run BTs with SOME/IP lib mocked."""
    run_single_test(test_name, basic_config, machine_client_fs1,
                    someip_domain_gateway_config)
