import logging
from pytatoo.target.machine_client import MachineClient
from pytatoo.target.app import App
from conftest import BasicConfig
from utils import *
import pytest
from pathlib import Path

###################################################
# Currently no tests with 3 machines present
###################################################


TEST_TIMEOUT = 300

# list of tests to execute
test_list = []

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = Path("_bt_fs_extra/share/tests/VRTE_BT")
test_list = keep_existing(test_list, host_base_path)


def run_single_test(test_name: str,
                    machine_client_fs1: MachineClient,
                    machine_client_fs2: MachineClient,
                    machine_client_fs3: MachineClient,
                    someip_domain_gateway_config: AppConfig,
                    basic_config: BasicConfig
                    ):
    """Generic helper function to run a single test."""
    test_folder_name = basic_config.test_folder_name

    logger = logging.getLogger()

    test_app_list = []

    copy_config_flatcfg_files(basic_config, machine_client_fs1)
    copy_config_flatcfg_files(basic_config, machine_client_fs2)
    copy_config_flatcfg_files(basic_config, machine_client_fs3)

    someip_domain_gateway_fs1 = create_someip_domain_gateway_daemon(
        basic_config, machine_client_fs1, someip_domain_gateway_config)
    someip_domain_gateway_fs2 = create_someip_domain_gateway_daemon(
        basic_config, machine_client_fs2, someip_domain_gateway_config)
    someip_domain_gateway_fs3 = create_someip_domain_gateway_daemon(
        basic_config, machine_client_fs3, someip_domain_gateway_config)

    machine_client_fs1.start_all_daemons(timeout=30)
    machine_client_fs2.start_all_daemons(timeout=30)
    machine_client_fs3.start_all_daemons(timeout=30)

    app_names_fs1 = find_app_names(basic_config, 'FS1')
    for app_name in app_names_fs1:
        if "gtest" in app_name:
            test_app_list.append(create_app(
                basic_config, machine_client_fs1, app_name, gtest=True))
        else:
            create_app(basic_config, machine_client_fs1, app_name)

    app_names_fs2 = find_app_names(basic_config, 'FS2')
    for app_name in app_names_fs2:
        if "gtest" in app_name:
            test_app_list.append(create_app(
                basic_config, machine_client_fs2, app_name, gtest=True))
        else:
            create_app(basic_config, machine_client_fs2, app_name)

    app_names_fs3 = find_app_names(basic_config, 'FS3')
    for app_name in app_names_fs3:
        if "gtest" in app_name:
            test_app_list.append(create_app(
                basic_config, machine_client_fs3, app_name, gtest=True))
        else:
            create_app(basic_config, machine_client_fs3, app_name)

    if not test_app_list:
        logger.error("No gtest app ('gtest' in filename) was found")

    machine_client_fs3.start_all_apps(pullrate=0.005)
    machine_client_fs2.start_all_apps(pullrate=0.005)
    machine_client_fs1.start_all_apps(pullrate=0.005)

    # Consolidate all exit codes of all gtest applications
    success = True
    for test_app in test_app_list:
        success &= (test_app.result() == 0)

    # check if test was passed for overall pytest result
    assert success == True


@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_BT_SomeIp_3machines(test_name,
                                 machine_client_fs1: MachineClient,
                                 reset_machine_with_arapipcd_fs1: App,
                                 machine_client_fs2: MachineClient,
                                 reset_machine_with_arapipcd_fs2: App,
                                 machine_client_fs3: MachineClient,
                                 reset_machine_with_arapipcd_fs3: App,
                                 someip_domain_gateway_config: AppConfig,
                                 basic_config: BasicConfig
                                 #   , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                                 ):
    """Run SOME/IP test with 3 machines"""
    run_single_test(test_name,
                    machine_client_fs1,
                    machine_client_fs2,
                    machine_client_fs3,
                    someip_domain_gateway_config,
                    basic_config)
