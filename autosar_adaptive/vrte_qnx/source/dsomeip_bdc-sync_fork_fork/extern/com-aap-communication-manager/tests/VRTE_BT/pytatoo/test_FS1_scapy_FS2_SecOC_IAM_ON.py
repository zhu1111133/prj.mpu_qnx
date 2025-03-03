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
    'BT_VerificationStatus_cfg_IAM_enabled'
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = Path("_bt_fs_extra/share/tests/VRTE_BT")
test_list = keep_existing(test_list, host_base_path)


def run_single_test(test_name: str,
                    basic_config: BasicConfig,
                    machine_client_scapy_fs2: MachineClient,
                    machine_client_fs1: MachineClient,
                    someip_domain_gateway_config: AppConfig,
                    crypto_daemon_config: AppConfig
                    ):
    """Generic helper function to run a single test."""
    machine_client = machine_client_fs1
    machine_client_scapy = machine_client_scapy_fs2
    test_folder_name = basic_config.test_folder_name

    logger = logging.getLogger()
    test_app_list = []

    base_test_name = test_name.split("_cfg_IAM_enabled")[0]
    logger.info(f"Starting scapy /opt/{test_folder_name}/{base_test_name}/scapy/FS2")
    scapy_app: App = create_scapy_app(
        machine_client_scapy,
        f'/opt/{test_folder_name}/{base_test_name}/scapy/FS2',
        f'/opt/vrte/results/{test_name}_FS2_scapy_report.xml'
    )
    machine_client_scapy.start_all_apps(pullrate=0.005)

    copy_config_flatcfg_files(basic_config, machine_client_fs1)

    copy_config_secoc_files(basic_config, machine_client_fs1)
    
    create_crypto_daemon_daemon(machine_client_fs1, crypto_daemon_config)

    create_someip_domain_gateway_daemon(
        basic_config, machine_client, someip_domain_gateway_config)
    machine_client.start_all_daemons(pullrate=0.005)

    app_names = find_app_names(basic_config, 'FS1')
    for app_name in app_names:
        if "gtest" in app_name:
            test_app_list.append(create_app(
                basic_config, machine_client, app_name, gtest=True))
        else:
            create_app(basic_config, machine_client, app_name)

    machine_client.start_all_apps(pullrate=0.005)

    # Consolidate all exit codes of all gtest applications
    success = True
    for test_app in test_app_list:
        success &= (test_app.result() == 0)

    # get inner pytest (scapy) result
    scapy_result = scapy_app.result()

    # test passed if both gtest and inner pytest (scapy) returned success
    assert success == True
    assert scapy_result == 0


@pytest.mark.timeout(TEST_TIMEOUT)  # for each test
@pytest.mark.parametrize("test_name", test_list)
def test_FS1_launch_scapy_FS2(test_name: str,
                              basic_config: BasicConfig,
                              machine_client_scapy_fs2: MachineClient,
                              remove_scapy_fs2,
                              machine_client_fs1: MachineClient,
                              reset_machine_with_arapipcd_fs1_iam_ON: App,
                              someip_domain_gateway_config: AppConfig,
                              crypto_daemon_config: AppConfig
                              #   , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                              ):
    """Run Scapy test with SecOC."""
    run_single_test(test_name,
                    basic_config,
                    machine_client_scapy_fs2,
                    machine_client_fs1,
                    someip_domain_gateway_config,
                    crypto_daemon_config
                    )
