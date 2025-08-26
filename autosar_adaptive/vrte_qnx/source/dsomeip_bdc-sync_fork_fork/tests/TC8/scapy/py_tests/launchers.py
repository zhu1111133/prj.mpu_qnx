'''
Radar and fusion launchers to be reused in most test modules.
'''

import logging
from pytatoo.target.machine_client import MachineClient
from pytatoo.target import App, AppConfig
import time
from .utils import *


def launch_scapy_fusion(
    test_name,
    machine_client_scapy_fs1: MachineClient,
    machine_client_fs2: MachineClient,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    report_extension: str,
    malloc_stats_file: str
):
    machine_client = machine_client_fs2
    machine_client_scapy = machine_client_scapy_fs1

    logger = logging.getLogger() 

    logger.info("Starting scapy")
    scapy_app: App = create_scapy_app(
        machine_client_scapy,
        f'/opt/{root_test_location}/{test_name}/scapy/FS2',
        f'/opt/vrte/results/{test_name}_fusion_report.{report_extension}'
    )
    scapy_app.start()
    time.sleep(1)

    # The directory name for the common DUT application used in TC8 testing.
    common_app_dir_name = 'TC8_app'

    copy_config_flatcfg_files(machine_client, common_app_dir_name, root_test_location)
    machine_client.execute(f'echo "*** Malloc stats for {test_name}.fusion ***" >> {malloc_stats_file}')
    create_someip_domain_gateway_daemon(machine_client, someip_domain_gateway_config, 'FS2', 'MA2', common_app_dir_name, root_test_location)
    machine_client.start_all_daemons(pullrate=0.005)
    time.sleep(3)
    create_fusion_app(machine_client, 'FS2', common_app_dir_name, root_test_location)
    machine_client.start_all_apps(pullrate=0.005)
    time.sleep(1)

    scapy_result = scapy_app.result()
    assert scapy_result == 0

    # Optionally, download parsed JSON configuration. No error if it doesn't exist (not enabled by DUMP_JSON_CONFIG compiler definition).
    os.system(f'sshpass -p "root" scp -P 2211 root@localhost:/opt/vrte/bin/parsed_output.txt ./{test_name}_fusion_parsed_output.txt')
