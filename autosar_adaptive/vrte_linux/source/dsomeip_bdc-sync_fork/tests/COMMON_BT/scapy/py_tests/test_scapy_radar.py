import pytest

from pytatoo.machine_client import MachineClient
from pytatoo.app import App
from pytatoo.app_config import AppConfig
from pytatoo.file_interface_ssh import FileInterfaceSsh

from .launchers import launch_scapy_radar
from .utils import *

TEST_TIMEOUT = 300

test_list = [
    'BT_Dynamic_1_1_RequestResponse_UDP',
    'BT_Dynamic_2_1_RequestResponse_TCP',
    'BT_Dynamic_3_1_RequestResponse_UDP_and_TCP',
    'BT_Dynamic_6_2_SendNotification_TCP',
    'BT_Dynamic_6_5_SendNotification_UDP_TCP',
    'BT_Dynamic_8_1_SendNotification_UDP_TCP',
    'BT_Dynamic_9_1_SendNotification_UDP_TCP',
    'BT_Dynamic_Packing_Entries_Together',
    'BT_Dynamic_DifferentServices_SameEndpoints',
    'BT_Dynamic_Endpoint_Options',
    'BT_SessionHandling',
    'BT_Dynamic_6_6_SendNotification_TP',
    'BT_Dynamic_EmptyEvent',
    'BT_Static_SameMethodID_DifferentServiceInstanceID',
    'BT_Dynamic_RequestResponse_TP_UDP',
    'BT_Dynamic_RequestResponse_ConsecutiveTP_UDP',
    'BT_Dynamic_RequestResponse_BoundaryTP_UDP',
    'BT_Dynamic_SubscribeNack',
    'BT_Dynamic_4_1_RequestResponse_UDP_Restart_Offer',
    'BT_Dynamic_Change_System_Time',
    'BT_Dynamic_TTL_expire',
    'BT_Static_1_1_RequestResponse_UDP',
    'BT_Dynamic_Repetition_Phase_and_PRS_Example',
    'BT_Dynamic_Scapy_Serialization',
    'BT_Dynamic_Skip_Repetition_Phase',
    'BT_Dynamic_StopOfferService',
    'BT_Dynamic_ErrorHandlingMessageSize',
    'BT_Dynamic_MultiEntry',
    'BT_Dynamic_link_up_link_down',
    'BT_Dynamic_Accumulation_UdpCollectionBufferSizeThreshold',
    'BT_Dynamic_Accumulation_MaxSize',
    'BT_Dynamic_Accumulation_UdpCollectionBufferTimeout',
    'BT_Dynamic_link_down_link_up_reboot_session_id_1',
    'BT_Dynamic_Accumulation_UdpCollectionTrigger',
    'BT_Dynamic_6_1_SendNotification_UDP',
    'BT_Dynamic_Options_and_Entries',
    'BT_Dynamic_Shutdown_Behavior',
    'BT_Dynamic_3_3_Big_TP',
    'BT_Dynamic_SendNotification_Fail_When_TTL_Expire',
    'BT_Dynamic_All_SD_Phases',
    'BT_Dynamic_TCP_KeepAlive'
]

# These sporadically fail
xfail_list = [
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BTs_DSOMEIP"
test_list = keep_existing(test_list, host_base_path)
xfail_list = keep_existing(xfail_list, host_base_path)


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


@pytest.mark.xfail
@pytest.mark.timeout(TEST_TIMEOUT) # for each test
@pytest.mark.parametrize("test_name", xfail_list)
def test_launch_scapy_radar_xfailed(
    test_name,
    machine_client_scapy_fs2: MachineClient,
    remove_scapy_fs2,
    ssh_scapy_fs2,
    machine_client_fs1: MachineClient,
    ssh_fs1,
    kill_apps_and_daemons_restart_arapipcd_fs1: App,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    xfailed_extension
    # , tcpdump_machine_client_scapy_fs3
):
    launch_scapy_radar(
        test_name,
        machine_client_scapy_fs2,
        machine_client_fs1,
        someip_domain_gateway_config,
        root_test_location,
        xfailed_extension
    )
