import logging
from pytatoo import AppConfig, FileInterfaceSsh, MachineClient
import time
from utils import *
import pytest
import concurrent.futures

###################################################
# Currently no tests with 3 machines present
###################################################


TEST_TIMEOUT = 300

# Test re-work instruction to determine test responsibility:
# If you have re-worked a test and improved test stability to be run in the pipeline,
# please mention your name after the test in the test_list. Before someone else
# moves this test to the xfail list (expected to fail) due to some observed error, you
# shall be contacted first, since this error might not be sporadic but actually a bug.

# list of tests to execute
test_list = []

# list of tests which always or sporadically fail, but are executed as xfail tests anyway
xfail_tests = []

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BTs"
test_list = keep_existing(test_list, host_base_path)
xfail_tests = keep_existing(xfail_tests, host_base_path)


@pytest.mark.skipif(not test_list, reason="No test in test_list to execute")
@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_BT_SomeIp_3machines(test_name,
                                 machine_client_fs1: MachineClient,
                                 ssh_fs1: FileInterfaceSsh,
                                 reset_machine_with_arapipcd_fs1: App,
                                 machine_client_fs2: MachineClient,
                                 ssh_fs2: FileInterfaceSsh,
                                 reset_machine_with_arapipcd_fs2: App,
                                 machine_client_fs3: MachineClient,
                                 ssh_fs3: FileInterfaceSsh,
                                 reset_machine_with_arapipcd_fs3: App,
                                 someip_domain_gateway_config: AppConfig,
                                 root_test_location
                                 #   , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                                 ):

    logger = logging.getLogger()

    test_app_list = []

    copy_config_flatcfg_files(
        machine_client_fs1, test_name, root_test_location)
    copy_config_flatcfg_files(
        machine_client_fs2, test_name, root_test_location)
    copy_config_flatcfg_files(
        machine_client_fs3, test_name, root_test_location)

    someip_domain_gateway_fs1 = create_someip_domain_gateway_daemon(
        machine_client_fs1, someip_domain_gateway_config, test_name, root_test_location)
    someip_domain_gateway_fs2 = create_someip_domain_gateway_daemon(
        machine_client_fs2, someip_domain_gateway_config, test_name, root_test_location)
    someip_domain_gateway_fs3 = create_someip_domain_gateway_daemon(
        machine_client_fs3, someip_domain_gateway_config, 'FS3', test_name, root_test_location)

    machine_client_fs1.start_all_daemons(timeout=30)
    machine_client_fs2.start_all_daemons(timeout=30)
    machine_client_fs3.start_all_daemons(timeout=30)

    app_names_fs1 = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names_fs1:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs1, test_name, root_test_location, app_name, gtest=True))
        else:
            create_app(machine_client_fs1, test_name,
                       root_test_location, app_name)

    app_names_fs2 = find_app_names(test_name, root_test_location, 'FS2')
    for app_name in app_names_fs2:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs2, test_name, root_test_location, app_name, gtest=True))
        else:
            create_app(machine_client_fs2, test_name,
                       root_test_location, app_name)

    app_names_fs3 = find_app_names(test_name, root_test_location, 'FS3')
    for app_name in app_names_fs3:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs3, test_name, root_test_location, 'FS3', app_name, gtest=True))
        else:
            create_app(machine_client_fs3, test_name,
                       root_test_location, 'FS3', app_name)

    if not test_app_list:
        logger.error("No gtest app ('main' in filename) was found")

    machine_client_fs3.start_all_apps(pullrate=0.005)
    machine_client_fs2.start_all_apps(pullrate=0.005)
    machine_client_fs1.start_all_apps(pullrate=0.005)

    # wait for all test apps to complete. Test passed if all of them exited normally
    results = concurrent.futures.wait(
        collect_futures_from_test_apps(test_app_list))
    success = True
    for future in results[0]:
        success &= (future.result() == 0)

    # check if test was passed for overall pytest result
    assert success == True


# The following test function is marked as xfail test. This test runner is used for tests which sporadically fail at the moment.
# This is most likely due to time assumptions whithin the tests which are not always met.
# Those tests need to be improved with regards to robustness and stability and can then be added to the normal test runner function.
@pytest.mark.xfail
@pytest.mark.skipif(not xfail_tests, reason="No test in xfail_tests to execute")
@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", xfail_tests)
def test_run_BT_SomeIp_3machines_xfailed(test_name,
                                         machine_client_fs1: MachineClient,
                                         ssh_fs1: FileInterfaceSsh,
                                         reset_machine_with_arapipcd_fs1: App,
                                         machine_client_fs2: MachineClient,
                                         ssh_fs2: FileInterfaceSsh,
                                         reset_machine_with_arapipcd_fs2: App,
                                         machine_client_fs3: MachineClient,
                                         ssh_fs3: FileInterfaceSsh,
                                         reset_machine_with_arapipcd_fs3: App,
                                         someip_domain_gateway_config: AppConfig,
                                         root_test_location,
                                         xfailed_extension
                                         #   , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                                         ):

    logger = logging.getLogger()

    test_app_list = []

    copy_config_flatcfg_files(
        machine_client_fs1, test_name, root_test_location)
    copy_config_flatcfg_files(
        machine_client_fs2, test_name, root_test_location)
    copy_config_flatcfg_files(
        machine_client_fs3, test_name, root_test_location)

    someip_domain_gateway_fs1 = create_someip_domain_gateway_daemon(
        machine_client_fs1, someip_domain_gateway_config, test_name, root_test_location)
    someip_domain_gateway_fs2 = create_someip_domain_gateway_daemon(
        machine_client_fs2, someip_domain_gateway_config, test_name, root_test_location)
    someip_domain_gateway_fs3 = create_someip_domain_gateway_daemon(
        machine_client_fs3, someip_domain_gateway_config, 'FS3', test_name, root_test_location)

    machine_client_fs1.start_all_daemons(pullrate=0.005)
    machine_client_fs2.start_all_daemons(pullrate=0.005)
    machine_client_fs3.start_all_daemons(pullrate=0.005)

    app_names_fs1 = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names_fs1:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs1, test_name, root_test_location, app_name, gtest=True, report_extension=xfailed_extension))
        else:
            create_app(machine_client_fs1, test_name,
                       root_test_location, app_name)

    app_names_fs2 = find_app_names(test_name, root_test_location, 'FS2')
    for app_name in app_names_fs2:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs2, test_name, root_test_location, app_name, gtest=True, report_extension=xfailed_extension))
        else:
            create_app(machine_client_fs2, test_name,
                       root_test_location, app_name)

    app_names_fs3 = find_app_names(test_name, root_test_location, 'FS3')
    for app_name in app_names_fs3:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs3, test_name, root_test_location, 'FS3', app_name, gtest=True, report_extension=xfailed_extension))
        else:
            create_app(machine_client_fs3, test_name,
                       root_test_location, 'FS3', app_name)

    if not test_app_list:
        logger.error("No gtest app ('main' in filename) was found")

    machine_client_fs3.start_all_apps(pullrate=0.005)
    machine_client_fs2.start_all_apps(pullrate=0.005)
    machine_client_fs1.start_all_apps(pullrate=0.005)

    # wait for all test apps to complete. Test passed if all of them exited normally
    results = concurrent.futures.wait(
        collect_futures_from_test_apps(test_app_list))
    success = True
    for future in results[0]:
        success &= (future.result() == 0)

    # check if test was passed for overall pytest result
    assert success == True
