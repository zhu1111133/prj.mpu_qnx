import pytest
from pytatoo.target.machine_client import MachineClient
from pytatoo.target import App, AppConfig

from .launchers import launch_scapy_radar
from .utils import *
from pathlib import Path
from utils.cpu_load_utils import *
from .utils import download_and_validate_cpu_meter_files
import subprocess
import threading

TEST_TIMEOUT = 400

test_list = [
    'iperf3',
]

# These sporadically fail
xfail_list = [
]

def keep_existing(test_list, host_base_path):
    '''
    Filter non-existing tests in the list.
    '''
    return [test_name_custom_gw for test_name_custom_gw in test_list if os.path.exists(os.path.join(host_base_path, test_name_custom_gw))]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "iperf-3.7/src/.libs"
test_list = keep_existing(test_list, host_base_path)
xfail_list = keep_existing(xfail_list, host_base_path)


SOURCE_DIR = 'iperf'
TARGET_DIR = '/tmp'
TARGET_IPERF_BASE_DIR = f'{TARGET_DIR}/{SOURCE_DIR}'
IPERF_LD_LIBRARY_PATH = f'/opt/vrte/lib:{TARGET_IPERF_BASE_DIR}/'

SSH_IGNORE_KEY='-o StrictHostKeyChecking=no -o UserKnownHostsFile=/dev/null'


def create_client_app(machine_client: MachineClient, exe_name = 'iperf3'):
    """Start client app."""
    client_sample_app_config = AppConfig(
        exe_path=f'{TARGET_IPERF_BASE_DIR}/{exe_name}',
        env={
            'LD_LIBRARY_PATH': IPERF_LD_LIBRARY_PATH,
        },
        args={
            "-c 192.168.111.10",
            "--udp",
            "-n 44544000",
            "-l 1392",
            "-w 1500",
            "-4",
            "-b 1M",
            "-V",
            "-i 0.1",
            "--get-server-output",
            "--logfile /tmp/iperf/out_client.txt"
        }
    )
    client_app = machine_client.create_app(client_sample_app_config)
    client_app.working_dir = TARGET_IPERF_BASE_DIR
    return client_app


def create_server_app(machine_client: MachineClient, exe_name = 'iperf3'):
    """Start server app."""
    server_sample_app_config = AppConfig(
        exe_path=f'{TARGET_IPERF_BASE_DIR}/{exe_name}',
        env={
            'LD_LIBRARY_PATH': IPERF_LD_LIBRARY_PATH,
        },
        args={
            "-s",
            "-V",
            "-4",
            "-1",
            "-i 0.1"
        }
    )
    server_app = machine_client.create_app(server_sample_app_config)
    server_app.working_dir = TARGET_IPERF_BASE_DIR
    return server_app

def copy_files(port: int):
    password = 'root'
    username = 'root'
    remote_host = 'localhost'
    command = f'sshpass -p {password} ssh -p {port} {username}@{remote_host} "mkdir /tmp/iperf"'
    process = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.PIPE, shell=True)
    (out, err) = process.communicate()
    if out:
        logger.warning(f"Download stdout: {out.decode('ascii')} for command: {command}")
    if err:
        logger.warning(f"Download stderr: {err.decode('ascii')} for command: {command}")
    command = f'sshpass -p {password} scp -q {SSH_IGNORE_KEY} -P {port} ./{host_base_path}/libiperf*.so.* ./{host_base_path}/iperf3 {username}@{remote_host}:/tmp/iperf/'
    process = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.PIPE, shell=True)
    (out, err) = process.communicate()
    if out:
        logger.warning(f"Download stdout: {out.decode('ascii')} for command: {command}")
    if err:
        logger.warning(f"Download stderr: {err.decode('ascii')} for command: {command}")

def download_results(port):
    password = 'root'
    username = 'root'
    remote_host = 'localhost'
    command = f'sshpass -p {password} scp -q {SSH_IGNORE_KEY} -P {port} {username}@{remote_host}:/tmp/iperf/out_client.txt ./_test_reports/iperf_results.txt'
    process = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.PIPE, shell=True)
    (out, err) = process.communicate()
    if out:
        logger.warning(f"Download stdout: {out.decode('ascii')} for command: {command}")
    if err:
        logger.warning(f"Download stderr: {err.decode('ascii')} for command: {command}")

@pytest.mark.timeout(TEST_TIMEOUT) # for each test
@pytest.mark.parametrize("test_iperf_metrics", test_list)
@pytest.mark.skipif(not os.path.exists(host_base_path), reason=f"./{host_base_path} dir containing iperf3 artifacts not present.")
def test_launch_iperf(
    test_iperf_metrics,
    machine_client_fs1: MachineClient,
    ssh_fs1,
    machine_client_fs2: MachineClient,
    ssh_fs2,
    root_test_location: str,
    cpu_load_fs1,
    os_name_fs1,
    cpu_load_fs2,
    os_name_fs2,
    request
    # , tcpdump_machine_client_scapy_fs3
):
    temp_test_name = str(request.node.name)
    temp_test_name = temp_test_name.replace("[", "_")
    temp_test_name = temp_test_name.replace("]", "")
    temp_test_name = "BT_" + temp_test_name
    copy_files(2210)
    copy_files(2211)
    server_app = create_server_app(machine_client_fs1)
    client_app = create_client_app(machine_client_fs2)

    machine_client_fs1.start_all_apps()
    cpu_load_fs1.start(event_name="IPERF-SERVER", delay=0.1)
    machine_client_fs2.start_all_apps()
    cpu_load_fs2.start(event_name="IPERF-CLIENT", delay=0.1)

    server_result = server_app.result()
    cpu_load_fs1.stop()
    client_result = client_app.result()
    cpu_load_fs2.stop()

    assert server_result == 0
    assert client_result == 0

    download_results(2211)
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=temp_test_name, port=2210, os_name=os_name_fs1)
    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=temp_test_name, port=2211, os_name=os_name_fs2)

    machine_client_fs1.kill_all_apps(signal=signal.SIGINT)
    machine_client_fs1.purge_terminated()
    machine_client_fs1.execute("rm -rf /tmp/iperf; rm -rf /tmp/cpu_load.dat")
    machine_client_fs2.kill_all_apps(signal=signal.SIGINT)
    machine_client_fs2.purge_terminated()
    machine_client_fs2.execute("rm -rf /tmp/iperf; rm -rf /tmp/cpu_load.dat")
