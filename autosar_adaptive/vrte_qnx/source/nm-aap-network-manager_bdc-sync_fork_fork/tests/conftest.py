"""
Common pytest fixtures for
    - Unit Tests
    - Component Tests
    - Binary Tests
"""

import signal
import subprocess
from pytatoo.target.app_config import AppConfig
from pytatoo.target.connection_details import ConnectionDetails
from pytatoo.target.connection_details_factory import ConnectionDetailsFactory
from pytatoo.target.qemu_ctrl import QemuCtrl
from pytatoo.target.machine_client import MachineClient
from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pytatoo.variants import Variants, VariantData, TargetInfo
import logging
import os
import shutil
import paramiko
from pathlib import Path
from typing import List
import pytatoo
import pytest
import time
import re

logger = logging.getLogger()


def pytest_addoption(parser):
    """
    Add pytest options

    ini file options:
        - test_type: [Unit, Component, Binary]

    command line options:
        - '--ct': Select Software Component Test
        - '--ut': Select Unit Test
        - '--clean': Clean up the test report folder prior to the new test execution
    """
    parser.addini("test_type", type="string",
                  help="Select test type [Unit, Component, Binary]", default=None)
    parser.addoption("--ct", action="store",
                     help="Run single Component Test (manual start of qemu required!)", default=None)
    parser.addoption("--ut", action="store",
                     help="Run single Unit Test (manual start of qemu required!)", default=None)

    # CLI option to start with a clean test report folder
    parser.addoption("--clean", action="store_true",
                     help="Delete all existing test reports at the test report location prior to the test execution.")


class PytestConfig():  # pylint: disable=too-few-public-methods
    """
    Common configuration for pytest
    """
    root_dir = Path.cwd()
    bt_dir = root_dir.joinpath("_bt")
    bt_reports_dir = root_dir.joinpath("_test_reports", "_bt_reports")
    bt_qemu_config_dir = root_dir/"tests"/"VRTE_BT"/"scripts"
    bt_logs_dir = bt_dir/"logs"
    ct_dir = root_dir.joinpath("_ct")
    ct_reports_dir = root_dir.joinpath("_test_reports", "_ct_reports")
    ct_qemu_config_dir = root_dir/"tests"/"VRTE_CT"/"scripts"
    ct_logs_dir = ct_dir/"logs"
    ut_dir = root_dir.joinpath("_ut")
    ut_reports_dir = root_dir.joinpath("_test_reports", "_ut_reports")
    ut_coverage_dir = root_dir.joinpath(
        "_test_reports", "_codecoverage_reports")
    ut_qemu_config_dir = root_dir/"tests"/"VRTE_UT"/"scripts"
    ut_logs_dir = ut_dir/"logs"


@pytest.fixture(name="basic_config", scope="session")
def fixture_basic_config(request) -> PytestConfig:
    """
    Fixture: Get basic pytest configuration
    """
    config = PytestConfig()

    test_type = request.config.getini("test_type")
    if test_type == "Unit":
        test_dir = "_ut"
    elif test_type == "Component":
        test_dir =  "_ct"
    elif test_type == "Binary":
        test_dir =  "_bt"
    else:
        raise Exception('No known test_type found')

    # Load variant information from stored archive
    variants: Variants = Variants()
    variants.load_from_store(Path(Path.cwd() / test_dir / 'variant-store.tar.gz'))

    # Get information about the variant
    variant_data: VariantData = variants.variant_data

    # Get information about the target (like OS name and version)
    target_info: TargetInfo = variants.variant_data.target_info
    logging.info('os: %s v%s', target_info.operating_system.name,
                    target_info.operating_system.version)
    logging.info('architecture: %s', target_info.architecture)

    # Cleanup of temporary folder created by extracting the previously stored archive
    tmp_folders: List[Path] = variants._Variants__store_paths
    for tmp_folder in tmp_folders:
        if tmp_folder.exists():
            logger.info(f"Removing temporary folder {tmp_folder}")
            shutil.rmtree(tmp_folder)

    yield config


@pytest.fixture(name="root_test_location", scope="session")
def fixture_root_test_location(request):
    test_type = request.config.getini("test_type")
    if test_type == "Unit":
        return "VRTE_UT"
    elif test_type == "Component":
        return "VRTE_CT"
    elif test_type == "Binary":
        return "VRTE_BT"
    else:
        raise Exception('No known test_type found')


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


@pytest.fixture(name="reset_report_dir", scope="session", autouse=True)
def fixture_reset_report_dir(request, basic_config):
    cleanup = request.config.getoption("--clean")
    test_type = request.config.getini("test_type")

    if test_type == "Unit":
        if cleanup:
            # clean up UT report directories
            if basic_config.ut_reports_dir.exists():
                shutil.rmtree(basic_config.ut_reports_dir)
            if basic_config.ut_coverage_dir.exists():
                shutil.rmtree(basic_config.ut_coverage_dir)

        # create report directories if they don't exist already
        os.makedirs(basic_config.ut_reports_dir, exist_ok=True)
        os.makedirs(basic_config.ut_coverage_dir, exist_ok=True)

        # clean up and re-create UT logs folder in any case
        if basic_config.ut_logs_dir.exists():
            shutil.rmtree(basic_config.ut_logs_dir)
        os.makedirs(basic_config.ut_logs_dir)

    elif test_type == "Component":
        if cleanup:
            # clean up CT report directory
            if basic_config.ct_reports_dir.exists():
                shutil.rmtree(basic_config.ct_reports_dir)

        # create report directory if it doesn't exist already
        os.makedirs(basic_config.ct_reports_dir, exist_ok=True)

        # clean up and re-create CT logs folder in any case
        if basic_config.ct_logs_dir.exists():
            shutil.rmtree(basic_config.ct_logs_dir)
        os.makedirs(basic_config.ct_logs_dir)

    elif test_type == "Binary":
        if cleanup:
            # clean up BT report directory
            if basic_config.bt_reports_dir.exists():
                shutil.rmtree(basic_config.bt_reports_dir)

        # create report directory if it doesn't exist already
        os.makedirs(basic_config.bt_reports_dir, exist_ok=True)

        # clean up and re-create BT logs folder in any case
        if basic_config.bt_logs_dir.exists():
            shutil.rmtree(basic_config.bt_logs_dir)
        os.makedirs(basic_config.bt_logs_dir)
    else:
        raise Exception('No known test_type found')


def start_qemu_base(request, basic_config, reset_report_dir, qemu_config):
    """
    Base function for starting a qemu machine
    """
    test_dir = Path
    qemu_config_dir = Path
    test_type = request.config.getini("test_type")

    if test_type == "Unit":
        test_dir = basic_config.ut_dir
        os.makedirs(str(basic_config.ut_reports_dir), exist_ok=True)
        qemu_config_dir = basic_config.ut_qemu_config_dir
    elif test_type == "Component":
        test_dir = basic_config.ct_dir
        os.makedirs(str(basic_config.ct_reports_dir), exist_ok=True)
        qemu_config_dir = basic_config.ct_qemu_config_dir
    elif test_type == "Binary":
        test_dir: Path = basic_config.bt_dir
        os.makedirs(str(basic_config.bt_reports_dir), exist_ok=True)
        qemu_config_dir = basic_config.bt_qemu_config_dir
    else:
        raise Exception('No known test_type found')

    if not (test_dir/"qemu-disk-tmp1.qcow2").exists():
        shutil.copy(test_dir/"qemu-disk.qcow2",
                    test_dir/"qemu-disk-tmp1.qcow2")
    if not (test_dir/"qemu-disk-tmp2.qcow2").exists():
        shutil.copy(test_dir/"qemu-disk.qcow2",
                    test_dir/"qemu-disk-tmp2.qcow2")
    if not (test_dir/"qemu-disk-tmp3.qcow2").exists():
        shutil.copy(test_dir/"qemu-disk.qcow2",
                    test_dir/"qemu-disk-tmp3.qcow2")

    variants: Variants = Variants()
    target_info: TargetInfo = variants.variant_data.target_info

    qemu = QemuCtrl(
        f"{str(qemu_config_dir)}/{qemu_config}")
    qemu.start()

    return qemu


def start_scapy_base(request, basic_config, reset_report_dir, qemu_config):
    """
    Base function for starting a scapy qemu machine
    """
    test_dir = Path
    test_type = request.config.getini("test_type")

    if test_type == "Component":
        test_dir = basic_config.ct_dir
        os.makedirs(str(basic_config.ct_reports_dir), exist_ok=True)
    elif test_type == "Binary":
        test_dir: Path = basic_config.bt_dir
        os.makedirs(str(basic_config.bt_reports_dir), exist_ok=True)
    else:
        raise Exception('No known test_type found')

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

    variants: Variants = Variants()
    target_info: TargetInfo = variants.variant_data.target_info

    qemu = QemuCtrl(f"{str(basic_config.bt_qemu_config_dir)}/{qemu_config}", target_info.operating_system.name, target_info.operating_system.version)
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
def fixture_connection_details_fs1():
    """Fixture: Machine configuration FS1"""
    connection_details = ConnectionDetailsFactory().with_name('qemu').with_hostname('localhost').with_port(2210).with_credentials_from_variants().build()
    return connection_details


@pytest.fixture(name="connection_details_fs2", scope="session")
def fixture_connection_details_fs2():
    """Fixture: Machine configuration FS2"""
    connection_details = ConnectionDetailsFactory().with_name('qemu').with_hostname('localhost').with_port(2211).with_credentials_from_variants().build()
    return connection_details


@pytest.fixture(name="connection_details_fs3", scope="session")
def fixture_connection_details_fs3():
    """Fixture: Machine configuration"""
    connection_details = ConnectionDetailsFactory().with_name('qemu').with_hostname('localhost').with_port(2212).with_credentials_from_variants().build()
    return connection_details


def add_multicast_route(machine_client: MachineClient, ip=None):
    variants: Variants = Variants()
    target_info: TargetInfo = variants.variant_data.target_info
    os_name = target_info.operating_system.name
    action = 'Adding multicast route'
    if os_name == 'Linux':
        linux_mcast_route_cmd = 'route add -net 224.0.0.0 netmask 240.0.0.0 eth1'
        logger.info(f'{action}: {linux_mcast_route_cmd}')
        stdout, stderr, status = machine_client.execute(linux_mcast_route_cmd)
    elif os_name == 'Neutrino':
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


def setup_core_dumps(machine_client: MachineClient):
    variants: Variants = Variants()
    target_info: TargetInfo = variants.variant_data.target_info
    os_name = target_info.operating_system.name
    if os_name == 'Linux':
        machine_client.execute(
            '''
            mkdir -p /opt/vrte/core_dumps/linux
            echo /opt/vrte/core_dumps/linux/%e.%p.core > /proc/sys/kernel/core_pattern
            '''
        )
    elif os_name == 'Neutrino':
        machine_client.execute(
            '''
            mkdir -p /opt/vrte/core_dumps/qnx
            /proc/boot/dumper -w -n -d /opt/vrte/core_dumps/qnx &
            '''
        )
    else:
        logger.error("Unknown OS!")


@pytest.fixture(name="machine_client_fs1", scope="module")
def fixture_machine_client_fs1(start_qemu_fs1, connection_details_fs1):
    """Fixture: Machine client"""
    with MachineClient(connection_details_fs1) as machine_client:
        add_multicast_route(machine_client, '192.168.111.10')
        setup_core_dumps(machine_client)
        yield machine_client
        machine_client.kill_all_apps(signal.SIGKILL)
        machine_client.kill_all_daemons(signal.SIGINT)


@pytest.fixture(name="machine_client_fs2", scope="module")
def fixture_machine_client_fs2(start_qemu_fs2, connection_details_fs2):
    """Fixture: Machine client"""
    with MachineClient(connection_details_fs2) as machine_client:
        add_multicast_route(machine_client, '192.168.111.11')
        setup_core_dumps(machine_client)
        yield machine_client
        machine_client.kill_all_apps(signal.SIGKILL)
        machine_client.kill_all_daemons(signal.SIGINT)


@pytest.fixture(name="machine_client_fs3", scope="module")
def fixture_machine_client_fs3(start_qemu_fs3, connection_details_fs3):
    """Fixture: Machine client"""
    with MachineClient(connection_details_fs3) as machine_client:
        add_multicast_route(machine_client, '192.168.111.12')
        setup_core_dumps(machine_client)
        yield machine_client
        machine_client.kill_all_apps(signal.SIGKILL)
        machine_client.kill_all_daemons(signal.SIGINT)


@pytest.fixture(name="machine_client_scapy_fs1", scope="module")
def fixture_machine_client_scapy_fs1(start_scapy_fs1, connection_details_fs1):
    """Fixture: Machine client"""
    with MachineClient(connection_details_fs1) as machine_client:
        add_multicast_route(machine_client, '192.168.111.10')
        yield machine_client


@pytest.fixture(name="machine_client_scapy_fs2", scope="module")
def fixture_machine_client_scapy_fs2(start_scapy_fs2, connection_details_fs2):
    """Fixture: Machine client"""
    with MachineClient(connection_details_fs2) as machine_client:
        add_multicast_route(machine_client, '192.168.111.11')
        yield machine_client


@pytest.fixture(name="machine_client_scapy_fs3", scope="module")
def fixture_machine_client_scapy_fs3(start_scapy_fs3, connection_details_fs3):
    """Fixture: Machine client"""
    with MachineClient(connection_details_fs3) as machine_client:
        add_multicast_route(machine_client, '192.168.111.12')
        yield machine_client


def find_dependent_lib_paths():
    lib_paths = set()
    for root, _, files in os.walk("_bt_tools"):
        for file in files:
            if file.find(".so") != -1:
                lib_paths.add(root)
    return lib_paths


def get_executable_name_qnx(coredump_file_name: str):
    """
    Return the name of the executable that caused the core dump.
    """
    out = subprocess.check_output(
        ('coreinfo', '-l', coredump_file_name)).decode('ascii')

    r = re.search(r"soname: PIE\s+path: (.+)\n", out)
    if r:
        executable = r.group(1)
        if "tests" not in executable:
            return executable.replace('/opt/vrte/', '_bin/rb-com/')
        else:
            return executable.replace('/opt/vrte/', '_bin/')
    return None


def get_executable_name_linux(coredump_file_name: str):
    """
    Return the name of the executable that caused the core dump.
    """
    out = subprocess.check_output(['file', coredump_file_name]).decode('ascii')

    # To determine the executable path, we check the "execfn: '/opt/vrte/share/tests/.../<exe>'"
    # in the output of the file command.

    r = re.search("execfn: '(.+)', platform", out)
    if r:
        executable = r.group(1)
        if "tests" not in executable:
            return executable.replace('/opt/vrte/', '_bin/nm-network-manager/')
        else:
            return executable.replace('/opt/vrte/', '_bin/')
    return None


def print_core_dumps(dump_dir, machine_client):
    lib_paths = ':'.join(find_dependent_lib_paths())
    variants: Variants = Variants()
    target_info: TargetInfo = variants.variant_data.target_info
    os_name = target_info.operating_system.name
    if os_name == 'Linux':
        sys_root = os.getenv('OECORE_TARGET_SYSROOT')
        linux_dump_dir = dump_dir / 'linux'
        if os.path.exists(linux_dump_dir):
            for filename in os.listdir(linux_dump_dir):
                dump_file = os.path.join(linux_dump_dir, filename)
                if os.path.isfile(dump_file):
                    logger.warning(
                        f" >>>>>>>>>>>>>>>>>>>> {dump_file} <<<<<<<<<<<<<<<<<<<< ")
                    executable = get_executable_name_linux(dump_file)
                    if executable is not None:
                        gdb_cmd = f"x86_64-boschdenso-linux-gdb {executable} {dump_file} -q -iex 'set auto-load off' -iex 'set sysroot {sys_root}' -iex 'set solib-search-path {lib_paths}' -ex 'bt full' -ex 'q'"
                        logger.info(
                            "Getting core dump information: %s", gdb_cmd)
                        logger.info(os.popen(gdb_cmd).read())
                    else:
                        logger.warning(
                            f"Could not find executable for: {filename}")
    elif os_name == 'Neutrino':
        sys_root = os.getenv('QNX_TARGET')
        qnx_dump_dir = dump_dir / 'qnx'
        if os.path.exists(qnx_dump_dir):
            for filename in os.listdir(qnx_dump_dir):
                dump_file = os.path.join(qnx_dump_dir, filename)
                if os.path.isfile(dump_file):
                    logger.warning(
                        f" >>>>>>>>>>>>>>>>>>>> {dump_file} <<<<<<<<<<<<<<<<<<<< ")
                    executable = get_executable_name_qnx(dump_file)
                    if executable is not None:
                        gdb_cmd = f"ntox86_64-gdb {executable} {dump_file} -q -iex 'set auto-load off' -iex 'set sysroot {sys_root}' -iex 'set solib-search-path {lib_paths}' -ex 'bt full' -ex 'q'"
                        logger.info(
                            "Getting core dump information: %s", gdb_cmd)
                        logger.info(os.popen(gdb_cmd).read())
                    else:
                        logger.warning(
                            f"Could not find executable for: {filename}")
    else:
        logger.error("Unknown OS!")


def download_core_dumps(remote_scp, reports_dir, machine_client):
    dump_dir = Path(reports_dir) / 'core_dumps'
    dump_dir.mkdir(parents=True, exist_ok=True)
    try:
        remote_scp.download(Path('/opt/vrte/core_dumps/'), Path(dump_dir), skip_last_folder=True)
    except:
        logger.warning("Failed to download core dumps.")
    print_core_dumps(dump_dir, machine_client)


def download_reports(remote_scp, source_dir, dest_dir):
    try:
        remote_scp.download(Path(source_dir), Path(dest_dir), skip_last_folder=True)
    except:
        logger.warning("Failed to download test reports")


@pytest.fixture(name="remote_scp_fs1", scope="module")
def fixture_remote_scp_fs1(request, basic_config, start_qemu_fs1, connection_details_fs1, root_test_location, machine_client_fs1):
    """Fixture: File interface ssh FS1"""
    with FsRemoteScp(connection_details_fs1) as remote_scp:
        yield remote_scp
        test_type = request.config.getini("test_type")
        if test_type == "Unit":
            report_dir = basic_config.ut_reports_dir
        elif test_type == "Component":
            report_dir = basic_config.ct_reports_dir
        elif test_type == "Binary":
            report_dir = basic_config.bt_reports_dir
        else:
            raise Exception('No known test_type found')
        download_reports(
            remote_scp, f'/opt/vrte/share/tests/{root_test_location}/results/', Path(report_dir))
        download_core_dumps(
            remote_scp, report_dir, machine_client_fs1)


@pytest.fixture(name="remote_scp_fs2", scope="module")
def fixture_remote_scp_fs2(request, basic_config, start_qemu_fs2, connection_details_fs2, root_test_location, machine_client_fs2):
    """Fixture: File interface ssh FS2"""
    with FsRemoteScp(connection_details_fs2) as remote_scp:
        yield remote_scp
        test_type = request.config.getini("test_type")
        if test_type == "Unit":
            report_dir = basic_config.ut_reports_dir
        elif test_type == "Component":
            report_dir = basic_config.ct_reports_dir
        elif test_type == "Binary":
            report_dir = basic_config.bt_reports_dir
        else:
            raise Exception('No known test_type found')
        download_reports(
            remote_scp, f'/opt/vrte/share/tests/{root_test_location}/results/', Path(report_dir))
        download_core_dumps(
            remote_scp, report_dir, machine_client_fs2)


@pytest.fixture(name="remote_scp_fs3", scope="module")
def fixture_remote_scp_fs3(request, basic_config, start_qemu_fs3, connection_details_fs3, root_test_location, machine_client_fs3):
    """Fixture: File interface ssh FS3"""
    with FsRemoteScp(connection_details_fs3) as remote_scp:
        yield remote_scp
        test_type = request.config.getini("test_type")
        if test_type == "Unit":
            report_dir = basic_config.ut_reports_dir
        elif test_type == "Component":
            report_dir = basic_config.ct_reports_dir
        elif test_type == "Binary":
            report_dir = basic_config.bt_reports_dir
        else:
            raise Exception('No known test_type found')
        download_reports(
            remote_scp, f'/opt/vrte/share/tests/{root_test_location}/results/', Path(report_dir))
        download_core_dumps(
            remote_scp, report_dir, machine_client_fs3)


def copy_scapy_files(connection_details: ConnectionDetails, root_test_location: str):
    path = (Path('tests')/root_test_location)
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


@pytest.fixture(name="remote_scp_scapy_fs1", scope="module")
def fixture_remote_scp_scapy_fs1(
    start_scapy_fs1,
    connection_details_fs1: ConnectionDetails,
    root_test_location: str,
    basic_config
):
    """Fixture: File interface ssh"""
    with FsRemoteScp(connection_details_fs1) as remote_scp:
        copy_scapy_files(connection_details_fs1, root_test_location)
        yield remote_scp
        download_reports(remote_scp, '/opt/vrte/results/', basic_config.bt_reports_dir)


@pytest.fixture(name="remote_scp_scapy_fs2", scope="module")
def fixture_remote_scp_scapy_fs2(
    start_scapy_fs2,
    connection_details_fs2: ConnectionDetails,
    root_test_location: str,
    basic_config
):
    """Fixture: File interface ssh"""
    with FsRemoteScp(connection_details_fs2) as remote_scp:
        copy_scapy_files(connection_details_fs2, root_test_location)
        yield remote_scp
        download_reports(remote_scp, '/opt/vrte/results/', basic_config.bt_reports_dir)


@pytest.fixture(name="remote_scp_scapy_fs3", scope="module")
def fixture_remote_scp_scapy_fs3(
    start_scapy_fs3,
    connection_details_fs3: ConnectionDetails,
    root_test_location: str,
    basic_config
):
    """Fixture: File interface ssh"""
    with FsRemoteScp(connection_details_fs3) as remote_scp:
        copy_scapy_files(connection_details_fs3, root_test_location)
        yield remote_scp
        download_reports(remote_scp, '/opt/vrte/results/', basic_config.bt_reports_dir)


def remove_scapy_from_machine(machine_client: MachineClient):
    logger.info("Kill pytest processes on scapy image.")
    machine_client.kill_all_apps(signal=signal.Signals.SIGKILL)
    machine_client.purge_terminated(True)


@pytest.fixture(name="nm_config", scope="session")
def fixture_nm_config():
    tgt_bin_dir = '/opt/vrte/bin'
    nm_config = AppConfig(
        src_path=str(Path('_bin')/'nm-network-manager'/'bin'/'rb-nm'),
        tgt_path=tgt_bin_dir,
        exe_path=f'{tgt_bin_dir}/rb-nm',
        name='rb-nm',
        env={
            'LD_LIBRARY_PATH': '/opt/vrte/lib:/lib:/usr/lib:/usr/local/lib',
            'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-nm/etc/flat-cfg',
            'PROCESSIDENTIFIER': 'rb_nm'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    yield nm_config


@pytest.fixture(name="arapipcd_config", scope="session")
def fixture_arapipcd_config():
    tgt_bin_dir = '/opt/vrte/bin'
    arapipcd_config = AppConfig(
        src_path=str(Path('_bin')/'rb-com'/'bin'/'arapipcd'),
        tgt_path=tgt_bin_dir,
        exe_path=f'{tgt_bin_dir}/arapipcd',
        name='arapipcd',
        env={
            'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-nm/etc/flat-cfg',
            'LD_LIBRARY_PATH': '/opt/vrte/lib'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    yield arapipcd_config

#
# tcpdump stuff for scapy machine fs3 / 192.168.111.12
#

def start_tcpdump(machine_client: MachineClient):
    _, _, result = machine_client.execute(
        '''
        mkdir -p /opt/vrte/pcap
        # -U to write after each packet
        nohup tcpdump -n -U -i eth1 -s 0 -w /opt/vrte/pcap/tcpdump.cap &> /dev/null < /dev/null &
        ''')
    assert result == 0


def install_yocto_tools(port_number):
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


def download_pcap_files(remote_scp, source_dir, target_dir):
    try:
        remote_scp.download(Path(source_dir), Path(target_dir), skip_last_folder=True)
    except:
        logger.warning("Failed to download pcap files")


@pytest.fixture(name="tcpdump_machine_client_scapy_fs1", scope="module")
def fixture_tcpdump_machine_client_scapy_fs1(
        basic_config,
        machine_client_scapy_fs1: MachineClient,
        remote_scp_scapy_fs1: FsRemoteScp,
        connection_details_fs1: ConnectionDetails,
        request):
    """Fixture: run tcpdump in scapy machine .10"""
    install_yocto_tools(connection_details_fs1.port)
    start_tcpdump(machine_client_scapy_fs1)
    yield
    machine_client_scapy_fs1.send_signal('tcpdump', signal.SIGINT)
    time.sleep(1)
    target_dir = Path(basic_config.bt_reports_dir) / \
        'pcap_scapy_fs1' / request.module.__name__
    target_dir.mkdir(parents=True, exist_ok=True)
    download_pcap_files(remote_scp_scapy_fs1, '/opt/vrte/pcap/', Path(target_dir))


@pytest.fixture(name="tcpdump_machine_client_scapy_fs2", scope="module")
def fixture_tcpdump_machine_client_scapy_fs2(
        basic_config,
        machine_client_scapy_fs2: MachineClient,
        remote_scp_scapy_fs2: FsRemoteScp,
        connection_details_fs2: ConnectionDetails,
        request):
    """Fixture: run tcpdump in scapy machine .11"""
    install_yocto_tools(connection_details_fs2.port)
    start_tcpdump(machine_client_scapy_fs2)
    yield
    machine_client_scapy_fs2.send_signal('tcpdump', signal.SIGINT)
    time.sleep(1)
    target_dir = Path(basic_config.bt_reports_dir) / \
        'pcap_scapy_fs2' / request.module.__name__
    target_dir.mkdir(parents=True, exist_ok=True)
    download_pcap_files(remote_scp_scapy_fs2, '/opt/vrte/pcap/', Path(target_dir))


@pytest.fixture(name="tcpdump_machine_client_scapy_fs3", scope="module")
def fixture_tcpdump_machine_client_scapy_fs3(
        basic_config,
        machine_client_scapy_fs3: MachineClient,
        remote_scp_scapy_fs3: FsRemoteScp,
        connection_details_fs3: ConnectionDetails,
        request):
    """Fixture: run tcpdump in scapy machine .12"""
    install_yocto_tools(connection_details_fs3.port)
    start_tcpdump(machine_client_scapy_fs3)
    yield
    machine_client_scapy_fs3.send_signal('tcpdump', signal.SIGINT)
    time.sleep(1)
    target_dir = Path(basic_config.bt_reports_dir) / \
        'pcap_scapy_fs3' / request.module.__name__
    target_dir.mkdir(parents=True, exist_ok=True)
    download_pcap_files(remote_scp_scapy_fs3, '/opt/vrte/pcap/', Path(target_dir))


def create_arapipcd(machine_client):
    tgt_bin_dir = '/opt/vrte/bin'
    arapipcd_config = AppConfig(
        src_path=str(Path('_bt_tools')/'com-communication-manager'/'rb-com'/'bin'/'arapipcd'),
        tgt_path=tgt_bin_dir,
        exe_path=f'{tgt_bin_dir}/arapipcd',
        name='arapipcd',
        env={
            'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-nm/etc/flat-cfg',
            'LD_LIBRARY_PATH': '/opt/vrte/lib'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    def checkstatus_arapipcd(line):
        return True
    arapipcd = machine_client.create_daemon(arapipcd_config)


def kill_apps_and_daemons_restart_arapipcd_on_machine(machine_client: MachineClient):
    logger.info(
        "Kill any apps and daemons on adaptive image.")
    machine_client.kill_all_apps(signal=signal.Signals.SIGKILL)
    time.sleep(1)
    machine_client.kill_all_daemons(signal=signal.Signals.SIGKILL)
    time.sleep(1)
    machine_client.purge_terminated(True)
    variants: Variants = Variants()
    target_info: TargetInfo = variants.variant_data.target_info
    os_name = target_info.operating_system.name
    if os_name == 'Linux':
        machine_client.execute("rm -f /dev/shm/pipc*")
        machine_client.execute("rm -f /dev/shm/*_*_*")
    elif os_name == 'Neutrino':
        machine_client.execute("rm -f /dev/shmem/pipc*")
        machine_client.execute("rm -f /dev/shmem/*_*_*")
    arapipcd = create_arapipcd(machine_client)
    return arapipcd


@pytest.fixture(name="kill_apps_and_daemons_restart_arapipcd_fs1", scope="function")
def fixture_kill_apps_and_daemons_restart_arapipcd_fs1(machine_client_fs1: MachineClient):
    yield kill_apps_and_daemons_restart_arapipcd_on_machine(machine_client=machine_client_fs1)


@pytest.fixture(name="kill_apps_and_daemons_restart_arapipcd_fs2", scope="function")
def fixture_kill_apps_and_daemons_restart_arapipcd_fs2(machine_client_fs2: MachineClient):
    yield kill_apps_and_daemons_restart_arapipcd_on_machine(machine_client=machine_client_fs2)


@pytest.fixture(name="kill_apps_and_daemons_restart_arapipcd_fs3", scope="function")
def fixture_kill_apps_and_daemons_restart_arapipcd_fs3(machine_client_fs3: MachineClient):
    yield kill_apps_and_daemons_restart_arapipcd_on_machine(machine_client=machine_client_fs3)


@pytest.fixture(name="xfailed_extension")
def fixture_xfailed_extension():
    '''
    This returns the extension for the reports of xfailed tests.
    Rationale is to not make pipeline fail for xfailed tests.
    '''
    return 'xfailxml'

# UT specific fixture... TODO: Align with VRTE_BT and VRTE_CT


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
