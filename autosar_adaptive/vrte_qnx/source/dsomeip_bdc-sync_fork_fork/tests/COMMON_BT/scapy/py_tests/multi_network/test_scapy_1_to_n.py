import pytest

from pytatoo.target.machine_client import MachineClient
from pytatoo.target import App, AppConfig

from enum import Enum
from ..launchers import launch_scapy_radar
from ..utils import *
from utils.cpu_load_utils import *

TEST_TIMEOUT = 300
SSH_CMD = f'sshpass -p root ssh {SSH_IGNORE_KEY}'

test_list = [
    'BT_Dynamic_TCP_Polling',
    'BT_Dynamic_1_to_1',
    'BT_Dynamic_1_to_2',
    'BT_Dynamic_poll_for_sockets',
    'BT_Dynamic_Interface_State',
    'BT_Dynamic_Unicast_Sockets_fail'
]

# These tests have special configuration to start gateway with interface down
tests_that_start_with_interface_down = [
    'BT_Dynamic_Start_Without_Interface',
    'BT_Dynamic_Multicast_Sockets_fail'
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BTs_DSOMEIP"
test_list = keep_existing(test_list, host_base_path)
tests_that_start_with_interface_down = keep_existing(tests_that_start_with_interface_down, host_base_path)

@pytest.mark.timeout(TEST_TIMEOUT) # for each test
@pytest.mark.parametrize("test_name", test_list)
def test_launch_radar_fusion(
    test_name,
    machine_client_scapy_fs2: MachineClient,
    config_network_scapy_fs2,
    remove_scapy_fs2,
    ssh_scapy_fs2,
    machine_client_fs1: MachineClient,
    config_network_fs1,
    kill_apps_and_daemons_restart_arapipcd_fs1: App,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    malloc_stats_file: str,
    cpu_load_fs1: CPULoad,
    os_name_fs1: str
    # , tcpdump_machine_client_scapy_fs3
):
    launch_scapy_radar(
        test_name,
        machine_client_scapy_fs2,
        machine_client_fs1,
        someip_domain_gateway_config,
        root_test_location,
        'xml',
        malloc_stats_file,
        cpu_load_fs1,
        os_name_fs1
    )

class OSName(str, Enum):
    """_summary_ Helper class for identifying the operating system name.
    Reffers to both Linux and QNX operating systems that are used in the project.
    Args:
        str (_type_): Operating system name
        Enum (_type_): Corresponding symbol for OS
    """
    LINUX = 'Linux'
    QNX   = 'QNX'
   
def get_os_name(machine_client: MachineClient) -> OSName:
    stdout, _, _ = machine_client.execute('uname -s')
    return OSName(stdout[0]) if len(stdout) > 0 else None # find out the OS that is used

@pytest.mark.timeout(TEST_TIMEOUT) # for each test
@pytest.mark.parametrize("test_name", tests_that_start_with_interface_down)
def test_launch_with_if_down(
    test_name,
    machine_client_scapy_fs2: MachineClient,
    config_network_scapy_fs2,
    remove_scapy_fs2,
    ssh_scapy_fs2,
    machine_client_fs1: MachineClient,
    config_network_fs1,
    kill_apps_and_daemons_restart_arapipcd_fs1: App,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    malloc_stats_file: str,
    cpu_load_fs1: CPULoad,
    os_name_fs1: str
    # , tcpdump_machine_client_scapy_fs3
):
    logger = logging.getLogger() 
    machine_client = machine_client_fs1
    machine_client_scapy = machine_client_scapy_fs2
    machine_client_fs1.execute("mkdir -p /opt/vrte/core_dump/linux/")
    machine_client_fs1.execute("rm -f /opt/vrte/core_dump/linux/*")
    machine_client_fs1.execute('echo "/opt/vrte/core_dump/linux/core.%e.%p.%h.%t" > /proc/sys/kernel/core_pattern')
    os_name = get_os_name(machine_client) # get the OS name
    if os_name == 'QNX':
        os.system(f'{SSH_CMD} -p 2210 root@localhost ifconfig vt2 10.2.0.1; ifconfig vt2 down')
    else :
        os.system(f'{SSH_CMD} -p 2210 root@localhost ifconfig eth2 down')
    copy_config_flatcfg_files(machine_client_fs1, test_name, root_test_location)
    machine_client.execute(f'echo "*** Malloc stats for {test_name}.radar ***" >> {malloc_stats_file}')
    create_someip_domain_gateway_daemon(machine_client, someip_domain_gateway_config, 'FS1', 'MA1', test_name, root_test_location)
    machine_client.start_all_daemons(pullrate=0.005)
    time.sleep(3)
    create_radar_app(machine_client, 'FS1', test_name, root_test_location)
    machine_client.start_all_apps(pullrate=0.005)
    time.sleep(1)
    
    
    logger.info("Starting scapy")
    scapy_report_name = f'/opt/vrte/results/{test_name}_radar_report.xml'

    scapy_app: App = create_scapy_app(
        machine_client_scapy,
        f'/opt/{root_test_location}/{test_name}/scapy/FS1',
        scapy_report_name
    )
    scapy_app.start()
    time.sleep(10)
    if os_name == 'QNX':
        os.system(f'{SSH_CMD} -p 2210 root@localhost ifconfig vt2 10.2.0.5 up')
    else:
        os.system(f'{SSH_CMD} -p 2210 root@localhost ifconfig eth2 10.2.0.5 up')
    scapy_result = scapy_app.result()
    logger.info('Scapy done')
    assert scapy_result == 0
        
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=test_name, port=2210, os_name=os_name_fs1)    
    os.system("sshpass -p root scp -r -P 2210 root@localhost:/opt/vrte/core_dump/linux/ _test_reports/")
    # Optionally, download parsed JSON configuration. No error if it doesn't exist (not enabled by DUMP_JSON_CONFIG compiler definition).
    os.system(f'sshpass -p "root" scp -P 2210 root@localhost:/opt/vrte/bin/parsed_output.txt ./{test_name}_radar_parsed_output.txt')
