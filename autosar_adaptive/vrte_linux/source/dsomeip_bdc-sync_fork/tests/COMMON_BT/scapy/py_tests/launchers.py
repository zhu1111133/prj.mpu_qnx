'''
Radar and fusion launchers to be reused in most test modules.
'''

import logging
from pytatoo.machine_client import MachineClient
from pytatoo.app import App
from pytatoo.app_config import AppConfig
from pytatoo.file_interface_ssh import FileInterfaceSsh
import time
from .utils import *


def launch_scapy_radar(
    test_name,
    machine_client_scapy_fs2: MachineClient,
    machine_client_fs1: MachineClient,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    report_extension: str
):
    machine_client = machine_client_fs1
    machine_client_scapy = machine_client_scapy_fs2

    logger = logging.getLogger() 

    copy_config_flatcfg_files(machine_client_fs1, test_name, root_test_location)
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


def launch_scapy_fusion(
    test_name,
    machine_client_scapy_fs1: MachineClient,
    machine_client_fs2: MachineClient,
    someip_domain_gateway_config: AppConfig,
    root_test_location: str,
    report_extension: str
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
    create_someip_domain_gateway_daemon(machine_client, someip_domain_gateway_config, 'FS2', 'MA2', test_name, root_test_location)
    machine_client.start_all_daemons(pullrate=0.005)
    time.sleep(3)
    create_fusion_app(machine_client, 'FS2', test_name, root_test_location)
    machine_client.start_all_apps(pullrate=0.005)
    time.sleep(1)

    scapy_result = scapy_app.result()
    assert scapy_result == 0
