import logging
from pytatoo.target.machine_client import MachineClient
from pytatoo.target.app import App
from conftest import BasicConfig
from utils import *
import pytest
from pathlib import Path

TEST_TIMEOUT = 300


# list of tests to execute
test_list = [
    'BT_App_error',             # Marius Weber
    'BT_AraPipcDaemonLimits',   # Theodora Roseti
    'BT_Events',                # Marius Weber
    'BT_E2E',                   # Stanislav Brega
    'BT_Fields',                # Armin Frasch
    'BT_GoldenExample',
    'BT_InstanceSpecifierStability_cfg_1', # Georg Rammé
    'BT_InstanceSpecifierStability_cfg_2', # Georg Rammé
    'BT_InstanceSpecifierStability_cfg_3', # Georg Rammé
    'BT_ListenerThreadPool',    # Simon Mogosan
    'BT_Methods',               # Thomas Mikhael
    'BT_MultiClient',           # Ancuta Paius
    'BT_MultipleDeployments',
    'BT_Restart',
    'BT_ServiceVersioning',
    'BT_SD',                    # Stanislav Brega
    'BT_Types',                 # Thomas Mikhael
    'IT_E2E_Method'
 ]


# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = Path("_bt_fs_extra/share/tests/VRTE_BT")
test_list = keep_existing(test_list, host_base_path)

def configure_machine(test_apps, app_names, basic_config: BasicConfig, machine_fs, someip_domain_gateway_config, report_extension):
    if len(app_names) > 0:
        copy_config_flatcfg_files(basic_config, machine_fs)
        create_someip_domain_gateway_daemon(basic_config, machine_fs, someip_domain_gateway_config)
        
        for app_name in app_names:
            if "gtest" in app_name:
                test_apps.append(create_app(
                    basic_config, machine_fs, app_name, gtest=True, report_extension=report_extension))
            else:
                create_app(basic_config, machine_fs, app_name)

def run_single_test(test_name: str, basic_config: BasicConfig,
                    machine_client_fs1: MachineClient,
                    machine_client_fs2: MachineClient,
                    someip_domain_gateway_config: AppConfig,
                    report_extension: str = "xml"):
    """Generic helper function to run a single test."""
    logger = logging.getLogger()
    test_app_list = []

    app_names_fs1 = find_app_names(basic_config, 'FS1')
    app_names_fs2 = find_app_names(basic_config, 'FS2')

    configure_machine(test_app_list, app_names_fs1, basic_config, machine_client_fs1, 
                      someip_domain_gateway_config, report_extension)
    configure_machine(test_app_list, app_names_fs2, basic_config, machine_client_fs2, 
                      someip_domain_gateway_config, report_extension)

    if not test_app_list:
        logger.error("No gtest app ('gtest' in filename) was found")

    machine_client_fs1.start_all_daemons(pullrate=0.005)
    machine_client_fs2.start_all_daemons(pullrate=0.005)
    machine_client_fs1.start_all_apps(pullrate=0.005)
    machine_client_fs2.start_all_apps(pullrate=0.005)

    # Consolidate all exit codes of all gtest applications
    success = True
    for test_app in test_app_list:
        success &= (test_app.result() == 0)
    
    # check if test was passed for overall pytest result
    assert success == True


@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_BT_SomeIp(test_name,
                       basic_config: BasicConfig,
                       machine_client_fs1: MachineClient,
                       reset_machine_with_arapipcd_fs1,
                       machine_client_fs2: MachineClient,
                       reset_machine_with_arapipcd_fs2,
                       someip_domain_gateway_config: AppConfig,
                       # , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                       ):
    """Run SOME/IP BTs."""
    run_single_test(test_name, basic_config, machine_client_fs1,
                    machine_client_fs2, someip_domain_gateway_config)
