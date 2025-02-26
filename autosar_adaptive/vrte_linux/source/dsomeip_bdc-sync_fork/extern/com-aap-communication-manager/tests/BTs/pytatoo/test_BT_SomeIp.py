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
    'BT_Events',                # Marius Weber
    'BT_E2E',                   # Stanislav Brega
    'BT_Fields',                # Armin Frasch
    'BT_GoldenExample',
    'BT_Methods',               # Thomas Mikhael
    'BT_MultiClient',           # Ancuta Paius
    'BT_Restart',
    'BT_ServiceVersioning',
    'BT_SD',                    # Stanislav Brega
    'BT_Types',                 # Thomas Mikhael
    'IT_E2E_Method'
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
# xfail_test_list = keep_existing(xfail_test_list, host_base_path)


def run_single_test(test_name: str, basic_config: BasicConfig,
                    machine_client_fs1: MachineClient,
                    machine_client_fs2: MachineClient,
                    someip_domain_gateway_config: AppConfig,
                    report_extension: str = "xml"):
    """Generic helper function to run a single test."""
    logger = logging.getLogger()
    root_test_location = basic_config.root_test_location
    test_app_list = []
    basic_config.current_test_name = test_name

    copy_config_flatcfg_files(
        machine_client_fs1, test_name, root_test_location)
    copy_config_flatcfg_files(
        machine_client_fs2, test_name, root_test_location)

    create_someip_domain_gateway_daemon(
        machine_client_fs1, someip_domain_gateway_config, test_name, root_test_location)
    create_someip_domain_gateway_daemon(
        machine_client_fs2, someip_domain_gateway_config, test_name, root_test_location)

    machine_client_fs1.start_all_daemons(pullrate=0.005)
    machine_client_fs2.start_all_daemons(pullrate=0.005)

    app_names_fs1 = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names_fs1:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs1, test_name, root_test_location, app_name, gtest=True, report_extension=report_extension))
        else:
            create_app(machine_client_fs1, test_name,
                       root_test_location, app_name)

    app_names_fs2 = find_app_names(test_name, root_test_location, 'FS2')
    for app_name in app_names_fs2:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs2, test_name, root_test_location, app_name, gtest=True, report_extension=report_extension))
        else:
            create_app(machine_client_fs2, test_name,
                       root_test_location, app_name)

    if not test_app_list:
        logger.error("No gtest app ('main' in filename) was found")

    machine_client_fs1.start_all_apps(pullrate=0.005)
    machine_client_fs2.start_all_apps(pullrate=0.005)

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
                       machine_client_fs2: MachineClient,
                       reset_machine_with_arapipcd_fs2,
                       someip_domain_gateway_config: AppConfig,
                       #   , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                       ):
    """Run SOME/IP BTs."""
    run_single_test(test_name, basic_config, machine_client_fs1,
                    machine_client_fs2, someip_domain_gateway_config)


# The following test function is marked as xfail test. This test runner is used for tests which sporadically fail at the moment.
# This is most likely due to time assumptions whithin the tests which are not always met.
# Those tests need to be improved with regards to robustness and stability and can then be added to the normal test runner function.
# The test function is commented out, because it misleadingly shows as 'skipped' in the test reports.
# @pytest.mark.xfail
# @pytest.mark.skipif(not xfail_test_list, reason="No test in xfail_test_list to execute")
# @pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
# @pytest.mark.parametrize("test_name", xfail_test_list)
# def test_run_IT_SomeIp_xfailed(test_name,
#                                basic_config: BasicConfig,
#                                machine_client_fs1: MachineClient,
#                                reset_machine_with_arapipcd_fs1: App,
#                                machine_client_fs2: MachineClient,
#                                reset_machine_with_arapipcd_fs2: App,
#                                someip_domain_gateway_config: AppConfig):
#     """
#     Run SOME/IP BTs (expected to fail).
#     """
#     run_single_test(test_name, basic_config, machine_client_fs1,
#                     machine_client_fs2, someip_domain_gateway_config, "xfailxml")
