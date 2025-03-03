'''
Radar and fusion launchers to be reused in most test modules.
'''

import logging
from pytatoo.target.machine_client import MachineClient
from pytatoo.target import App, AppConfig
import time
from .utils import *
from pathlib import Path
from utils.cpu_load_utils import *
from .utils import download_and_validate_cpu_meter_files

def launch_scapy_radar(
    test_name,
    machine_client_scapy_fs2: MachineClient,
    machine_client_fs1: MachineClient,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    report_extension: str,
    malloc_stats_file: str,
    cpu_load_fs1: CPULoad,
    os_name_fs1: str
):
    logger = logging.getLogger() 
    machine_client = machine_client_fs1
    machine_client_scapy = machine_client_scapy_fs2
    
    
    copy_config_flatcfg_files(machine_client_fs1, test_name, root_test_location)
    machine_client.execute(f'echo "*** Malloc stats for {test_name}.radar ***" >> {malloc_stats_file}')
    create_someip_domain_gateway_daemon(machine_client, someip_domain_gateway_config, 'FS1', 'MA1', test_name, root_test_location)
    machine_client.start_all_daemons(pullrate=0.005)
    time.sleep(3)
    create_radar_app(machine_client, 'FS1', test_name, root_test_location)
    machine_client.start_all_apps(pullrate=0.005)
    time.sleep(1)
    
    
    logger.info("Starting scapy")
    scapy_report_name = f'/opt/vrte/results/{test_name}_radar_report.{report_extension}'

    scapy_app: App = create_scapy_app(
        machine_client_scapy,
        f'/opt/{root_test_location}/{test_name}/scapy/FS1',
        scapy_report_name
    )
    scapy_app.start()
    scapy_result = scapy_app.result()
    logger.info('Scapy done')
    assert scapy_result == 0
        
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=test_name, port=2210, os_name=os_name_fs1)    
    
    # Optionally, download parsed JSON configuration. No error if it doesn't exist (not enabled by DUMP_JSON_CONFIG compiler definition).
    os.system(f'sshpass -p "root" scp -P 2210 root@localhost:/opt/vrte/bin/parsed_output.txt ./{test_name}_radar_parsed_output.txt')


def launch_scapy_fusion(
    test_name,
    machine_client_scapy_fs1: MachineClient,
    machine_client_fs2: MachineClient,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    report_extension: str,
    malloc_stats_file: str,
    cpu_load_fs2: CPULoad,
    os_name_fs2: str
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

    copy_config_flatcfg_files(machine_client, test_name, root_test_location)
    machine_client.execute(f'echo "*** Malloc stats for {test_name}.fusion ***" >> {malloc_stats_file}')
    create_someip_domain_gateway_daemon(machine_client, someip_domain_gateway_config, 'FS2', 'MA2', test_name, root_test_location)
    machine_client.start_all_daemons(pullrate=0.005)
    time.sleep(3)
    create_fusion_app(machine_client, 'FS2', test_name, root_test_location)
    machine_client.start_all_apps(pullrate=0.005)
    time.sleep(1)

    scapy_result = scapy_app.result()
    assert scapy_result == 0
    
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=test_name, port=2211, os_name=os_name_fs2)    


    # Optionally, download parsed JSON configuration. No error if it doesn't exist (not enabled by DUMP_JSON_CONFIG compiler definition).
    os.system(f'sshpass -p "root" scp -P 2211 root@localhost:/opt/vrte/bin/parsed_output.txt ./{test_name}_fusion_parsed_output.txt')
