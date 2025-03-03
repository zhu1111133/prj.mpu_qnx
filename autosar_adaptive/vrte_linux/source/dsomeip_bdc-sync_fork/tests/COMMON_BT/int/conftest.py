"""
Pytest fixtures for Binary Test
"""

import signal
import subprocess
from pytatoo import App, AppConfig, MachineConfig, QemuCtrl, MachineClient, FileInterfaceSsh
import logging
import os
import shutil
from pathlib import Path
import pytatoo
import pytest
import time
import pexpect

logger = logging.getLogger()

@pytest.fixture(name="root_test_location", scope="session")
def fixture_root_test_location():
    return 'BTs'

def start_qemu_base(request, basic_config, reset_report_dir, qemu_config):
    """
    Base function for starting a qemu machine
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

    if not (test_dir/"qemu-disk-tmp1.qcow2").exists():
        shutil.copy(test_dir/"qemu-disk.qcow2",
                    test_dir/"qemu-disk-tmp1.qcow2")
    if not (test_dir/"qemu-disk-tmp2.qcow2").exists():
        shutil.copy(test_dir/"qemu-disk.qcow2",
                    test_dir/"qemu-disk-tmp2.qcow2")
    if not (test_dir/"qemu-disk-tmp3.qcow2").exists():
        shutil.copy(test_dir/"qemu-disk.qcow2",
                    test_dir/"qemu-disk-tmp3.qcow2")

    qemu = pytatoo.QemuCtrl(
        f"{str(basic_config.bt_qemu_config_dir)}/{qemu_config}")
    qemu.start()

    return qemu


@pytest.fixture(name="start_qemu_fs1", scope="module")
def fixture_start_qemu_fs1(request, basic_config, reset_report_dir):
    """Fixture: Start FS1 qemu machine"""
    qemu_vm: QemuCtrl = start_qemu_base(request, basic_config, reset_report_dir, 'qemu_config_FS1.json')
    yield qemu_vm
    try:
        qemu_vm.stop()
    except pexpect.exceptions.ExceptionPexpect:
        logger.warning("Exception occured during closing pexpect QEMU")


@pytest.fixture(name="start_qemu_fs2", scope="module")
def fixture_start_qemu_fs2(request, basic_config, reset_report_dir):
    """Fixture: Start FS2 qemu machine"""
    qemu_vm: QemuCtrl = start_qemu_base(request, basic_config, reset_report_dir, 'qemu_config_FS2.json')
    yield qemu_vm
    try:
        qemu_vm.stop()
    except pexpect.exceptions.ExceptionPexpect:
        logger.warning("Exception occured during closing pexpect QEMU")

@pytest.fixture(name="start_qemu_fs3", scope="module")
def fixture_start_qemu_fs3(request, basic_config, reset_report_dir):
    """Fixture: Start FS3 qemu machine"""
    qemu_vm: QemuCtrl = start_qemu_base(request, basic_config, reset_report_dir, 'qemu_config_FS3.json')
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


@pytest.fixture(name="machine_config_fs2", scope="session")
def fixture_machine_config_fs2():
    """Fixture: Machine configuration FS2"""
    machine_configuration = {
        "name": "qemu",
        "ip": "127.0.0.1",
        "port": 2211,
        "username": "root",
        "password": "root",
    }
    machine_config = pytatoo.MachineConfig(machine_configuration)
    return machine_config


@pytest.fixture(name="machine_config_fs3", scope="session")
def fixture_machine_config_fs3():
    """Fixture: Machine configuration"""
    machine_configuration = {
        "name": "qemu",
        "ip": "127.0.0.1",
        "port": 2212,
        "username": "root",
        "password": "root",
    }
    machine_config = MachineConfig(machine_configuration)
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

def setup_core_dumps(machine_client: MachineClient):
    os_name = machine_client.get_os_info().name
    if os_name == 'Linux':
        machine_client.execute(
            '''
            mkdir -p /opt/vrte/core_dumps/linux
            echo /opt/vrte/core_dumps/linux/%e.%p.core > /proc/sys/kernel/core_pattern
            '''
        )
    elif os_name == 'QNX':
        machine_client.execute(
            '''
            mkdir -p /opt/vrte/core_dumps/qnx
            /proc/boot/dumper -w -n -d /opt/vrte/core_dumps/qnx &
            '''
        )
    else:
        logger.error("Unknown OS!")

@pytest.fixture(name="machine_client_fs1", scope="module")
def fixture_machine_client_fs1(start_qemu_fs1, machine_config_fs1):
    """Fixture: Machine client"""
    with pytatoo.MachineClient(machine_config_fs1) as machine_client:
        add_multicast_route(machine_client, '192.168.111.10')
        setup_core_dumps(machine_client)
        yield machine_client
        machine_client.kill_all_apps(signal.SIGKILL)
        machine_client.kill_all_daemons(signal.SIGINT)


@pytest.fixture(name="machine_client_fs2", scope="module")
def fixture_machine_client_fs2(start_qemu_fs2, machine_config_fs2):
    """Fixture: Machine client"""
    with pytatoo.MachineClient(machine_config_fs2) as machine_client:
        add_multicast_route(machine_client, '192.168.111.11')
        setup_core_dumps(machine_client)
        yield machine_client
        machine_client.kill_all_apps(signal.SIGKILL)
        machine_client.kill_all_daemons(signal.SIGINT)

@pytest.fixture(name="machine_client_fs3", scope="module")
def fixture_machine_client_fs3(start_qemu_fs3, machine_config_fs3):
    """Fixture: Machine client"""
    with pytatoo.MachineClient(machine_config_fs3) as machine_client:
        add_multicast_route(machine_client, '192.168.111.12')
        setup_core_dumps(machine_client)
        yield machine_client
        machine_client.kill_all_apps(signal.SIGKILL)
        machine_client.kill_all_daemons(signal.SIGINT)


def find_dependent_lib_paths():
    lib_paths = set()
    for root, _, files in os.walk("_bt_tools"):
        for file in files:
            if file.find(".so") != -1:
                lib_paths.add(root)
    return lib_paths


def find_executable(name):
    for root, _, files in os.walk("_bin"):
        for file in files:
            if file.find(name) != -1:
                return os.path.join(root, file)
    return ""


def print_core_dumps(dump_dir, machine_client):
    lib_paths = ':'.join(find_dependent_lib_paths())
    os_name = machine_client.get_os_info().name
    if os_name == 'Linux':
        sys_root = os.getenv('OECORE_TARGET_SYSROOT')
        linux_dump_dir = dump_dir / 'linux'
        if os.path.exists(linux_dump_dir):
            for filename in os.listdir(linux_dump_dir):
                dump_file = os.path.join(linux_dump_dir, filename)
                if os.path.isfile(dump_file):
                    logger.warning(f" >>>>>>>>>>>>>>>>>>>> {dump_file} <<<<<<<<<<<<<<<<<<<< ")
                    executable = find_executable(filename[:filename.index(".")])
                    if(executable != ""):
                        logger.info(os.popen(f"x86_64-boschdenso-linux-gdb {executable} {dump_file} -q -iex 'set auto-load off' -iex 'set sysroot {sys_root}' -iex 'set solib-search-path {lib_paths}' -ex 'bt full' -ex 'q'").read())
                    else:
                        logger.warning(f"Could not find executable for: {filename}")
    elif os_name == 'QNX':
        sys_root = os.getenv('QNX_TARGET')
        qnx_dump_dir = dump_dir / 'qnx'
        if os.path.exists(qnx_dump_dir):
            for filename in os.listdir(qnx_dump_dir):
                dump_file = os.path.join(qnx_dump_dir, filename)
                if os.path.isfile(dump_file):
                    logger.warning(f" >>>>>>>>>>>>>>>>>>>> {dump_file} <<<<<<<<<<<<<<<<<<<< ")
                    executable = find_executable(filename[:filename.index(".")])
                    if(executable != ""):
                        logger.info(os.popen(f"ntox86_64-gdb {executable} {dump_file} -q -iex 'set auto-load off' -iex 'set sysroot {sys_root}' -iex 'set solib-search-path {lib_paths}' -ex 'bt full' -ex 'q'").read())
                    else:
                        logger.warning(f"Could not find executable for: {filename}")
    else:
        logger.error("Unknown OS!")


def download_core_dumps(ssh, reports_dir, machine_client):
    dump_dir = Path(reports_dir) / 'core_dumps'
    dump_dir.mkdir(parents=True, exist_ok=True)
    try:
        ssh.download(f'/opt/vrte/core_dumps/', str(dump_dir))
    except:
        logger.warning("Failed to download core dumps.")
    print_core_dumps(dump_dir, machine_client)


@pytest.fixture(name="ssh_fs1", scope="module")
def fixture_ssh_fs1(start_qemu_fs1, machine_config_fs1, root_test_location, machine_client_fs1):
    """Fixture: File interface ssh FS1"""
    with pytatoo.FileInterfaceSsh(machine_config_fs1) as ssh:
        yield ssh
        ssh.download(f'/opt/vrte/share/tests/{root_test_location}/results/', './_test_reports/_bt_reports/')
        download_core_dumps(ssh, './_test_reports/_bt_reports/', machine_client_fs1)


@pytest.fixture(name="ssh_fs2", scope="module")
def fixture_ssh_fs2(start_qemu_fs2, machine_config_fs2, root_test_location, machine_client_fs2):
    """Fixture: File interface ssh FS2"""
    with pytatoo.FileInterfaceSsh(machine_config_fs2) as ssh:
        yield ssh
        ssh.download(f'/opt/vrte/share/tests/{root_test_location}/results/', './_test_reports/_bt_reports/')
        download_core_dumps(ssh, './_test_reports/_bt_reports/', machine_client_fs2)

@pytest.fixture(name="ssh_fs3", scope="module")
def fixture_ssh_fs3(start_qemu_fs3, machine_config_fs3, root_test_location, machine_client_fs3):
    """Fixture: File interface ssh FS3"""
    with pytatoo.FileInterfaceSsh(machine_config_fs3) as ssh:
        yield ssh
        ssh.download(f'/opt/vrte/share/tests/{root_test_location}/results/', './_test_reports/_bt_reports/')
        download_core_dumps(ssh, './_test_reports/_bt_reports/', machine_client_fs3)


@pytest.fixture(name="someip_domain_gateway_config", scope="session")
def fixture_someip_domain_gateway_config():
    tgt_bin_dir = '/opt/vrte/bin'
    someip_domain_gateway_config = AppConfig(
        src_path=str(Path('_bin')/'rb-com'/'bin'/'someip_domain_gateway'),
        tgt_path=tgt_bin_dir,
        exe_path=f'{tgt_bin_dir}/someip_domain_gateway',
        name='someip_domain_gateway',
        env={
            'LD_LIBRARY_PATH': '/opt/vrte/lib',
            'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg',
            'PROCESSIDENTIFIER': 'someip_domain_gateway',
            'DSOMEIP_CONFIGURATION': ''
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    yield someip_domain_gateway_config


@pytest.fixture(name="arapipcd_config", scope="session")
def fixture_arapipcd_config():
    tgt_bin_dir = '/opt/vrte/bin'
    arapipcd_config = AppConfig(
        src_path=str(Path('_bin')/'rb-com'/'bin'/'arapipcd'),
        tgt_path=tgt_bin_dir,
        exe_path=f'{tgt_bin_dir}/arapipcd',
        name='arapipcd',
        env={
            'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg',
            'LD_LIBRARY_PATH': '/opt/vrte/lib'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    yield arapipcd_config


@pytest.fixture(name="crypto_daemon_config", scope="session")
def fixture_crypto_daemon_config():
    tgt_bin_dir = '/opt/vrte/crypto_daemon/bin'
    crypto_daemon_config = AppConfig(
        src_path=str(Path('_bt_tools')/'crypto-udsshm'/'crypto_daemon'/'bin'/'crypto_daemon'),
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


def kill_apps_and_daemons_on_machine(machine_client: MachineClient):
    logger.info("Kill any apps and daemons")
    machine_client.kill_all_apps(signal=signal.Signals.SIGKILL)
    time.sleep(1)
    machine_client.kill_all_daemons(signal=signal.Signals.SIGINT)
    time.sleep(1)
    machine_client.daemons = []
    machine_client.apps = []
    os_name = machine_client.get_os_info().name
    if os_name == 'Linux':
        machine_client.execute("rm -f /dev/shm/pipc*")
        machine_client.execute("rm -f /dev/shm/000*")
    elif os_name == 'QNX':
        machine_client.execute("rm -f /dev/shmem/pipc*")
        machine_client.execute("rm -f /dev/shmem/000*")


@pytest.fixture(name="kill_apps_and_daemons_fs1", scope="function")
def fixture_kill_apps_and_daemon_fs1(machine_client_fs1: MachineClient):
    yield kill_apps_and_daemons_on_machine(machine_client=machine_client_fs1)


@pytest.fixture(name="kill_apps_and_daemons_fs2", scope="function")
def fixture_kill_apps_and_daemons_fs2(machine_client_fs2: MachineClient):
    yield kill_apps_and_daemons_on_machine(machine_client=machine_client_fs2)

@pytest.fixture(name="kill_apps_and_daemons_fs3", scope="function")
def fixture_kill_apps_and_daemons_fs3(machine_client_fs3: MachineClient):
    yield kill_apps_and_daemons_on_machine(machine_client=machine_client_fs3)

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
    result = subprocess.check_output(install_cmd, shell=True, text=True)
    logger.info(result)


@pytest.fixture(name="machine_client_scapy_fs3", scope="module")
def fixture_machine_client_scapy_fs3(start_scapy_fs3, machine_config_fs3):
    """Fixture: Machine client"""
    with MachineClient(machine_config_fs3) as machine_client:
        add_multicast_route(machine_client, '192.168.111.12')
        yield machine_client


@pytest.fixture(name="tcpdump_machine_client_scapy_fs3", scope="module")
def fixture_tcpdump_machine_client_scapy_fs3(
    machine_client_scapy_fs3: MachineClient,
    ssh_scapy_fs3: FileInterfaceSsh,
    machine_config_fs3: MachineConfig,
    request):
    """Fixture: run tcpdump in scapy machine .12"""
    install_yocto_tools(machine_config_fs3.port)
    start_tcpdump(machine_client_scapy_fs3)
    yield
    machine_client_scapy_fs3.send_signal('tcpdump', signal.SIGINT)
    time.sleep(1)
    target_dir = f'./_bt/BTReports/pcap_scapy_fs3/{request.module.__name__}'
    Path(target_dir).mkdir(parents=True, exist_ok=True)
    ssh_scapy_fs3.download('/opt/vrte/pcap/', target_dir)


@pytest.fixture(name="ssh_scapy_fs3", scope="module")
def fixture_ssh_scapy_fs3(start_scapy_fs3, machine_config_fs3: MachineConfig, root_test_location):
    """Fixture: File interface ssh"""
    with FileInterfaceSsh(machine_config_fs3) as ssh:
        # copy_scapy_files(machine_config_fs3, root_test_location)
        yield ssh


@pytest.fixture(name="start_scapy_fs3", scope="module")
def fixture_start_scapy_fs3(request, basic_config, reset_report_dir):
    """Start scapy machine .12"""
    vm = fixture_start_scapy_base(request, basic_config, reset_report_dir, 'qemu_config_scapy_fs3.json')
    yield vm
    try:
        vm.stop()
    except pexpect.exceptions.ExceptionPexpect:
        logger.warning("Exception occured during closing pexpect QEMU")


def fixture_start_scapy_base(request, basic_config, reset_report_dir, qemu_config):
    """
    Fixture: Start qemu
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

    scapy_qemu_dir = test_dir/"scapy"/"qemu"
    if not (test_dir/"qemu-disk-scapy-tmp1.qcow2").exists():
        shutil.copy(scapy_qemu_dir/"yocto-poky-rfs-scapy.qcow2", scapy_qemu_dir/"scapy-disk-tmp1.qcow2")
    if not (test_dir/"qemu-disk-scapy-tmp2.qcow2").exists():
        shutil.copy(scapy_qemu_dir/"yocto-poky-rfs-scapy.qcow2", scapy_qemu_dir/"scapy-disk-tmp2.qcow2")
    if not (test_dir/"qemu-disk-scapy-tmp3.qcow2").exists():
        shutil.copy(scapy_qemu_dir/"yocto-poky-rfs-scapy.qcow2", scapy_qemu_dir/"scapy-disk-tmp3.qcow2")

    qemu = QemuCtrl(f"{str(basic_config.bt_qemu_config_dir)}/{qemu_config}")
    qemu.start()

    return qemu
