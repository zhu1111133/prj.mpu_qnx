import logging
from pytatoo.target.machine_client import MachineClient
from conftest import BasicConfig
from signal import Signals
from threading import Event
from utils import *
import pytest

TEST_TIMEOUT = 300

# list of tests to execute
test_list = [
    'BT_SD_AppCrash',                    # Tobias Erbshäußer
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = Path("_bt_fs_extra/share/tests/VRTE_BT")
test_list = keep_existing(test_list, host_base_path)


def run_single_test(test_name: str,
                    basic_config: BasicConfig,
                    machine_client_fs1: MachineClient):

    logger = logging.getLogger()

    copy_config_flatcfg_files(basic_config, machine_client_fs1)

    test_app_list = []
    kill_app_list = []

    app_names = find_app_names(basic_config, 'FS1')
    for app_name in app_names:
        app = create_app(basic_config, machine_client_fs1, app_name, gtest="gtest" in app_name)

        if "gtest" in app_name:
            test_app_list.append(app)
        elif "kill" in app_name:
            kill_app_list.append(app)

    if not test_app_list:
        logger.error("No gtest app ('gtest' in filename) was found")
    if not kill_app_list:
        logger.error("No app to kill ('kill' in filename) was found")

    event = Event()

    def test_app_stdout_callback(text: str):
        if "Kill the other app now." in text:
            event.set()

    for test_app in test_app_list:
        test_app.stdout_callback = test_app_stdout_callback

    machine_client_fs1.start_all_daemons(pullrate=0.005)
    machine_client_fs1.start_apps(test_app_list + kill_app_list, pullrate=0.005)

    # Wait until the gtest app tells us to restart the other apps
    event.wait()

    machine_client_fs1.kill_apps(kill_app_list, Signals.SIGKILL)
    machine_client_fs1.start_apps(kill_app_list, pullrate=0.005)

    # Consolidate all exit codes of all gtest applications
    success = True
    for test_app in test_app_list:
        success &= (test_app.result() == 0)

    # check if test was passed for overall pytest result
    assert success == True

    # Kill the open kill application for closing existing ssh-session
    machine_client_fs1.kill_apps(kill_app_list, Signals.SIGKILL)


@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_BT_SD_AppCrash(test_name: str,
                            basic_config: BasicConfig,
                            machine_client_fs1: MachineClient,
                            reset_machine_with_arapipcd_fs1: App
                            # , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                            ):
    """Run SD AppCrash BTs."""
    run_single_test(test_name, basic_config, machine_client_fs1)
