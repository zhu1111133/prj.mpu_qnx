# © 2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation

# -------------------------------------------------------------------------
# Test Case: Check that no heap memory is used in certain situations.
#
# General information:
# An instrumented arapipcd is executed in certain scenarios. Memory 
# allocations are identified on the heap. Finally, they receive a 
# report of whether there were heap allocation in certain scenarios.
# The test environment is as follows. There are two applications, 
# the skeleton and the proxy. Both are specifically started and 
# ended in the scenarios.
#
# Test Steps: The following scenarios are investigated.
# 1. The skeleton- and proxy-applications are started.
# 2. The skeleton-application is killed and then restarted.
# 3. The proxy-application is killed and then restarted.
# 4. The skeleton- and proxy-applications are killed both.
#
# Expected behavior:
# In no scenario heap memory was allocated.
# -------------------------------------------------------------------------

import logging
from pytatoo.target.machine_client import MachineClient
from conftest import BasicConfig
from signal import Signals
from threading import Event
from utils import *
import pytest
from pathlib import Path

TEST_TIMEOUT = 300

# list of tests to execute
test_list = [
    'com_example_arapipcd'
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = Path("_bin/share/tests/examples_heap_free")
test_list = keep_existing(test_list, host_base_path)


def run_single_arapipcd_example(test_name: str,
                    basic_config: BasicConfig,
                    machine_client_fs1: MachineClient):
    logger = logging.getLogger()

    copy_config_flatcfg_files(basic_config, machine_client_fs1)

    app_names = find_app_names(basic_config, 'FS1')
    proxy_app = None
    skeleton_app = None

    for app_name in app_names:
        app = create_app(basic_config, machine_client_fs1, app_name)

        if "proxy" in app_name:
            proxy_app = app
        elif "skeleton" in app_name:
            skeleton_app = app

    event = Event()

    def proxy_app_stdout_callback(text: str):
        if ("Called inc method with parameter value 0 and received return value 1." in text or 
            "Called inc method with parameter value 4 and received return value 5." in text):
            event.set()

    proxy_app.stdout_callback = proxy_app_stdout_callback

    machine_client_fs1.start_all_daemons()
    machine_client_fs1.start_all_apps()

    # Wait until the proxy app has at least once successfully called the inc
    # method
    event.wait()
    event.clear()

    # Terminate the skeleton app and restart it afterwards
    machine_client_fs1.kill_apps([skeleton_app], Signals.SIGKILL)
    machine_client_fs1.start_apps([skeleton_app])

    # Wait until the proxy app has made some more successfully calls to the inc
    # method
    event.wait()

    # Terminate the proxy app and restart it afterwards
    machine_client_fs1.kill_apps([proxy_app], Signals.SIGKILL)
    machine_client_fs1.start_apps([proxy_app])

    # Proxy exits with return code 0 --> Kill Skeleton app
    assert proxy_app.result() == 0
    machine_client_fs1.kill_all_apps()


@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_arapipcd_examples(test_name: str,
                    basic_config: BasicConfig,
                    machine_client_fs1: MachineClient,
                    reset_machine_with_arapipcd_fs1: App
                    # , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                    ):
    """Run IPC BTs."""
    run_single_arapipcd_example(test_name, basic_config, machine_client_fs1)
