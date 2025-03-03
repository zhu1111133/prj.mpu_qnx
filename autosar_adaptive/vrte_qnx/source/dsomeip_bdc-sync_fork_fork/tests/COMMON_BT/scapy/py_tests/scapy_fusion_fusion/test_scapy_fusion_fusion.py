from ..utils import *
import logging
from pytatoo.target.machine_client import MachineClient
from pytatoo.target import App, AppConfig
import time
import os
import pytest
from utils.cpu_load_utils import *
from ..utils import *


logger = logging.getLogger()

TEST_TIMEOUT = 600

test_list = [
    'BT_RadarScapy_Fusion_Fusion_UDP'
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BTs_DSOMEIP"
test_list = [test_name for test_name in test_list if os.path.exists(os.path.join(host_base_path, test_name))]

@pytest.mark.timeout(TEST_TIMEOUT) # for each test
@pytest.mark.parametrize("test_name", test_list)
def test_launch_scapy_fusion_fusion(
    test_name,
    machine_client_scapy_fs1: MachineClient,
    remove_scapy_fs1,
    ssh_scapy_fs1,
    machine_client_fs2: MachineClient,
    kill_apps_and_daemons_restart_arapipcd_fs2: App,
    machine_client_fs3: MachineClient,
    kill_apps_and_daemons_restart_arapipcd_fs3: App,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    malloc_stats_file: str,
    cpu_load_fs2: CPULoad,
    cpu_load_fs3: CPULoad,
    os_name_fs2: str,
    os_name_fs3: str
    # , tcpdump_machine_client_scapy_fs1   
):
    logger = logging.getLogger() 

    logger.info("Starting scapy")
    scapy_app: App = create_scapy_app(
        machine_client_scapy_fs1,
        f'/opt/{root_test_location}/{test_name}/scapy/FS1',
        f'/opt/vrte/results/{test_name}_fusion_report.xml'
    )
    scapy_app.start()

    for idx, machine_client in enumerate([machine_client_fs2, machine_client_fs3]):
        fs = idx + 1
        copy_config_flatcfg_files(machine_client, test_name, root_test_location)
        machine_client.start_all_daemons(pullrate=0.005)
        machine_client.execute(f'echo "*** Malloc stats for {test_name}.fusion ***" >> {malloc_stats_file}')
        someip = create_someip_domain_gateway_daemon(machine_client, someip_domain_gateway_config, f'FS{fs}', f'MA{fs}', test_name, root_test_location)
        time.sleep(2) # cannot check extended log of someip on 21-11 so sleeping more here.
        someip.start()

    for idx, machine_client in enumerate([machine_client_fs2, machine_client_fs3]):
        fs = idx + 1
        create_fusion_app(machine_client, f'FS{fs}', test_name, root_test_location)
        machine_client.start_all_apps(pullrate=0.005)       

    scapy_result = scapy_app.result()
    logger.info('Scapy done')
    assert scapy_result == 0
    
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=test_name, port=2211, os_name=os_name_fs2)
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=test_name, port=2212, os_name=os_name_fs3)
