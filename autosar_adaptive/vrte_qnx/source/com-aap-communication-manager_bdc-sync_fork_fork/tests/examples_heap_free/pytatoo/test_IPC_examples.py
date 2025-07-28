#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

import logging
from pytatoo.target.machine_client import MachineClient
from conftest import BasicConfig
from utils import *
import pytest
from pathlib import Path

TEST_TIMEOUT = 300

# list of tests to execute
test_list = [
    'com_example_ipc'
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = Path("_bin/share/tests/examples_heap_free")
test_list = keep_existing(test_list, host_base_path)


def run_single_IPC_example(test_name: str,
                    basic_config: BasicConfig,
                    machine_client_fs1: MachineClient):
    """
    Run a single IPC example 

    Args:
        test_name (str): The name of the test to execute.
        basic_config (BasicConfig): Basic configuration of the whole test/example setup.
                                    Includes information about folder locations.
        machine_client_fs1 (MachineClient): MachineClient instance to operate upon.
    """

    logger = logging.getLogger()

    copy_config_flatcfg_files(basic_config, machine_client_fs1)

    test_app_list = []
    app_names = find_app_names(basic_config, 'FS1')
    for app_name in app_names:
        if "gtest" in app_name:
            test_app_list.append(create_app(
                basic_config, machine_client_fs1, app_name, gtest=True))
        else:
            create_app(basic_config, machine_client_fs1, app_name)

    machine_client_fs1.start_all_daemons(pullrate=0.005)
    machine_client_fs1.start_all_apps(pullrate=0.005)

    # current logic: Proxy exits with return code 0 --> Kill Skeleton app
    for app in machine_client_fs1.apps:
        if "proxy" in app.name:
            assert app.result() == 0
            machine_client_fs1.kill_all_apps()


@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_IPC_examples(test_name: str,
                    basic_config: BasicConfig,
                    machine_client_fs1: MachineClient,
                    reset_machine_with_arapipcd_fs1: App
                    # , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                    ):
    """
    Run multiple IPC examples based on the pytest parameter test_name.
    """
    run_single_IPC_example(test_name, basic_config, machine_client_fs1)
