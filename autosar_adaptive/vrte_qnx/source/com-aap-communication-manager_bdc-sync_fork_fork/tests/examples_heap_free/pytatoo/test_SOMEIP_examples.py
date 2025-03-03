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
    'com_example_e2e',
    'com_example_s2s',
    'com_example_someip'
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = Path("_bin/share/tests/examples_heap_free")
test_list = keep_existing(test_list, host_base_path)

def configure_machine(app_names, basic_config: BasicConfig, machine_fs, someip_domain_gateway_config, report_extension):
    if len(app_names) > 0:
        copy_config_flatcfg_files(basic_config, machine_fs)
        create_someip_domain_gateway_daemon(basic_config, machine_fs, someip_domain_gateway_config)
        
        for app_name in app_names:
            create_app(basic_config, machine_fs, app_name)

def run_single_test(test_name: str, basic_config: BasicConfig,
                    machine_client_fs1: MachineClient,
                    machine_client_fs2: MachineClient,
                    someip_domain_gateway_config: AppConfig,
                    report_extension: str = "xml"):
    """Generic helper function to run a single test."""
    logger = logging.getLogger()

    app_names_fs1 = find_app_names(basic_config, 'FS1')
    app_names_fs2 = find_app_names(basic_config, 'FS2')

    configure_machine(app_names_fs1, basic_config, machine_client_fs1, 
                      someip_domain_gateway_config, report_extension)
    configure_machine(app_names_fs2, basic_config, machine_client_fs2, 
                      someip_domain_gateway_config, report_extension)

    machine_client_fs1.start_all_daemons(pullrate=0.005)
    machine_client_fs2.start_all_daemons(pullrate=0.005)
    machine_client_fs1.start_all_apps(pullrate=0.005)
    machine_client_fs2.start_all_apps(pullrate=0.005)

    # current logic: Proxy exits with return code 0 --> Kill Skeleton app
    for app in machine_client_fs1.apps:
        if "proxy" in app.name:
            assert app.result() == 0
            machine_client_fs2.kill_all_apps()


@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_SOMEIP_examples(test_name,
                       basic_config: BasicConfig,
                       machine_client_fs1: MachineClient,
                       reset_machine_with_arapipcd_fs1,
                       machine_client_fs2: MachineClient,
                       reset_machine_with_arapipcd_fs2,
                       someip_domain_gateway_config: AppConfig,
                       # , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                       ):
    """Run SOME/IP tests."""
    run_single_test(test_name, basic_config, machine_client_fs1,
                    machine_client_fs2, someip_domain_gateway_config)
