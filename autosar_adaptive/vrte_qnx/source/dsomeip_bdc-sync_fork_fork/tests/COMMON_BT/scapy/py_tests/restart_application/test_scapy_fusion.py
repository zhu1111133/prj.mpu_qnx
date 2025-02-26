import pytest
from pytatoo.target.machine_client import MachineClient
from pytatoo.target import App, AppConfig
from ..launchers import launch_scapy_fusion
from ..utils import *
from enum import Enum
# Common network settings for radar/fusion
import logging
from utils import client_sock_utils
from utils.cpu_load_utils import *
from ..utils import *

TEST_TIMEOUT = 200

test_list = [
    'BT_Dynamic_Restart_Application',
]

# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BTs_DSOMEIP"
test_list = keep_existing(test_list, host_base_path)

class LauncherCommand(str, Enum):
    START_LAUNCHER     = '3'
    KILL_GATEWAY       = '4'
    GATEWAY_KILLED     = '5'
    GATEWAY_NOT_KILLED = '6'
    
class OSName(str, Enum):
    """_summary_ Helper class for identifying the operating system name.
    Reffers to both Linux and QNX operating systems that are used in the project.
    Args:
        str (_type_): Operating system name
        Enum (_type_): Corresponding symbol for OS
    """
    LINUX = 'Linux'
    QNX   = 'QNX'

def get_gateway_process(machine_client: MachineClient, os_name: OSName) -> list:
    if os_name == OSName.LINUX: # on linux, for now process is called runtime_mgr_th
        return [process.pid for process in machine_client.get_processes()
            if 'runtime_mgr_th' in process.name.lower()
        ]
    else: # On QNX process is called someip_domain_gateway
        return [process.pid for process in machine_client.get_processes()
            if 'gateway' in process.name.lower()
        ]
        
    
def get_os_name(machine_client: MachineClient) -> OSName:
    stdout, _, _ = machine_client.execute('uname -s')
    return OSName(stdout[0]) if len(stdout) > 0 else None # find out the OS that is used
    
def terminate(machine_client : MachineClient) -> None:
    # terminate app: kill all apps, all daemons, close and exit
    machine_client.kill_all_apps()
    machine_client.kill_all_daemons()
    machine_client.close()
    exit(1)
    
def launch_scapy_fusion_and_relaunch_fusion(
    test_name,
    machine_client_scapy_fs1: MachineClient,
    machine_client_fs2: MachineClient,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    report_extension: str,
    core_dumps_path,
    malloc_stats_file: str,
    cpu_load_fs2: CPULoad,
    os_name_fs2: str
):
    machine_client = machine_client_fs2
    machine_client_scapy = machine_client_scapy_fs1

    logger = logging.getLogger()
    logger.setLevel(logging.DEBUG) # set logging level to debug
    existing_cores_before_run, _, _ = machine_client.execute(f'find {core_dumps_path}/ -name "*.core"')
    copy_config_flatcfg_files(machine_client_fs2, test_name, root_test_location)
    machine_client.execute(f'echo "*** Malloc stats for {test_name}.fusion ***" >> {malloc_stats_file}')
    someip_daemon = create_someip_domain_gateway_daemon(machine_client, someip_domain_gateway_config, 'FS2', 'MA2', test_name, root_test_location)
    machine_client.start_all_daemons(pullrate=0.005)
    time.sleep(3)
    
    # if other OS is used than Linux or QNX, 
    # test will automatically fail because of the enum class
    os_name = get_os_name(machine_client) # get the OS name
    processes = get_gateway_process(machine_client, os_name)

    create_fusion_app(machine_client, 'FS2', test_name, root_test_location)
    machine_client.start_all_apps(pullrate=0.005)

    time.sleep(1) # give time to machine to start properly
    logger.info("Starting scapy")
    scapy_report_name = f'/opt/vrte/results/{test_name}_fusion_report.{report_extension}'

    scapy_app: App = create_scapy_app(
        machine_client_scapy,
        f'/opt/{root_test_location}/{test_name}/scapy/FS2',
        scapy_report_name
    )
    scapy_app.start()
    
    control_channel = client_sock_utils.ClientSock('127.0.0.1', 31340)
    control_channel.set_non_blocking()
    initial_cmd = control_channel.establish_connection()
    assert initial_cmd == LauncherCommand.START_LAUNCHER
    
    machine_client.start_all_apps(pullrate=0.005)
    time.sleep(1)

    first_pid = processes if len(processes) > 0 else None

    if first_pid is None: # should not happen
        logger.error('Error! No gateway-associated process found!')
        terminate(machine_client)
        
    logger.info(f'Gateway PID : {first_pid}')
    
    cmd = control_channel.get_message(1, 1)
    assert cmd == LauncherCommand.KILL_GATEWAY
    someip_daemon.kill()
    
    time.sleep(0.5) # wait a bit so daemon could be killed
    
    logger.info('Try again to find gateway PID')
        
    second_processes = get_gateway_process(machine_client, os_name)
    
    second_pid = second_processes[0] if len(second_processes) > 0 else None
    
    logger.info(f'Gateway PID : {second_pid}')
    
    if second_pid is not None or second_pid == first_pid : # make sure that the PID does not appear anymore
        control_channel.send_message(LauncherCommand.GATEWAY_NOT_KILLED)
    else:
        control_channel.send_message(LauncherCommand.GATEWAY_KILLED)
    
    existing_cores_after_run, _, _ = machine_client.execute(f'find {core_dumps_path}/ -name "*.core"')

    # Convert the lists to sets to find the unique elements
    set1 = set(existing_cores_before_run)
    set2 = set(existing_cores_after_run)
    unique_elements_in_set2 = set2.difference(set1)

    scapy_result = scapy_app.result()
    logger.info('Scapy done')
    assert scapy_result == 0
    
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=test_name, port=2211, os_name=os_name_fs2)
    
    for it in unique_elements_in_set2 :
        logger.info(f'Deleted core : {it}')
        machine_client.execute(f'rm {it}')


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
    core_dumps_path,
    malloc_stats_file: str,
    cpu_load_fs2: CPULoad,
    os_name_fs2: str
    # , tcpdump_machine_client_scapy_fs3
):
    launch_scapy_fusion_and_relaunch_fusion(
        test_name,
        machine_client_scapy_fs1,
        machine_client_fs2,
        someip_domain_gateway_config,
        root_test_location,
        'xml',
        core_dumps_path,
        malloc_stats_file,
        cpu_load_fs2,
        os_name_fs2
    )