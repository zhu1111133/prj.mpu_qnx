import pytest
from pytatoo.target.machine_client import MachineClient
from pytatoo.target import App, AppConfig

from .launchers import launch_scapy_fusion
from .utils import *

TEST_TIMEOUT = 300

test_list = [
    'SOMEIPSRV_SETUP_01',
    'SOMEIPSRV_FORMAT_01',
    'SOMEIPSRV_FORMAT_03',
    'SOMEIPSRV_OPTIONS_01',
    'SOMEIPSRV_OPTIONS_02',
    'SOMEIPSRV_ONWIRE_02',
    'SOMEIPSRV_ONWIRE_03',
    'SOMEIPSRV_RPC_02',
    'SOMEIP_ETS_03',
    'SOMEIP_ETS_05',
 ]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/TC8"
test_list = keep_existing(test_list, host_base_path)

@pytest.mark.timeout(TEST_TIMEOUT) # for each test
@pytest.mark.parametrize("test_name", test_list)
def test_launch_scapy_fusion(
    test_name,
    machine_client_scapy_fs1: MachineClient,
    remove_scapy_fs1,
    ssh_scapy_fs1,
    machine_client_fs2: MachineClient,
    ssh_fs2,
    kill_apps_and_daemons_restart_arapipcd_fs2: App,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    malloc_stats_file: str
    #, tcpdump_machine_client_scapy_fs3
):
    launch_scapy_fusion(
        test_name,
        machine_client_scapy_fs1,
        machine_client_fs2,
        someip_domain_gateway_config,
        root_test_location,
        'xml',
        malloc_stats_file
    )

