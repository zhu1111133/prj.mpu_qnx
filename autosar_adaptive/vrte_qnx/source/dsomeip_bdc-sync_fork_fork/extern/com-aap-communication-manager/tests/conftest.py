"""
Common pytest fixtures for
    - Unit Tests
    - Component Tests
    - Binary Tests
    - Examples Heap Free
"""

import logging
import os
from typing import List
import paramiko
from pytatoo import FsRemoteScp
from pytatoo.target.connection_details import ConnectionDetails
from pytatoo.target.connection_details_factory import ConnectionDetailsFactory
from pytatoo.target.machine_client import MachineClient, OsInfo
from pytatoo.target.qemu_ctrl import QemuCtrl
from pytatoo.target.app_config import AppConfig
from pytatoo.variants import Variants, TargetInfo
import pytest
import re
import signal
import subprocess
import shutil
import time
import glob
from pathlib import Path
from com_machine_client import ComMachineClient
from utils import BasicConfig, add_multicast_route, consume_core_dumps, create_arapipcd, reset_report_dir, setup_core_dumps

logger = logging.getLogger()


def pytest_addoption(parser):
    """
    Add pytest options

    ini file options:
        - test_type: [ut, ct, bt, bm, examples_heap_free]
        - test_location: [VRTE_UT, VRTE_CT, VRTE_BT, BMs, examples_heap_free]

    command line options:
        - '--clean': Clean up the test report folder prior to the new test execution
    """
    print(f"file: {__file__}")
    parser.addini("test_type", type="string",
                  help="Select test type [ut, ct, bt, bm, examples_heap_free]", default=None)
    parser.addini("test_location", type="string",
                  help="Select test location [VRTE_UT, VRTE_CT, VRTE_BT, BMs, examples_heap_free]", default=None)

    # CLI option to start with a clean test report folder
    parser.addoption("--clean", action="store_true",
                     help="Delete all existing test reports at the test report location prior to the test execution.")

############### Might be interesting to implement later ####################
# @pytest.hookimpl(hookwrapper=True)
# def pytest_runtest_call(item):
#     """Hook to make a test fail, if a daemon doesn't shutdown properly."""
#     yield
#     if check_daemon_shutdown_failure():
#         pytest.fail("A daemon did not shutdown properly")

@pytest.fixture(name="basic_config", scope="session")
def fixture_basic_config(request) -> BasicConfig:
    """
    Fixture: Get basic pytest configuration and load variant configuration from stored file.
    """
    variants: Variants = Variants()
    target_info: TargetInfo = variants.variant_data.target_info

    config = BasicConfig(Path.cwd(), request.config.getini("test_type"), request.config.getini("test_location"), target_info.operating_system.name)

    # Load variant information from stored archive. 
    # Implicitly stored via the Setup Test Classes of pytatoo. 
    # Rework might be necessary in the future to use the Run Test Classes as well.
    variants: Variants = Variants()
    variants.load_from_store(store_tar_gz_path=Path.cwd().joinpath(
        config.test_dir).joinpath("variant-store.tar.gz"))

    # Cleanup of temporary folder created by extracting the previously stored archive
    tmp_folders: List[Path] = variants._Variants__store_paths
    for tmp_folder in tmp_folders:
        if tmp_folder.exists():
            logger.info(f"Removing temporary folder {tmp_folder}")
            shutil.rmtree(tmp_folder)

    return config


@pytest.fixture(name="set_current_test_name", scope="function", autouse=True)
def fixture_set_current_test_name(basic_config: BasicConfig, test_name: str):
    """
    Fixture: Set the current test name in the basic configuration.
    """
    basic_config.current_test_name = test_name


@pytest.fixture(name="reset_report_dir", scope="session", autouse=True)
def fixture_reset_report_dir(request, basic_config: BasicConfig):
    """
    Fixture: Remove an existing report directory if it exists.
    """
    reset_report_dir(basic_config, request.config.getoption("--clean"))


def start_qemu_base(request, basic_config: BasicConfig, reset_report_dir, qemu_config):
    """
    Base function for starting a qemu machine
    """
    test_dir = basic_config.test_dir
    qemu_config_dir = basic_config.qemu_config_dir
    os.makedirs(str(basic_config.reports_dir), exist_ok=True)

    if not (test_dir/"qemu-disk-tmp1.qcow2").exists():
        shutil.copy(test_dir/"qemu-disk.qcow2",
                    test_dir/"qemu-disk-tmp1.qcow2")
    if not (test_dir/"qemu-disk-tmp2.qcow2").exists():
        shutil.copy(test_dir/"qemu-disk.qcow2",
                    test_dir/"qemu-disk-tmp2.qcow2")
    if not (test_dir/"qemu-disk-tmp3.qcow2").exists():
        shutil.copy(test_dir/"qemu-disk.qcow2",
                    test_dir/"qemu-disk-tmp3.qcow2")

    qemu = QemuCtrl(
        f"{str(qemu_config_dir)}/{qemu_config}")
    qemu.start()

    return qemu


def start_scapy_base(request, basic_config: BasicConfig, reset_report_dir, qemu_config):
    """
    Base function for starting a scapy qemu machine
    """
    test_dir = basic_config.test_dir
    os.makedirs(str(basic_config.reports_dir), exist_ok=True)

    scapy_qemu_install_dir = Path("scapy-img/qemu")
    scapy_qemu_target_dir = test_dir/"scapy"/"qemu"
    if not scapy_qemu_target_dir.exists():
        try:
            shutil.copytree(scapy_qemu_install_dir,
                            scapy_qemu_target_dir, dirs_exist_ok=True)
        except FileNotFoundError:
            raise Exception(
                "Missing scapy image... install it using ./dev/bt/build/bt_install_scapy_image.sh")

    if not (scapy_qemu_target_dir/"qemu-disk-scapy-tmp1.qcow2").exists():
        shutil.copy(scapy_qemu_install_dir/"yocto-poky-rfs-scapy.qcow2",
                    scapy_qemu_target_dir/"scapy-disk-tmp1.qcow2")
    if not (scapy_qemu_target_dir/"qemu-disk-scapy-tmp2.qcow2").exists():
        shutil.copy(scapy_qemu_install_dir/"yocto-poky-rfs-scapy.qcow2",
                    scapy_qemu_target_dir/"scapy-disk-tmp2.qcow2")
    if not (scapy_qemu_target_dir/"qemu-disk-scapy-tmp3.qcow2").exists():
        shutil.copy(scapy_qemu_install_dir/"yocto-poky-rfs-scapy.qcow2",
                    scapy_qemu_target_dir/"scapy-disk-tmp3.qcow2")

    qemu = QemuCtrl(f"{str(basic_config.qemu_config_dir)}/{qemu_config}",
                    os_name="Linux", os_version="3.1.9")
    qemu.start()

    return qemu


@pytest.fixture(name="start_qemu_fs1", scope="module")
def fixture_start_qemu_fs1(request, basic_config, reset_report_dir):
    """Fixture: Start FS1 qemu machine"""
    qemu_vm: QemuCtrl = start_qemu_base(
        request, basic_config, reset_report_dir, 'qemu_config_FS1.json')
    yield qemu_vm
    qemu_vm.stop()


@pytest.fixture(name="start_qemu_fs2", scope="module")
def fixture_start_qemu_fs2(request, basic_config, reset_report_dir):
    """Fixture: Start FS2 qemu machine"""
    qemu_vm: QemuCtrl = start_qemu_base(
        request, basic_config, reset_report_dir, 'qemu_config_FS2.json')
    yield qemu_vm
    qemu_vm.stop()


@pytest.fixture(name="start_qemu_fs3", scope="module")
def fixture_start_qemu_fs3(request, basic_config, reset_report_dir):
    """Fixture: Start FS3 qemu machine"""
    qemu_vm: QemuCtrl = start_qemu_base(
        request, basic_config, reset_report_dir, 'qemu_config_FS3.json')
    yield qemu_vm
    qemu_vm.stop()


@pytest.fixture(name="start_scapy_fs1", scope="module")
def fixture_start_scapy_fs1(request, basic_config, reset_report_dir):
    """Start scapy machine .10"""
    vm = start_scapy_base(
        request, basic_config, reset_report_dir, 'qemu_config_scapy_fs1.json')
    yield vm
    vm.stop()


@pytest.fixture(name="start_scapy_fs2", scope="module")
def fixture_start_scapy_fs2(request, basic_config, reset_report_dir):
    """Start scapy machine .11"""
    vm = start_scapy_base(
        request, basic_config, reset_report_dir, 'qemu_config_scapy_fs2.json')
    yield vm
    vm.stop()


@pytest.fixture(name="start_scapy_fs3", scope="module")
def fixture_start_scapy_fs3(request, basic_config, reset_report_dir):
    """Start scapy machine .12"""
    vm = start_scapy_base(
        request, basic_config, reset_report_dir, 'qemu_config_scapy_fs3.json')
    yield vm
    vm.stop()


@pytest.fixture(name="connection_details_fs1", scope="session")
def fixture_machine_config_fs1():
    """Fixture: Machine configuration FS1"""
    return ConnectionDetailsFactory().with_name('FS1').with_hostname('localhost').with_port(2210).with_credentials_from_variants().build()

@pytest.fixture(name="connection_details_fs2", scope="session")
def fixture_machine_config_fs2():
    """Fixture: Machine configuration FS2"""
    return ConnectionDetailsFactory().with_name('FS2').with_hostname('localhost').with_port(2211).with_credentials_from_variants().build()


@pytest.fixture(name="connection_details_fs3", scope="session")
def fixture_machine_config_fs3():
    """Fixture: Machine configuration"""
    return ConnectionDetailsFactory().with_name('FS3').with_hostname('localhost').with_port(2212).with_credentials_from_variants().build()

def machine_client_fixture(basic_config: BasicConfig, connection_details: ConnectionDetails, multicast_route: str):
    """Generic fixture template for machine clients."""
    with ComMachineClient(connection_details, auto_purge=True) as machine_client:
        add_multicast_route(machine_client, multicast_route)
        setup_core_dumps(basic_config, machine_client)
        machine_client.execute(
            f"rm -rf /opt/vrte/share/tests/{basic_config.test_folder_name}/results/*")
        machine_client.execute(
            f"mkdir -p /opt/vrte/share/tests/{basic_config.test_folder_name}/results/")
        yield machine_client
        machine_client.kill_all_apps(signal.SIGINT)
        machine_client.kill_all_daemons(signal.SIGINT)
    with FsRemoteScp(connection_details) as remote_scp:
        remote_scp.download(
            Path(f'/opt/vrte/share/tests/{basic_config.test_folder_name}/results/'), basic_config.reports_dir, skip_last_folder=True)


@pytest.fixture(name="machine_client_fs1", scope="module")
def fixture_machine_client_fs1(basic_config, connection_details_fs1, start_qemu_fs1):
    """Fixture: Machine client FS1"""
    yield from machine_client_fixture(basic_config, connection_details_fs1, "192.168.111.10")


@pytest.fixture(name="machine_client_fs2", scope="module")
def fixture_machine_client_fs2(basic_config, connection_details_fs2, start_qemu_fs2):
    """Fixture: Machine client FS2"""
    yield from machine_client_fixture(basic_config, connection_details_fs2, "192.168.111.11")


@pytest.fixture(name="machine_client_fs3", scope="module")
def fixture_machine_client_fs3(basic_config, connection_details_fs3, start_qemu_fs3):
    """Fixture: Machine client FS3"""
    yield from machine_client_fixture(basic_config, connection_details_fs3, "192.168.111.12")


def machine_client_scapy_fixture(basic_config: BasicConfig, connection_details: ConnectionDetails, multicast_route: str):
    """Generic fixture template for scapy machine clients."""
    with ComMachineClient(connection_details, auto_purge=True) as machine_client:
        add_multicast_route(machine_client, multicast_route)
        copy_scapy_files(connection_details, basic_config.test_folder_name)
        machine_client.execute('mkdir -p /opt/vrte/results')
        yield machine_client
    with FsRemoteScp(connection_details) as remote_scp:
        remote_scp.download(Path('/opt/vrte/results/'),
                            basic_config.reports_dir, skip_last_folder=True)


@pytest.fixture(name="machine_client_scapy_fs1", scope="module")
def fixture_machine_client_scapy_fs1(basic_config, connection_details_fs1, start_scapy_fs1):
    """Fixture: Scapy machine client FS1"""
    yield from machine_client_scapy_fixture(basic_config, connection_details_fs1, "192.168.111.10")


@pytest.fixture(name="machine_client_scapy_fs2", scope="module")
def fixture_machine_client_scapy_fs2(basic_config, connection_details_fs2, start_scapy_fs2):
    """Fixture: Scapy machine client FS2"""
    yield from machine_client_scapy_fixture(basic_config, connection_details_fs2, "192.168.111.11")


@pytest.fixture(name="machine_client_scapy_fs3", scope="module")
def fixture_machine_client_scapy_fs3(basic_config, connection_details_fs3, start_scapy_fs3):
    """Fixture: Scapy machine client FS3"""
    yield from machine_client_scapy_fixture(basic_config, connection_details_fs3, "192.168.111.12")


def copy_scapy_files(connection_details: ConnectionDetails, test_folder_name: str):
    """ Copy scapy files onto the target """
    path = (Path('tests')/test_folder_name)
    logger.info(f"Start copying scapy files from {path}.")
    logger.info(f"scp -q -o StrictHostKeyChecking=no \
                         -P {connection_details.port} \
                         {str(path)} \
                         {connection_details.username}@{connection_details.hostname}:/opt")
    status = os.system(f"scp -r -q -o StrictHostKeyChecking=no \
                         -P {connection_details.port} \
                         {str(path)} \
                         {connection_details.username}@{connection_details.hostname}:/opt")
    status = os.system(f"scp -r -q -o StrictHostKeyChecking=no \
                         -P {connection_details.port} \
                         {str(Path('tests/common/scapy_utils'))} \
                         {connection_details.username}@{connection_details.hostname}:/opt/scapy_utils")
    logger.info(status)
    logger.info("Done copying scapy files.")


def remove_scapy_from_machine(machine_client: MachineClient):
    """Kill apps of scapy machine"""
    logger.info("Kill pytest processes on scapy image.")
    machine_client.kill_all_apps(signal=signal.Signals.SIGINT)


@pytest.fixture(name="remove_scapy_fs1", scope="function")
def fixture_remove_scapy_fs1(machine_client_scapy_fs1: MachineClient):
    """Fixture: Kill apps of scapy machine FS1"""
    remove_scapy_from_machine(machine_client_scapy_fs1)


@pytest.fixture(name="remove_scapy_fs2", scope="function")
def fixture_remove_scapy_fs2(machine_client_scapy_fs2: MachineClient):
    """Fixture: Kill apps of scapy machine FS2"""
    remove_scapy_from_machine(machine_client_scapy_fs2)


@pytest.fixture(name="remove_scapy_fs3", scope="function")
def fixture_remove_scapy_fs3(machine_client_scapy_fs3: MachineClient):
    """Fixture: Kill apps of scapy machine FS3"""
    remove_scapy_from_machine(machine_client_scapy_fs3)


@pytest.fixture(name="someip_domain_gateway_config", scope="session")
def fixture_someip_domain_gateway_config():
    """Fixture: Create SOME/IP app configuration"""
    tgt_bin_dir = '/opt/vrte/bin'
    someip_domain_gateway_config = AppConfig(
        src_path=str(Path('_bin')/'rb-com'/'bin'/'someip_domain_gateway'),
        tgt_path=tgt_bin_dir,
        exe_path=f'{tgt_bin_dir}/someip_domain_gateway',
        name='someip_domain_gateway',
        env={
            'LD_LIBRARY_PATH': '/opt/vrte/lib',
            'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg/gateway',
            'PROCESSIDENTIFIER': 'someip_domain_gateway',
            'DSOMEIP_CONFIGURATION': ''
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    yield someip_domain_gateway_config


@pytest.fixture(name="crypto_daemon_config", scope="session")
def fixture_crypto_daemon_config():
    """Fixture: Create Crypto daemon configuration"""
    tgt_bin_dir = '/opt/vrte/crypto_daemon/bin'
    crypto_daemon_config = AppConfig(
        src_path=str(Path('_bt_tools')/'crypto-daemon' /
                     'crypto_daemon'/'bin'/'crypto_daemon'),
        tgt_path=tgt_bin_dir,
        exe_path=f'{tgt_bin_dir}/crypto_daemon',
        name='crypto_daemon',
        env={
            'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg',
            'LD_LIBRARY_PATH': '/opt/vrte/lib'
        },
        args={"-k seccfg", "-c /opt/vrte/etc/config"},
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    yield crypto_daemon_config


#
# tcpdump stuff for scapy machine fs3 / 192.168.111.12
#

def start_tcpdump(machine_client: MachineClient):
    """Start tcpdump"""
    _, _, result = machine_client.execute(
        '''
        mkdir -p /opt/vrte/pcap
        # -U to write after each packet
        nohup tcpdump -n -U -i eth1 -s 0 -w /opt/vrte/pcap/tcpdump.cap &> /dev/null < /dev/null &
        ''')
    assert result == 0


def install_yocto_tools(port_number):
    """Install yocto tools (incl. tcpdump) via scp to given port"""
    install_cmd = f"./dev/debug/install_yocto_tools.sh {port_number}"
    logger.info(install_cmd)
    try:
        result = subprocess.check_output(install_cmd, shell=True, text=True)
    except subprocess.CalledProcessError:
        logger.error('''
        To use tcpdump, please download (from outside this container) the Yocto development tools:
          ./dev/debug/download_yocto_tools.sh
        ''')
        raise
    logger.info(result)


def tcpdump_machine_client_scapy_fixture(
        basic_config: BasicConfig,
        connection_details: ConnectionDetails,
        machine_client_scapy: MachineClient,
        request: pytest.FixtureRequest):
    """Generic fixture template for TCP dumps."""
    install_yocto_tools(connection_details.port)
    start_tcpdump(machine_client_scapy)
    yield
    machine_client_scapy.send_signal('tcpdump', signal.SIGINT)
    time.sleep(1)
    target_dir = Path(basic_config.reports_dir) / \
        'pcap_scapy_fs1' / request.module.__name__
    target_dir.mkdir(parents=True, exist_ok=True)
    with FsRemoteScp(connection_details) as remote_scp:
        remote_scp.download(Path('/opt/vrte/pcap/'),
                            target_dir, skip_last_folder=True)


@pytest.fixture(name="tcpdump_machine_client_scapy_fs1", scope="module")
def fixture_tcpdump_machine_client_scapy_fs1(
        basic_config,
        connection_details_fs1: ConnectionDetails,
        machine_client_scapy_fs1: MachineClient,
        request):
    """Fixture: run tcpdump on scapy machine .10"""
    yield from tcpdump_machine_client_scapy_fixture(basic_config, connection_details_fs1, machine_client_scapy_fs1, request)


@pytest.fixture(name="tcpdump_machine_client_scapy_fs2", scope="module")
def fixture_tcpdump_machine_client_scapy_fs2(
        basic_config,
        connection_details_fs2: ConnectionDetails,
        machine_client_scapy_fs2: MachineClient,
        request):
    """Fixture: run tcpdump on scapy machine .11"""
    yield from tcpdump_machine_client_scapy_fixture(basic_config, connection_details_fs2, machine_client_scapy_fs2, request)


@pytest.fixture(name="tcpdump_machine_client_scapy_fs3", scope="module")
def fixture_tcpdump_machine_client_scapy_fs3(
        basic_config: BasicConfig,
        connection_details_fs3: ConnectionDetails,
        machine_client_scapy_fs3: MachineClient,
        request):
    """Fixture: run tcpdump on scapy machine .12"""
    yield from tcpdump_machine_client_scapy_fixture(basic_config, connection_details_fs3, machine_client_scapy_fs3, request)


def reset_machine_with_arapipcd_on_machine(basic_config: BasicConfig, connection_details: ConnectionDetails, machine_client: MachineClient, enable_iam: bool = False, preallocate_threads = False):
    """Clean up machine by killing apps and daemons, clean up SHM"""
    variants: Variants = Variants()

    logger.debug(
        "Initializing machine client and preparing arapipcd to run.")
    create_arapipcd(basic_config, machine_client, enable_iam, preallocate_threads)
    yield
    logger.debug(
        "Killing all apps & daemons and removing leftover shmem files.")
    machine_client.kill_all_apps(signal=signal.Signals.SIGINT)
    machine_client.kill_all_daemons(signal=signal.Signals.SIGINT)
    with FsRemoteScp(connection_details) as remote_scp:
        consume_core_dumps(basic_config, machine_client, remote_scp)
    target_info: TargetInfo = variants.variant_data.target_info
    if target_info.operating_system.name == 'Linux':
        machine_client.execute("rm -f /dev/shm/pipc*")
        machine_client.execute("rm -f /dev/shm/*_*_*")
    elif target_info.operating_system.name == 'Neutrino':
        machine_client.execute("rm -f /dev/shmem/pipc*")
        machine_client.execute("rm -f /dev/shmem/*_*_*")


@pytest.fixture(name="reset_machine_with_arapipcd_fs1", scope="function")
def fixture_reset_machine_with_arapipcd_fs1(basic_config: BasicConfig, connection_details_fs1: ConnectionDetails, machine_client_fs1: MachineClient):
    """Fixture: Reset machine FS1"""
    yield from reset_machine_with_arapipcd_on_machine(basic_config, connection_details_fs1, machine_client_fs1)


@pytest.fixture(name="reset_machine_with_arapipcd_fs1_preallocate_threads_ON", scope="function")
def fixture_reset_machine_with_arapipcd_fs1_preallocate_threads_ON(basic_config: BasicConfig, connection_details_fs1: ConnectionDetails, machine_client_fs1: MachineClient):
    """Fixture: Reset machine FS1 and enable thread preallocation for arapipcd"""
    yield from reset_machine_with_arapipcd_on_machine(basic_config, connection_details_fs1, machine_client_fs1, preallocate_threads=True)


@pytest.fixture(name="reset_machine_with_arapipcd_fs1_iam_ON", scope="function")
def fixture_reset_machine_with_arapipcd_fs1_iam_ON(basic_config: BasicConfig, connection_details_fs1: ConnectionDetails, machine_client_fs1: MachineClient):
    """Fixture: Reset machine FS1 and start arapipcd with "--use-iam" """
    yield from reset_machine_with_arapipcd_on_machine(basic_config, connection_details_fs1, machine_client_fs1, enable_iam=True)


@pytest.fixture(name="reset_machine_with_arapipcd_fs2", scope="function")
def fixture_reset_machine_with_arapipcd_fs2(basic_config: BasicConfig, connection_details_fs2: ConnectionDetails, machine_client_fs2: MachineClient):
    """Fixture: Reset machine FS2"""
    yield from reset_machine_with_arapipcd_on_machine(basic_config, connection_details_fs2, machine_client_fs2)

@pytest.fixture(name="reset_machine_with_arapipcd_fs2_preallocate_threads_ON", scope="function")
def fixture_reset_machine_with_arapipcd_fs2_preallocate_threads_ON(basic_config: BasicConfig, connection_details_fs2: ConnectionDetails, machine_client_fs2: MachineClient):
    """Fixture: Reset machine FS2 and enable thread preallocation for arapipcd"""
    yield from reset_machine_with_arapipcd_on_machine(basic_config, connection_details_fs2, machine_client_fs2, preallocate_threads=True)


@pytest.fixture(name="reset_machine_with_arapipcd_fs2_iam_ON", scope="function")
def fixture_reset_machine_with_arapipcd_fs2_iam_ON(basic_config: BasicConfig, connection_details_fs2: ConnectionDetails, machine_client_fs2: MachineClient):
    """Fixture: Reset machine FS2 and start arapipcd with "--use-iam" """
    yield from reset_machine_with_arapipcd_on_machine(basic_config, connection_details_fs2, machine_client_fs2, enable_iam=True)


@pytest.fixture(name="reset_machine_with_arapipcd_fs3", scope="function")
def fixture_reset_machine_with_arapipcd_fs3(basic_config: BasicConfig, connection_details_fs3: ConnectionDetails, machine_client_fs3: MachineClient):
    """Fixture: Reset machine FS3"""
    yield from reset_machine_with_arapipcd_on_machine(basic_config, connection_details_fs3, machine_client_fs3)


# UT specific fixture... TODO: Align with BTs and CTs

@pytest.fixture(name="xfailed_extension")
def fixture_xfailed_extension():
    '''
    This returns the extension for the reports of xfailed tests.
    Rationale is to not make pipeline fail for xfailed tests.
    '''
    return 'xfailxml'

@pytest.fixture(name="get_ssh", scope="module")
def fixture_get_ssh(start_qemu_fs1) -> paramiko.SSHClient:
    """
    Fixture: Get SSH connection to FS1
    """
    ssh_timeout = 30.0
    ssh = paramiko.SSHClient()
    ssh.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    ssh.connect("127.0.0.1", "2210", "root", "root", timeout=ssh_timeout,
                auth_timeout=ssh_timeout, banner_timeout=ssh_timeout, allow_agent=False, look_for_keys=False)
    yield ssh
