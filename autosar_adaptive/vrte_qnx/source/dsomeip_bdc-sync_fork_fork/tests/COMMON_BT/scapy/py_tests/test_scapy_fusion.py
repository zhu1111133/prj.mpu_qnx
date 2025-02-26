import pytest

from pytatoo.target.machine_client import MachineClient
from pytatoo.target import App, AppConfig

from .launchers import launch_scapy_fusion
from .utils import *
from utils.cpu_load_utils import *

TEST_TIMEOUT = 300
TP_TEST_TIMEOUT = 1000

test_list = [
    'BT_Dynamic_1_1_RequestResponse_UDP',
    'BT_Dynamic_3_1_RequestResponse_UDP_and_TCP',
    'BT_Dynamic_6_1_SendNotification_UDP',
    'BT_Dynamic_9_1_SendNotification_UDP_TCP',
    'BT_Dynamic_EmptyEvent',
    'BT_Dynamic_All_SD_Phases',
    'BT_Dynamic_Shutdown_Behavior',
    'BT_Dynamic_RequestResponse_MultipleEntries_1',
    'BT_Dynamic_RequestResponse_MultipleEntries_2',
    'BT_Dynamic_RequestResponse_MultipleEntries_3',
    'BT_Dynamic_Packing_Entries_Together',
    'BT_Dynamic_DifferentServices_SameEndpoints',
    'BT_Dynamic_Accumulation_UdpCollectionBufferTimeout',
    'BT_Dynamic_Accumulation_UdpCollectionTrigger',
    'BT_SessionHandling',
    'BT_Dynamic_6_5_SendNotification_UDP_TCP',
    'BT_Dynamic_8_1_SendNotification_UDP_TCP',
    'BT_Static_SameMethodID_DifferentServiceInstanceID',
    'BT_Dynamic_Repetition_Phase_and_PRS_Example',
    'BT_Dynamic_Skip_Repetition_Phase',
    'BT_Dynamic_Identify_The_Right_Event',
    'BT_Dynamic_SubscribeNack',
    'BT_Static_1_1_RequestResponse_UDP',
    'BT_Dynamic_2_1_RequestResponse_TCP',
    'BT_Dynamic_4_1_RequestResponse_UDP_Restart_Offer',
    'BT_Dynamic_StopOfferService',
    'BT_Dynamic_Accumulation_MaxSize',
    'BT_Dynamic_Accumulation_UdpCollectionBufferSizeThreshold',
    'BT_Dynamic_TTL_expire',
    'BT_Dynamic_6_2_SendNotification_TCP',
    'BT_Dynamic_link_down_link_up_reboot_session_id_1',
    'BT_Dynamic_link_up_link_down',
    'BT_Dynamic_Not_Requested_Searching_For_Service',
    'BT_Dynamic_link_down_link_up_TTL',
    'BT_Dynamic_Only_TTL_Configured',
    'BT_Dynamic_Endpoint_Options',
    'BT_Dynamic_Options_and_Entries',
    'BT_Dynamic_MultipleMessage_TCP',
    'BT_BurstSize',
    'BT_Big_Message_TCP_Method'
 ]

tp_test_list = [
    'BT_Dynamic_3_3_Big_TP', 
    'BT_Dynamic_RequestResponse_TP_UDP',
    'BT_Dynamic_6_6_SendNotification_TP',
    'BT_Dynamic_6_6_SendNotification_TP_Duplicate_Segment',
    'BT_Dynamic_WaitTimerForSegmentedData_10s',
    'BT_Dynamic_WaitTimerForSegmentedData_10ms',
    'BT_Dynamic_WaitTimerForSegmentedData_zero',
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BTs_DSOMEIP"
test_list = keep_existing(test_list, host_base_path)
tp_test_list = keep_existing(tp_test_list, host_base_path) 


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
    malloc_stats_file: str,
    cpu_load_fs2,
    os_name_fs2
    # , tcpdump_machine_client_scapy_fs3
):
    launch_scapy_fusion(
        test_name,
        machine_client_scapy_fs1,
        machine_client_fs2,
        someip_domain_gateway_config,
        root_test_location,
        'xml',
        malloc_stats_file,
        cpu_load_fs2,
        os_name_fs2
    )

@pytest.mark.timeout(TP_TEST_TIMEOUT) # for each test
@pytest.mark.parametrize("test_name", tp_test_list)
def test_launch_scapy_fusion_tp_tests(
    test_name,
    machine_client_scapy_fs1: MachineClient,
    remove_scapy_fs1,
    ssh_scapy_fs1,
    machine_client_fs2: MachineClient,
    ssh_fs2,
    kill_apps_and_daemons_restart_arapipcd_fs2: App,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    malloc_stats_file: str,
    cpu_load_fs2,
    os_name_fs2
    # , tcpdump_machine_client_scapy_fs3
):
    launch_scapy_fusion(
        test_name,
        machine_client_scapy_fs1,
        machine_client_fs2,
        someip_domain_gateway_config,
        root_test_location,
        'xml',
        malloc_stats_file,
        cpu_load_fs2,
        os_name_fs2
    )
