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

TEST_TIMEOUT = 300

test_list = [
    'BT_Multiclient_UDP'
]

xfail_list = [
]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BTs_DSOMEIP"
test_list = keep_existing(test_list, host_base_path)


@pytest.mark.timeout(TEST_TIMEOUT) # for each test
@pytest.mark.parametrize("test_name", test_list)
def test_launch_radar_fusion_scapy(
    test_name,
    machine_client_fs1: MachineClient,
    kill_apps_and_daemons_restart_arapipcd_fs1: App,
    machine_client_fs2: MachineClient,
    kill_apps_and_daemons_restart_arapipcd_fs2: App,
    machine_client_scapy_fs3: MachineClient,
    remove_scapy_fs3,
    ssh_scapy_fs3,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    malloc_stats_file: str,
    cpu_load_fs2: CPULoad,
    os_name_fs2: str,
    # do not comment, it's intended to be on
    tcpdump_machine_client_scapy_fs3
):
    logger = logging.getLogger() 

    # The order of booting is 1:fusion,2:fusion2,3:radar
    for idx, machine_client in enumerate([machine_client_fs2, machine_client_fs1]):
        if idx == 0:
           fs = 2
        else:
           fs = 1

        copy_config_flatcfg_files(machine_client, test_name, root_test_location)
        test_suffix = 'radar' if fs == 1 else 'fusion'
        machine_client.execute(f'echo "*** Malloc stats for {test_name}.{test_suffix} ***" >> {malloc_stats_file}')
        create_someip_domain_gateway_daemon(machine_client, someip_domain_gateway_config, f'FS{fs}', f'MA{fs}', test_name, root_test_location)
        machine_client.start_all_daemons(timeout=30)
        time.sleep(3) # cannot check extended log of someip on 21-11 so sleeping more here.
        if fs == 1:
            create_radar_app(machine_client, f'FS{fs}', test_name, root_test_location)
        else:
            create_fusion_app(machine_client, f'FS{fs}', test_name, root_test_location)
        machine_client.start_all_apps(timeout=30)

    logger.info("Starting scapy")
    scapy_app: App = create_scapy_app(
        machine_client_scapy_fs3,
        f'/opt/{root_test_location}/{test_name}/scapy/FS3',
        f'/opt/vrte/results/{test_name}_radar_report.xml'
    )
    scapy_app.start()
    scapy_result = scapy_app.result()
    logger.info('Scapy done')
    assert scapy_result == 0
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=test_name, port=2211, os_name=os_name_fs2)
