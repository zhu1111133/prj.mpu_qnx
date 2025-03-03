# © [2023] DENSO CORPORATION. All rights reserved.

"""
vsomeip-related utility functions.
"""
import os
import logging

from pytatoo.target.machine_client import MachineClient
from pytatoo.target import AppConfig

SOURCE_DIR = 'vsomeip_artifacts'
TARGET_DIR = ''
TARGET_VSOMEIP_BASE_DIR = f'{TARGET_DIR}/vsomeip'
TARGET_BIN_PATH = f'{TARGET_VSOMEIP_BASE_DIR}/bin'
TARGET_LIB_PATH = f'{TARGET_VSOMEIP_BASE_DIR}/lib'
VSOMEIP_LD_LIBRARY_PATH = f'/opt/vrte/lib:{TARGET_VSOMEIP_BASE_DIR}/lib'

SSH_IGNORE_KEY='-o StrictHostKeyChecking=no -o UserKnownHostsFile=/dev/null'

logger = logging.getLogger(__name__)


def create_client_app(machine_client: MachineClient, exe_name = 'request-sample', config='../config/vsomeip-udp-client.json', tp=False, nmessages=800, tp_size=55680):
    """Start client app."""
    if tp:
        args = [
            '-n', str(nmessages),
            '-s', str(tp_size)
        ]
    client_sample_app_config = AppConfig(
        exe_path=f'{TARGET_BIN_PATH}/{exe_name}',
        env={
            'LD_LIBRARY_PATH': VSOMEIP_LD_LIBRARY_PATH,
            'VSOMEIP_CONFIGURATION': config,
            'VSOMEIP_APPLICATION_NAME': 'client-sample'
        },
        args=args
    )
    client_app = machine_client.create_app(client_sample_app_config)
    client_app.working_dir = TARGET_BIN_PATH


def create_server_app(machine_client: MachineClient, exe_name = 'response-sample', config='../config/vsomeip-udp-service.json', tp=False, nmessages=800, tp_size=55680):
    """Start server app."""
    if tp:
        args = [
            '-n', str(nmessages),
            '-s', str(tp_size)
        ]
    server_sample_app_config = AppConfig(
        exe_path=f'{TARGET_BIN_PATH}/{exe_name}',
        env={
            'LD_LIBRARY_PATH': VSOMEIP_LD_LIBRARY_PATH,
            'VSOMEIP_CONFIGURATION': config,
            'VSOMEIP_APPLICATION_NAME': 'service-sample'
        },
        args=args
    )
    server_app = machine_client.create_app(server_sample_app_config)
    server_app.working_dir = TARGET_BIN_PATH


def copy_vsomeip_artifacts_to_machine(machine_client: MachineClient):
    """Copy vsomeip artifacts (bins and libs) and create symlinks for libs."""
    username = machine_client.ssh_client.connection_details.username
    password = machine_client.ssh_client.connection_details.password
    host = machine_client.ssh_client.connection_details.hostname
    port = machine_client.ssh_client.connection_details.port
    sshpass = f'sshpass -p {password}'
    logger.info(f"Copying vsomeip_artifacts in {host}:{port}")
    logger.info(f'{sshpass} scp -r {SSH_IGNORE_KEY} -P {port} {SOURCE_DIR}/vsomeip {username}@{host}:{TARGET_DIR}/')
    os.system(f'{sshpass} scp -r {SSH_IGNORE_KEY} -P {port} {SOURCE_DIR}/vsomeip {username}@{host}:{TARGET_DIR}/')
    logger.info(f'{sshpass} ssh {SSH_IGNORE_KEY} -p {port} {username}@{host} /bin/sh -c "echo $$; cd {TARGET_LIB_PATH}; ./create_symlinks.sh"')
    os.system(f'{sshpass} ssh {SSH_IGNORE_KEY} -p {port} {username}@{host} /bin/sh -c "echo $$; cd {TARGET_LIB_PATH}; ./create_symlinks.sh"')
