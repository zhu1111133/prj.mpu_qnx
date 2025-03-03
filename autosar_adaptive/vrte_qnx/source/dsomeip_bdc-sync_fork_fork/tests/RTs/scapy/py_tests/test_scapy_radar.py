import pytest

from pytatoo.target import App, AppConfig
from pytatoo.target.machine_client import MachineClient

from .launchers import launch_scapy_radar
from .utils import *

TEST_TIMEOUT = 400

test_list = [
    'RT_SendNotification_Immediately'
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/RTs"
test_list = keep_existing(test_list, host_base_path)


@pytest.mark.timeout(TEST_TIMEOUT) # for each test
@pytest.mark.parametrize("test_name", test_list)
def test_launch_scapy_radar(
    test_name,
    machine_client_scapy_fs2: MachineClient,
    remove_scapy_fs2,
    ssh_scapy_fs2,
    machine_client_fs1: MachineClient,
    ssh_fs1,
    kill_apps_and_daemons_restart_arapipcd_fs1: App,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str
    # , tcpdump_machine_client_scapy_fs3
):
    launch_scapy_radar(
        test_name,
        machine_client_scapy_fs2,
        machine_client_fs1,
        someip_domain_gateway_config,
        root_test_location,
        'xml'
    )
