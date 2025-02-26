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
    'IT_IPC_NO_SIPCFG'
]

# list of tests which sporadically fail, but are executed as xfail tests anyway
xfail_tests = [
    'IT_IPC_event',
    'IT_IPC'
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
def test_run_IT_IPC(test_name,
                    machine_config_fs1,
                    machine_client_fs1: MachineClient,
                    arapipcd_config,
                    root_test_location):

    logger = logging.getLogger()

    machine_client_fs1.daemons = []
    machine_client_fs1.apps = []

    test_app_list = []

    copy_config_flatcfg_files(
        machine_client_fs1, test_name, root_test_location)

    create_arapipcd_daemon(machine_client_fs1, arapipcd_config)
    machine_client_fs1.start_all_daemons()
    time.sleep(2)

    app_names = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs1, test_name, root_test_location, 'FS1', app_name, gtest=True))
        else:
            create_app(machine_client_fs1, test_name,
                       root_test_location, 'FS1', app_name)

    if not test_app_list:
        logger.error("No gtest app ('main' in filename) was found")

    machine_client_fs1.start_all_apps()

    # wait for all test apps to complete. Test passed if all of them exited normally
    results = concurrent.futures.wait(
        collect_futures_from_test_apps(test_app_list))
    success = True
    for future in results[0]:
        success &= (future.result() == 0)

    machine_client_fs1.kill_all_apps(signal=signal.Signals.SIGKILL)
    machine_client_fs1.kill_all_daemons(signal=signal.Signals.SIGTERM)
    time.sleep(2)

    logger.info(
        f'Downloading report file to _test_reports/_bt_reports')
    ssh = FileInterfaceSsh(machine_config_fs1)
    for test_app in test_app_list:
        ssh.download(
            f'/opt/vrte/share/tests/{root_test_location}/results/{test_name}_[{test_app.name}]_report.xml', './_test_reports/_bt_reports/')
    ssh.close()

    # check if test was passed for overall pytest result
    assert success == True


@pytest.mark.xfail
@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", xfail_tests)
def test_run_IT_IPC_xfailed(test_name,
                            machine_config_fs1,
                            machine_client_fs1: MachineClient,
                            arapipcd_config,
                            root_test_location,
                            xfailed_extension):

    logger = logging.getLogger()

    machine_client_fs1.daemons = []
    machine_client_fs1.apps = []

    test_app_list = []

    copy_config_flatcfg_files(
        machine_client_fs1, test_name, root_test_location)

    create_arapipcd_daemon(machine_client_fs1, arapipcd_config)
    machine_client_fs1.start_all_daemons()
    time.sleep(2)

    app_names = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs1, test_name, root_test_location, 'FS1', app_name, gtest=True, report_extension=xfailed_extension))
        else:
            create_app(machine_client_fs1, test_name,
                       root_test_location, 'FS1', app_name)

    if not test_app_list:
        logger.error("No gtest app ('main' in filename) was found")

    machine_client_fs1.start_all_apps()

    # wait for all test apps to complete. Test passed if all of them exited normally
    results = concurrent.futures.wait(
        collect_futures_from_test_apps(test_app_list))
    success = True
    for future in results[0]:
        success &= (future.result() == 0)

    machine_client_fs1.kill_all_apps(signal=signal.Signals.SIGKILL)
    machine_client_fs1.kill_all_daemons(signal=signal.Signals.SIGTERM)
    time.sleep(2)

    logger.info(
        f'Downloading report file to _test_reports/_bt_reports')
    ssh = FileInterfaceSsh(machine_config_fs1)
    for test_app in test_app_list:
        ssh.download(
            f'/opt/vrte/share/tests/{root_test_location}/results/{test_name}_[{test_app.name}]_report.{xfailed_extension}', './_test_reports/_bt_reports/')
    ssh.close()

    # check if test was passed for overall pytest result
    assert success == True
