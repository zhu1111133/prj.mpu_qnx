"""
Common pytest fixtures for
    - Unit Test
    - Component Test
    - Binary Test
"""

import signal
import time
from pytatoo import App, AppConfig, MachineConfig, QemuCtrl, MachineClient, FileInterfaceSsh
import logging
import os
import shutil
from pathlib import Path
import pytatoo
import pytest
import pexpect
import paramiko

logger = logging.getLogger()


def pytest_addoption(parser):
    """
    Add pytest options

    ini file options:
        - test_type: [Unit, Component, Binary]

    command line options:
        - '--ct': Select Software Component Test
        - '--ut': Select Unit Test
    """
    parser.addini("test_type", type="string",
                  help="Select test type [Unit, Component, Binary]", default=None)
    parser.addoption("--ct", action="store",
                     help="Run single Component Test (manual start of qemu required!)", default=None)
    parser.addoption("--ut", action="store",
                     help="Run single Unit Test (manual start of qemu required!)", default=None)


@pytest.fixture(name="get_ct", scope="session")
def fixture_get_ct(request):
    """
    Fixture: Get requested Software Component Test
    """
    return request.config.getoption("--ct")


@pytest.fixture(name="get_ut", scope="session")
def fixture_get_ut(request):
    """
    Fixture: Get requested Unit Test
    """
    return request.config.getoption("--ut")


class PytestConfig():  # pylint: disable=too-few-public-methods
    """
    Common configuration for pytest
    """
    root_dir = Path.cwd()
    bt_dir = root_dir.joinpath("_bt")
    bt_reports_dir = root_dir.joinpath("_test_reports", "_bt_reports")
    bt_qemu_config_dir = root_dir/"tests"/"BTs"/"pytatoo"
    bt_logs_dir = bt_dir/"logs"
    ct_dir = root_dir.joinpath("_ct")
    ct_reports_dir = root_dir.joinpath("_test_reports", "_ct_reports")
    ct_qemu_config_dir = root_dir/"tests"/"CTs"/"pytatoo"
    ct_logs_dir = ct_dir/"logs"
    ut_dir = root_dir.joinpath("_ut")
    ut_reports_dir = root_dir.joinpath("_test_reports", "_ut_reports")
    ut_qemu_config_dir = root_dir/"tests"/"UTs"/"pytatoo"
    ut_coverage_dir = root_dir.joinpath(
        "_test_reports", "_codecoverage_reports")


@pytest.fixture(name="basic_config", scope="session")
def fixture_basic_config() -> PytestConfig:
    """
    Fixture: Get basic pytest configuration
    """
    config = PytestConfig()
    yield config


@pytest.fixture(name="reset_report_folder", scope="session", autouse=True)
def fixture_reset_report_folder(request, basic_config):
    test_type = request.config.getini("test_type")

    if test_type == "Unit":
        if basic_config.ut_reports_dir.exists():
            shutil.rmtree(basic_config.ut_reports_dir)
        os.makedirs(basic_config.ut_reports_dir)
        if basic_config.ut_coverage_dir.exists():
            shutil.rmtree(basic_config.ut_coverage_dir)
        os.makedirs(basic_config.ut_coverage_dir)
    elif test_type == "Component":
        if basic_config.ct_reports_dir.exists():
            shutil.rmtree(basic_config.ct_reports_dir)
        os.makedirs(basic_config.ct_reports_dir)
        if basic_config.ct_logs_dir.exists():
            shutil.rmtree(basic_config.ct_logs_dir)
        os.makedirs(basic_config.ct_logs_dir)
    elif test_type == "Binary":
        if basic_config.bt_reports_dir.exists():
            shutil.rmtree(basic_config.bt_reports_dir)
        os.makedirs(basic_config.bt_reports_dir)
        if basic_config.bt_logs_dir.exists():
            shutil.rmtree(basic_config.bt_logs_dir)
        os.makedirs(basic_config.bt_logs_dir)
    else:
        raise Exception('No known test_type found')


@pytest.fixture(name="root_test_location", scope="session")
def fixture_root_test_location(request):
    test_type = request.config.getini("test_type")
    if test_type == "Component":
        return 'VRTE_CT'
    elif test_type == "Binary":
        return 'VRTE_BT'


def start_qemu_base(request, basic_config, reset_report_folder, qemu_config):
    """
    Base function for starting a qemu machine
    """
    test_dir = Path
    test_type = request.config.getini("test_type")

    if test_type == "Unit":
        test_dir = basic_config.ut_dir
        os.makedirs(str(basic_config.ut_reports_dir), exist_ok=True)
    elif test_type == "Component":
        test_dir = basic_config.ct_dir
        os.makedirs(str(basic_config.ct_reports_dir), exist_ok=True)
    elif test_type == "Binary":
        test_dir: Path = basic_config.bt_dir
        os.makedirs(str(basic_config.bt_reports_dir), exist_ok=True)
    else:
        raise Exception('No known test_type found')

    if not (test_dir/"qemu-disk-tmp1.qcow2").exists():
        shutil.copy(test_dir/"qemu-disk.qcow2",
                    test_dir/"qemu-disk-tmp1.qcow2")

    if test_type == "Unit":
        qemu = pytatoo.QemuCtrl(
            f"{str(basic_config.ut_qemu_config_dir)}/{qemu_config}")
    elif test_type == "Component":
        qemu = pytatoo.QemuCtrl(
            f"{str(basic_config.ct_qemu_config_dir)}/{qemu_config}")
    elif test_type == "Binary":
        qemu = pytatoo.QemuCtrl(
            f"{str(basic_config.bt_qemu_config_dir)}/{qemu_config}")
    qemu.start()

    return qemu


@pytest.fixture(name="start_qemu_fs1", scope="module")
def fixture_start_qemu_fs1(request, basic_config, reset_report_folder):
    """Fixture: Start FS1 qemu machine"""
    qemu_vm: QemuCtrl = start_qemu_base(
        request, basic_config, reset_report_folder, 'qemu_config_FS1.json')
    yield qemu_vm
    try:
        qemu_vm.stop()
    except pexpect.exceptions.ExceptionPexpect:
        logger.warning("Exception occured during closing pexpect QEMU")


@pytest.fixture(name="machine_config_fs1", scope="session")
def fixture_machine_config_fs1():
    """Fixture: Machine configuration FS1"""
    machine_configuration = {
        "name": "qemu",
        "ip": "127.0.0.1",
        "port": 2210,
        "username": "root",
        "password": "root",
    }
    machine_config = pytatoo.MachineConfig(machine_configuration)
    return machine_config


def add_multicast_route(machine_client: pytatoo.MachineClient, ip=None):
    os_name = machine_client.get_os_info().name
    action = 'Adding multicast route'
    if os_name == 'Linux':
        linux_mcast_route_cmd = 'route add -net 224.0.0.0 netmask 240.0.0.0 eth1'
        logger.info(f'{action}: {linux_mcast_route_cmd}')
        stdout, stderr, status = machine_client.execute(linux_mcast_route_cmd)
    elif os_name == 'QNX':
        if ip is None:
            raise RuntimeError(f'Invalid IP for QNX machine: {ip}')
        qnx_mcast_route_cmd = f'route -n add 224.0.0.0 -netmask 240.0.0.0 {ip}'
        logger.info(f'{action}: {qnx_mcast_route_cmd}')
        stdout, stderr, status = machine_client.execute(qnx_mcast_route_cmd)
    else:
        logger.error("Unknown OS!")
        status = 1
    if status != 0:
        logger.error(f'{action} failed!')


@pytest.fixture(name="machine_client_fs1", scope="module")
def fixture_machine_client_fs1(start_qemu_fs1, machine_config_fs1):
    """Fixture: Machine client"""
    with pytatoo.MachineClient(machine_config_fs1) as machine_client:
        add_multicast_route(machine_client, '192.168.111.10')
        yield machine_client
        machine_client.kill_all_apps(signal.SIGKILL)
        machine_client.kill_all_daemons(signal.SIGTERM)


@pytest.fixture(name="ssh_fs1", scope="module")
def fixture_ssh_fs1(request, start_qemu_fs1, machine_config_fs1, root_test_location):
    """Fixture: File interface ssh FS1"""
    test_type = request.config.getini("test_type")
    with pytatoo.FileInterfaceSsh(machine_config_fs1) as ssh:
        yield ssh
        if test_type == "Component":
            logger.info(
                "Downloading test reports to _test_reports/_ct_reports/")
            ssh.download(
                f'/opt/vrte/{root_test_location}/results/', './_test_reports/_ct_reports/')
        elif test_type == "Binary":
            logger.info(
                "Downloading test reports to _test_reports/_bt_reports/")
            ssh.download(
                f'/opt/vrte/{root_test_location}/results/', './_test_reports/_bt_reports/')


@pytest.fixture(name="get_ssh", scope="module")
def fixture_get_ssh(start_qemu_fs1) -> paramiko.SSHClient:
    """
    Fixture: Get SSH connection
    """
    ssh_timeout = 30.0
    ssh = paramiko.SSHClient()
    ssh.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    ssh.connect("127.0.0.1", "2210", "root", "root", timeout=ssh_timeout,
                auth_timeout=ssh_timeout, banner_timeout=ssh_timeout, allow_agent=False, look_for_keys=False)

    yield ssh


@pytest.fixture(name="pipcd_config", scope="session")
def fixture_pipcd_config():
    tgt_bin_dir = '/opt/vrte/bin'
    pipcd_config = AppConfig(
        src_path=str(Path('_bin')/'pipc'/'bin'/'pipcd'),
        tgt_path=tgt_bin_dir,
        exe_path=f'{tgt_bin_dir}/pipcd',
        name='pipcd',
        env={
            'LD_LIBRARY_PATH': '/opt/vrte/lib'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    yield pipcd_config


@pytest.fixture(name="kill_apps_and_daemon_fs1", scope="function")
def fixture_kill_apps_and_daemon_fs1(machine_client_fs1: MachineClient):
    logger.info("Kill any apps and pipcd daemon")
    machine_client_fs1.kill_all_apps(signal=signal.Signals.SIGKILL)
    machine_client_fs1.kill_all_daemons(signal=signal.Signals.SIGTERM)
    machine_client_fs1.daemons = []
    machine_client_fs1.apps = []
