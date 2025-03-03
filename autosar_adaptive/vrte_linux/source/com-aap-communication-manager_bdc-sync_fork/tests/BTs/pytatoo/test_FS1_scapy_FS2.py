import logging
from pytatoo import AppConfig, FileInterfaceSsh, MachineClient
import time
from conftest import BasicConfig
from utils import *
import pytest
import concurrent.futures

TEST_TIMEOUT = 300

# Test re-work instruction to determine test responsibility:
# If you have re-worked a test and improved test stability to be run in the pipeline,
# please mention your name after the test in the test_list. Before someone else
# moves this test to the xfail list (expected to fail) due to some observed error, you
# shall be contacted first, since this error might not be sporadic but actually a bug.

# list of tests to execute
test_list = [
    'BT_ChangeConfig',
    'BT_GoldenExample_Scapy',
    'BT_Fields_Scapy',                      # Luis Reyes
    'BT_Methods_Scapy',                     # Boboiciov Antoniu
    'BT_Serializer',                        # Boboiciov Antoniu
    'BT_Serializer_LengthField',            # Boboiciov Antoniu
    'BT_Serializer_MalformedMessage',       # Boboiciov Antoniu
    'BT_S2S'                                # Boboiciov Antoniu
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BTs"
test_list = keep_existing(test_list, host_base_path)


@pytest.mark.skipif(not test_list, reason="No test in test_list to execute")
@pytest.mark.timeout(TEST_TIMEOUT)  # for each test
@pytest.mark.parametrize("test_name", test_list)
def test_FS1_launch_scapy_FS2(
    test_name,
    basic_config: BasicConfig,
    machine_client_scapy_fs2: MachineClient,
    remove_scapy_fs2,
    machine_client_fs1: MachineClient,
    reset_machine_with_arapipcd_fs1: App,
    someip_domain_gateway_config: AppConfig,
    # tcpdump_machine_client_scapy_fs3
):
    machine_client = machine_client_fs1
    machine_client_scapy = machine_client_scapy_fs2
    root_test_location = basic_config.root_test_location
    basic_config.current_test_name = test_name

    logger = logging.getLogger()

    logger.info("Starting scapy")
    scapy_app: App = create_scapy_app(
        machine_client_scapy,
        f'/opt/{root_test_location}/{test_name}/scapy/FS2',
        f'/opt/vrte/results/{test_name}_FS2_scapy_report.xml'
    )
    machine_client_scapy.start_all_apps(pullrate=0.005)

    copy_config_flatcfg_files(
        machine_client_fs1, test_name, root_test_location, 'FS1')
    create_someip_domain_gateway_daemon(
        machine_client, someip_domain_gateway_config, test_name, root_test_location)
    machine_client.start_all_daemons(pullrate=0.005)

    test_app_list = []
    app_names = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client, test_name, root_test_location, app_name, gtest=True))
        else:
            create_app(machine_client, test_name,
                       root_test_location, app_name)

    machine_client.start_all_apps(pullrate=0.005)

    # wait for all gtest apps to complete.
    results = concurrent.futures.wait(
        collect_futures_from_test_apps(test_app_list))
    success = True
    for future in results[0]:
        success &= (future.result() == 0)

    # get inner pytest (scapy) result
    scapy_result = scapy_app.result()

    # test passed if both gtest and inner pytest (scapy) returned success
    assert success == True
    assert scapy_result == 0
