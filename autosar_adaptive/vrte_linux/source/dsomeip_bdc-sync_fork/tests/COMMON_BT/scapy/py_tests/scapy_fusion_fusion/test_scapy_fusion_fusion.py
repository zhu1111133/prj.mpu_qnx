from ..utils import *
import logging
from pytatoo.machine_client import MachineClient
from pytatoo.app import App
from pytatoo.app_config import AppConfig
from pytatoo.file_interface_ssh import FileInterfaceSsh
import time
import os
import pytest


logger = logging.getLogger()

TEST_TIMEOUT = 240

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
    root_test_location: str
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
        machine_client.start_all_daemons(timeout=30)
        someip = create_someip_domain_gateway_daemon(machine_client, someip_domain_gateway_config, f'FS{fs}', f'MA{fs}', test_name, root_test_location)
        time.sleep(2) # cannot check extended log of someip on 21-11 so sleeping more here.
        someip.start()

    for idx, machine_client in enumerate([machine_client_fs2, machine_client_fs3]):
        fs = idx + 1
        create_fusion_app(machine_client, f'FS{fs}', test_name, root_test_location)
        machine_client.start_all_apps(timeout=30)

    scapy_result = scapy_app.result()
    logger.info('Scapy done')
    assert scapy_result == 0
