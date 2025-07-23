import pytest

from pytatoo.machine_client import MachineClient
from pytatoo.app import App
from pytatoo.app_config import AppConfig

from ..launchers import launch_scapy_fusion
from ..utils import *

TEST_TIMEOUT = 650

test_list = [
    'BT_Dynamic_3_3_Big_TP', 
    'BT_Dynamic_RequestResponse_TP_UDP',
    'BT_Dynamic_6_6_SendNotification_TP',
 ]


# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BTs_DSOMEIP"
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
    root_test_location: str
    # , tcpdump_machine_client_scapy_fs3
):
    launch_scapy_fusion(
        test_name,
        machine_client_scapy_fs1,
        machine_client_fs2,
        someip_domain_gateway_config,
        root_test_location,
        'xml'
    )