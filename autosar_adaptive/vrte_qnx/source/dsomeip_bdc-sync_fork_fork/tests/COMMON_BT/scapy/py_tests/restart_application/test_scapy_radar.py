import pytest

from pytatoo.target.machine_client import MachineClient
from pytatoo.target import App, AppConfig
import fcntl, os
import socket
from ..launchers import launch_scapy_radar
from ..utils import *
from utils.cpu_load_utils import *

TEST_TIMEOUT = 200

test_list = [
    'BT_Dynamic_Restart_Application',
]

# These sporadically fail
xfail_list = [
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BTs_DSOMEIP"
test_list = keep_existing(test_list, host_base_path)
xfail_list = keep_existing(xfail_list, host_base_path)

def launch_scapy_radar_and_relaunch_radar(
    test_name,
    machine_client_scapy_fs2: MachineClient,
    machine_client_fs1: MachineClient,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    report_extension: str,
    core_dumps_path,
    malloc_stats_file: str,
    cpu_load_fs1: CPULoad,
    os_name_fs1: str
):
    machine_client = machine_client_fs1
    machine_client_scapy = machine_client_scapy_fs2

    logger = logging.getLogger() 
    existing_cores_before_run, _, _ = machine_client.execute(f'find {core_dumps_path}/ -name "*.core"')
    copy_config_flatcfg_files(machine_client_fs1, test_name, root_test_location)
    machine_client.execute(f'echo "*** Malloc stats for {test_name}.radar ***" >> {malloc_stats_file}')
    someip_daemon = create_someip_domain_gateway_daemon(machine_client, someip_domain_gateway_config, 'FS1', 'MA1', test_name, root_test_location)
    machine_client.start_all_daemons(pullrate=0.005)
    time.sleep(3)
    create_radar_app(machine_client, 'FS1', test_name, root_test_location)
    machine_client.start_all_apps(pullrate=0.005)
    scapy_report_name = f'/opt/vrte/results/{test_name}_radar_report.{report_extension}'
    scapy_app: App = create_scapy_app(
        machine_client_scapy,
        f'/opt/{root_test_location}/{test_name}/scapy/FS1',
        scapy_report_name
    )
    scapy_app.start()
    s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    s.connect(('127.0.0.1', 31340))
    fcntl.fcntl(s, fcntl.F_SETFL, os.O_NONBLOCK)
    while(True) :
        s.close()
        time.sleep(0.1)
        s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        s.connect(('127.0.0.1', 31340))
        try :
            message = s.recv(100)
            if len(message) != 0 :
                break
        except socket.error:
            continue
    
    assert message == b'Start the application'
    time.sleep(0.5)
    machine_client.start_all_apps(pullrate=0.005)
    message = s.recv(100)
    assert message == b'Kill the gateway'
    someip_daemon.kill()
    existing_cores_after_run, _, _ = machine_client.execute(f'find {core_dumps_path}/ -name "*.core"')

    # Convert the lists to sets to find the unique elements
    set1 = set(existing_cores_before_run)
    set2 = set(existing_cores_after_run)
    unique_elements_in_set2 = set2.difference(set1)

    scapy_result = scapy_app.result()
    logger.info('Scapy done')
    assert scapy_result == 0
    
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=test_name, port=2210, os_name=os_name_fs1)    
    
    for it in unique_elements_in_set2 :
        logger.info(f'Deleted core : {it}')
        machine_client.execute(f'rm {it}') 
    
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
    root_test_location: str,
    core_dumps_path,
    malloc_stats_file: str,
    cpu_load_fs1,
    os_name_fs1
    # , tcpdump_machine_client_scapy_fs3
):
    launch_scapy_radar_and_relaunch_radar(
        test_name,
        machine_client_scapy_fs2,
        machine_client_fs1,
        someip_domain_gateway_config,
        root_test_location,
        'xml',
        core_dumps_path,
        malloc_stats_file,
        cpu_load_fs1,
        os_name_fs1
    )
