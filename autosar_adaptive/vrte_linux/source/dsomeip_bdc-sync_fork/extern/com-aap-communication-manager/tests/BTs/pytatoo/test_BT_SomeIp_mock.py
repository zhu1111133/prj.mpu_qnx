import logging
from pytatoo import AppConfig, FileInterfaceSsh, MachineClient
from conftest import BasicConfig
import time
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
    'BT_GW_someip_mock' # Boboiciov Antoniu
]

# list of tests which always or sporadically fail, but are executed as xfail tests anyway
#
# This file provides a design pattern recommendation for having a single test runner function for
# handling normal tests as well as xfail ones.
# Please refer to this file, if you need to reactivate xfail tests for other test categories.
# Then also make sure to reactivate the test function at the end of this file.
# xfail_test_list = [
# ]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BTs"
test_list = keep_existing(test_list, host_base_path)


def run_single_test(test_name: str, 
                    basic_config: BasicConfig,
                    machine_client_fs1: MachineClient,
                    someip_domain_gateway_config: AppConfig,
                    report_extension: str = "xml"):
    """Generic helper function to run a single test."""
    logger = logging.getLogger()
    root_test_location = basic_config.root_test_location
    test_app_list = []
    basic_config.current_test_name = test_name

    copy_config_flatcfg_files(
        machine_client_fs1, test_name, root_test_location)

    create_someip_domain_gateway_daemon(
        machine_client_fs1, someip_domain_gateway_config, test_name, root_test_location, use_mock_someip = True)

    machine_client_fs1.start_all_daemons(pullrate=0.005)

    app_names_fs1 = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names_fs1:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs1, test_name, root_test_location, app_name, gtest=True, report_extension=report_extension))
        else:
            create_app(machine_client_fs1, test_name,
                       root_test_location, app_name)

    if not test_app_list:
        logger.error("No gtest app ('main' in filename) was found")

    machine_client_fs1.start_all_apps(pullrate=0.005)

    # Wait for all test apps to complete.
    results = concurrent.futures.wait(
        collect_futures_from_test_apps(test_app_list))
    success = True
    for future in results[0]:
        success &= (future.result() == 0)
    assert success == True, "One or more gtest apps failed"


@pytest.mark.skipif(not test_list, reason="No test in test_list to execute")
@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_BT_SomeIp(test_name,
                       basic_config: BasicConfig,
                       machine_client_fs1: MachineClient,
                       reset_machine_with_arapipcd_fs1,
                       someip_domain_gateway_config: AppConfig):
    """Run BTs with SOME/IP lib mocked."""
    run_single_test(test_name, basic_config, machine_client_fs1, someip_domain_gateway_config)