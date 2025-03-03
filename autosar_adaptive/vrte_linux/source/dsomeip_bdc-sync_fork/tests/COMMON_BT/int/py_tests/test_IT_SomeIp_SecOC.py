import logging
from sys import stdout
from unicodedata import name
import paramiko
from pytatoo import App, AppConfig, AppState, FileInterfaceSsh, MachineClient
from pathlib import Path
import time
import copy
import signal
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
]

xfail_tests = [
]


# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BTs"
test_list = [test_name for test_name in test_list if os.path.exists(
    os.path.join(host_base_path, test_name))]
xfail_tests = [test_name for test_name in xfail_tests if os.path.exists(
    os.path.join(host_base_path, test_name))]


@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_IT_SomeIp_SecOC(test_name,
                             machine_config_fs1: AppConfig,
                             machine_client_fs1: MachineClient,
                             ssh_fs1: FileInterfaceSsh,
                             kill_apps_and_daemons_fs1,
                             machine_config_fs2: AppConfig,
                             machine_client_fs2: MachineClient,
                             ssh_fs2: FileInterfaceSsh,
                             kill_apps_and_daemons_fs2,
                             arapipcd_config: AppConfig,
                             someip_domain_gateway_config: AppConfig,
                             root_test_location,
                             crypto_daemon_config: AppConfig
                             #   , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                             ):

    logger = logging.getLogger()

    test_app_list = []

    copy_config_flatcfg_files(
        machine_client_fs1, test_name, root_test_location)
    copy_config_flatcfg_files(
        machine_client_fs2, test_name, root_test_location)

    arapipcd_fs1 = create_arapipcd_daemon(machine_client_fs1, arapipcd_config)
    arapipcd_fs2 = create_arapipcd_daemon(machine_client_fs2, arapipcd_config)

    someip_domain_gateway_fs1 = create_someip_domain_gateway_daemon(
        machine_client_fs1, someip_domain_gateway_config, 'FS1', test_name, root_test_location)
    someip_domain_gateway_fs2 = create_someip_domain_gateway_daemon(
        machine_client_fs2, someip_domain_gateway_config, 'FS2', test_name, root_test_location)

    crypto_daemon_fs1 = create_crypto_daemon_daemon(
        machine_client_fs1, crypto_daemon_config)
    crypto_daemon_fs2 = create_crypto_daemon_daemon(
        machine_client_fs2, crypto_daemon_config)

    machine_client_fs1.start_all_daemons(timeout=30)
    machine_client_fs2.start_all_daemons(timeout=30)
    time.sleep(2)

    app_names_fs1 = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names_fs1:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs1, test_name, root_test_location, 'FS1', app_name, gtest=True))
        else:
            create_app(machine_client_fs1, test_name,
                       root_test_location, 'FS1', app_name)

    app_names_fs2 = find_app_names(test_name, root_test_location, 'FS2')
    for app_name in app_names_fs2:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs2, test_name, root_test_location, 'FS2', app_name, gtest=True))
        else:
            create_app(machine_client_fs2, test_name,
                       root_test_location, 'FS2', app_name)

    if not test_app_list:
        logger.error("No gtest app ('main' in filename) was found")

    machine_client_fs1.start_all_apps()
    machine_client_fs2.start_all_apps()

    # wait for all test apps to complete. Test passed if all of them exited normally
    results = concurrent.futures.wait(
        collect_futures_from_test_apps(test_app_list))
    success = True
    for future in results[0]:
        success &= (future.result() == 0)

    time.sleep(2)

    # check if test was passed for overall pytest result
    assert success == True


# The following test function is marked as xfail test. This test runner is used for tests which sporadically fail at the moment.
# This is most likely due to time assumptions whithin the tests which are not always met.
# Those tests need to be improved with regards to robustness and stability and can then be added to the normal test runner function.

@pytest.mark.xfail
@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", xfail_tests)
def test_run_IT_SomeIp_SecOC_xfailed(test_name,
                                     machine_config_fs1: AppConfig,
                                     machine_client_fs1: MachineClient,
                                     ssh_fs1: FileInterfaceSsh,
                                     kill_apps_and_daemons_fs1,
                                     machine_config_fs2: AppConfig,
                                     machine_client_fs2: MachineClient,
                                     ssh_fs2: FileInterfaceSsh,
                                     kill_apps_and_daemons_fs2,
                                     arapipcd_config: AppConfig,
                                     someip_domain_gateway_config: AppConfig,
                                     root_test_location,
                                     crypto_daemon_config: AppConfig,
                                     xfailed_extension
                                     #   , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                                     ):

    logger = logging.getLogger()

    test_app_list = []

    copy_config_flatcfg_files(
        machine_client_fs1, test_name, root_test_location)
    copy_config_flatcfg_files(
        machine_client_fs2, test_name, root_test_location)

    arapipcd_fs1 = create_arapipcd_daemon(machine_client_fs1, arapipcd_config)
    arapipcd_fs2 = create_arapipcd_daemon(machine_client_fs2, arapipcd_config)

    someip_domain_gateway_fs1 = create_someip_domain_gateway_daemon(
        machine_client_fs1, someip_domain_gateway_config, 'FS1', test_name, root_test_location)
    someip_domain_gateway_fs2 = create_someip_domain_gateway_daemon(
        machine_client_fs2, someip_domain_gateway_config, 'FS2', test_name, root_test_location)

    crypto_daemon_fs1 = create_crypto_daemon_daemon(
        machine_client_fs1, crypto_daemon_config)
    crypto_daemon_fs2 = create_crypto_daemon_daemon(
        machine_client_fs2, crypto_daemon_config)

    machine_client_fs1.start_all_daemons(timeout=30)
    machine_client_fs2.start_all_daemons(timeout=30)
    time.sleep(2)

    app_names_fs1 = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names_fs1:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs1, test_name, root_test_location, 'FS1', app_name, gtest=True, report_extension=xfailed_extension))
        else:
            create_app(machine_client_fs1, test_name,
                       root_test_location, 'FS1', app_name)

    app_names_fs2 = find_app_names(test_name, root_test_location, 'FS2')
    for app_name in app_names_fs2:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs2, test_name, root_test_location, 'FS2', app_name, gtest=True, report_extension=xfailed_extension))
        else:
            create_app(machine_client_fs2, test_name,
                       root_test_location, 'FS2', app_name)

    if not test_app_list:
        logger.error("No gtest app ('main' in filename) was found")

    machine_client_fs1.start_all_apps()
    machine_client_fs2.start_all_apps()

    # wait for all test apps to complete. Test passed if all of them exited normally
    results = concurrent.futures.wait(
        collect_futures_from_test_apps(test_app_list))
    success = True
    for future in results[0]:
        success &= (future.result() == 0)

    time.sleep(2)

    # check if test was passed for overall pytest result
    assert success == True
