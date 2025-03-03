import logging
from pytatoo import App, FileInterfaceSsh, MachineClient
from conftest import BasicConfig
from utils import *
import pytest
import concurrent.futures

TEST_TIMEOUT = 300

# list of tests to execute
test_list = [
    'ByteOrder_CT',
    'CfgMapping_CT',
    'ConfigReader_CT',
    'E2E_CT',
    'GeneratorNaming_CT',
    'Proxy_CT',
    'sd_CT',
    'Serialization_Deserialization_CT',
    'S2S_CT',
    'Skeleton_CT',
]

test_with_sd_list = [
    'ara_com_CT'
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/CTs"
test_list = keep_existing(test_list, host_base_path)
test_with_sd_list = keep_existing(test_with_sd_list, host_base_path)


@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_CT_tests(test_name,
                      basic_config: BasicConfig,
                      machine_client_fs1: MachineClient,
                      reset_machine_with_arapipcd_fs1: App
                      ):

    logger = logging.getLogger()
    root_test_location = basic_config.root_test_location
    basic_config.current_test_name = test_name
    test_app_list = []

    if test_name == 'ConfigReader_CT':
        copy_config_flatcfg_files(
            machine_client_fs1, test_name, root_test_location)

    app_names_fs1 = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names_fs1:
        test_app_list.append(create_app(
            machine_client_fs1, test_name, root_test_location, app_name, gtest=True))

    if not test_app_list:
        logger.error("No gtest app ('main' in filename) was found")

    machine_client_fs1.start_all_apps(pullrate=0.005)

    # wait for all test apps to complete. Test passed if all of them exited normally
    results = concurrent.futures.wait(
        collect_futures_from_test_apps(test_app_list))
    success = True
    for future in results[0]:
        success &= (future.result() == 0)

    # check if test was passed for overall pytest result
    assert success == True


@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_with_sd_list)
def test_run_with_sd_CT_tests(test_name,
                              basic_config: BasicConfig,
                              machine_client_fs1: MachineClient,
                              reset_machine_with_arapipcd_fs1: App
                              ):

    logger = logging.getLogger()
    root_test_location = basic_config.root_test_location
    basic_config.current_test_name = test_name
    test_app_list = []

    machine_client_fs1.start_all_daemons(timeout=30)

    app_names_fs1 = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names_fs1:
        test_app_list.append(create_app(
            machine_client_fs1, test_name, root_test_location, app_name, gtest=True, extra_env={'PROCESSIDENTIFIER': 'aaabbb1234'}))

    machine_client_fs1.start_all_apps(pullrate=0.005)

    # wait for all test apps to complete. Test passed if all of them exited normally
    results = concurrent.futures.wait(
        collect_futures_from_test_apps(test_app_list))
    success = True
    for future in results[0]:
        success &= (future.result() == 0)

    # check if test was passed for overall pytest result
    assert success == True
