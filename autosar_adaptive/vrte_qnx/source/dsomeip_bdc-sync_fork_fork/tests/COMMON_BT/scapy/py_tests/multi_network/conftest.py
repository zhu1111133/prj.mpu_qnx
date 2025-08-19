"""
Multi-network-specific fixtures
"""

import subprocess
import pexpect
import time
from pytatoo.target import App, AppConfig, QemuCtrl, ConnectionDetailsFactory
from pytatoo.target.machine_client import MachineClient
from pytatoo.target.connection_details import ConnectionDetails
from pytatoo.fs import FsRemoteScp
from pytatoo.target import App, AppConfig
import logging
import os
from typing import List, NamedTuple
import shutil
from pathlib import Path
import pytest
import signal
import subprocess
from utils.cpu_load_utils import *
from ..utils import *

class OsInfo(NamedTuple):
    """os information"""
    name: str
    release: str

def get_os_info(machine_client: MachineClient):
    _, stdout, _ = machine_client.ssh_client.exec_command("uname -sr", get_pty=False)   # nosec B601:paramiko_calls
    info = stdout.readline()
    logger.info("Getting os info: %s", info)
    name, release = info.split()
    os_info = OsInfo(name, release)
    return os_info

logger = logging.getLogger(__name__)


def add_multicast_route(machine_client: MachineClient, netif, ip, mcast_ip, mcast_netmask):
    os_name = get_os_info(machine_client).name
    action = 'Adding multicast route'
    if os_name == 'Linux':
        linux_mcast_route_cmd = f'route add -net {mcast_ip} netmask {mcast_netmask} {netif}'
        logger.info(f'{action}: {linux_mcast_route_cmd}')
        stdout, stderr, status = machine_client.execute(linux_mcast_route_cmd)
    elif os_name == 'QNX':
        if ip is None:
            raise RuntimeError(f'Invalid IP for QNX machine: {ip}')
        qnx_mcast_route_cmd = f'route -n add {mcast_ip} -netmask {mcast_netmask} {ip}'
        logger.info(f'{action}: {qnx_mcast_route_cmd}')
        stdout, stderr, status = machine_client.execute(qnx_mcast_route_cmd)
    else:
        logger.error("Unknown OS!")
        status = 1
    if status != 0:
        logger.error(f'{action} failed!')

qemu = None


def start_qemu_linux(machine_index):
    rfs = "_bt/yocto-poky-rfs.qcow2"
    if machine_index == 1:
        temp_rfs = '_bt/rfs-net1.qcow2'
        os.system(f"cp {rfs} {temp_rfs}")
        start_command = f'qemu-system-x86_64 -m 1024 -smp 1 -kernel _bt/bzImage -drive if=none,file={temp_rfs},id=hda,format=qcow2 -device ide-hd,bus=ide.0,drive=hda -drive if=none,file=_bt/qemu-disk-tmp1.qcow2,id=hdb,format=qcow2 -device ide-hd,bus=ide.0,drive=hdb -append "root=/dev/hda console=ttyS0 net.ifnames=0" -netdev user,id=net0,net=192.168.115.0/24,hostfwd=tcp::2210-192.168.115.20:22,hostfwd=tcp::8010-192.168.115.20:8000,hostfwd=tcp::3490-192.168.115.20:3490,hostfwd=tcp::13410-192.168.115.20:13400,hostfwd=tcp::31337-192.168.115.20:31337 -device virtio-net,mac=52:54:00:12:34:71,netdev=net0 -netdev socket,id=net1,mcast=230.0.0.2:5432 -device virtio-net,mac=52:54:00:12:34:72,netdev=net1 -netdev socket,id=net2,mcast=230.0.0.1:5432 -device virtio-net,mac=52:54:00:12:34:73,netdev=net2 -nographic -accel kvm'
    elif machine_index == 2:
        temp_rfs = '_bt/rfs-net2.qcow2'
        os.system(f"cp {rfs} {temp_rfs}")
        start_command = f'qemu-system-x86_64 -m 1024 -smp 1 -kernel _bt/bzImage -drive if=none,file={temp_rfs},id=hda,format=qcow2 -device ide-hd,bus=ide.0,drive=hda -drive if=none,file=_bt/qemu-disk-tmp2.qcow2,id=hdb,format=qcow2 -device ide-hd,bus=ide.0,drive=hdb -append "root=/dev/hda console=ttyS0 net.ifnames=0" -netdev user,id=net0,net=192.168.115.0/24,hostfwd=tcp::2211-192.168.115.20:22,hostfwd=tcp::8011-192.168.115.20:8000,hostfwd=tcp::3491-192.168.115.20:3490,hostfwd=tcp::13411-192.168.115.20:13400,hostfwd=tcp::31338-192.168.115.20:31337 -device virtio-net,mac=52:54:00:12:34:81,netdev=net0 -netdev socket,id=net1,mcast=230.0.0.2:5432 -device virtio-net,mac=52:54:00:12:34:82,netdev=net1 -netdev socket,id=net2,mcast=230.0.0.1:5432 -device virtio-net,mac=52:54:00:12:34:83,netdev=net2 -nographic -accel kvm'

    qemu = pexpect.spawn(start_command)
    # Use qemu monitor mode to generate log output to expect (up and running indication)
    qemu.sendcontrol("a")
    qemu.send("c")
    qemu.expect("(qemu)")
    qemu.sendcontrol("a")
    qemu.send("c")
    startup_timeout = 120
    qemu.expect("RTA-VRTE-LINUX", timeout=startup_timeout)

    # Step from RTA-VRTE-LINUX to login can sometimes be very slow
    # we use a very long timeout and not the internal expect_timeout
    qemu.expect("qemux86-64 login:", timeout=startup_timeout)
    qemu.sendline("root")

    # Reaction after enter the password can be very long therefore
    # we use a very long timeout and not the internal expect_timeout
    qemu.expect("root@qemux86-64:", timeout=startup_timeout)
    qemu.sendline("passwd")
    qemu.expect("New password:")
    qemu.sendline("root")
    qemu.expect("Retype new password:")
    qemu.sendline("root")
    qemu.expect("passwd: password updated successfully")
    qemu.expect("root@qemux86-64:", timeout=startup_timeout)
    logger.warning("after final pass change")
    return qemu

def download_files(machine_config: ConnectionDetails, remote_file_pattern: str, local_dir: str):
    username = machine_config.username
    remote_host = machine_config.hostname
    port = machine_config.port
    password = machine_config.password
    command = f'sshpass -p {password} scp -q {SSH_IGNORE_KEY} -P {port} {username}@{remote_host}:{remote_file_pattern} {local_dir}'
    process = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.PIPE, shell=True)
    (out, err) = process.communicate()
    if out:
        logger.warning(f"Download stdout: {out.decode('ascii')} for command: {command}")
    if err:
        logger.warning(f"Download stderr: {err.decode('ascii')} for command: {command}")

def download_malloc_logs(machine_client: MachineClient, machine_config: ConnectionDetails, malloc_stats_file, target_dir):
    os_name = get_os_info(machine_client).name
    if os_name == 'QNX':
        logger.info('Downloading malloc logs from %s:%s', machine_config.hostname, machine_config.port)
        target_dir /= f'{machine_config.port}'
        target_dir.mkdir(parents=True, exist_ok=True)
        download_files(machine_config, malloc_stats_file, target_dir)

def start_qemu_qnx(machine_index):
    logger.warning('QNX')
    if machine_index == 1:
        start_command = 'qemu-system-x86_64 -m 1024 -smp 1 -kernel _bt/qnx-x86_64-qemu.elf -drive if=none,file=_bt/qemu-disk-tmp1.qcow2,id=hda,format=qcow2 -device virtio-blk-pci,drive=hda,id=virtblk0 -netdev user,id=net0,net=192.168.115.0/24,hostfwd=tcp::2210-192.168.115.20:22,hostfwd=tcp::8010-192.168.115.20:8000,hostfwd=tcp::3490-192.168.115.20:3490,hostfwd=tcp::13410-192.168.115.20:13400,hostfwd=tcp::31337-192.168.115.20:31337 -device virtio-net,mac=52:54:00:12:34:71,netdev=net0 -netdev socket,id=net1,mcast=230.0.0.2:5432 -device virtio-net,mac=52:54:00:12:34:72,netdev=net1 -netdev socket,id=net2,mcast=230.0.0.1:5432 -device virtio-net,mac=52:54:00:12:34:73,netdev=net2 -nographic -accel kvm'
    elif machine_index == 2:
        start_command = 'qemu-system-x86_64 -m 1024 -smp 1 -kernel _bt/qnx-x86_64-qemu.elf -drive if=none,file=_bt/qemu-disk-tmp2.qcow2,id=hda,format=qcow2 -device virtio-blk-pci,drive=hda,id=virtblk0 -netdev user,id=net0,net=192.168.115.0/24,hostfwd=tcp::2211-192.168.115.20:22,hostfwd=tcp::8011-192.168.115.20:8000,hostfwd=tcp::3491-192.168.115.20:3490,hostfwd=tcp::13411-192.168.115.20:13400,hostfwd=tcp::31338-192.168.115.20:31337 -device virtio-net,mac=52:54:00:12:34:81,netdev=net0 -netdev socket,id=net1,mcast=230.0.0.2:5432 -device virtio-net,mac=52:54:00:12:34:82,netdev=net1 -netdev socket,id=net2,mcast=230.0.0.1:5432 -device virtio-net,mac=52:54:00:12:34:83,netdev=net2 -nographic -accel kvm'

    qemu = pexpect.spawn(start_command)
    # Use qemu monitor mode to generate log output to expect (up and running indication)
    qemu.sendcontrol("a")
    qemu.send("c")
    qemu.expect("(qemu)")
    qemu.sendcontrol("a")
    qemu.send("c")
    startup_timeout = 120
    qemu.expect("Starting shell ...", timeout=startup_timeout)
    logger.warning('qnx started')
    return qemu


def fixture_start_qemu_base(request, basic_config, reset_report_dir, machine_index):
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

    for i in range(1,4):
        if not (test_dir/f"qemu-disk-tmp{i}.qcow2").exists():
            shutil.copy(test_dir/"qemu-disk.qcow2",
                        test_dir/f"qemu-disk-tmp{i}.qcow2")

    # qemu = QemuCtrl(f"{str(basic_config.bt_qemu_config_dir)}/{qemu_config}")
    # qemu.start()

    with open('environment.sh.env', 'rt') as env_file:
        os_name = any([ line.startswith('QNX_BASE') for line in env_file.readlines() ]) and 'QNX' or 'Linux'
    #os_name = 'QNX_BASE' in os.environ and 'QNX' or 'Linux'
    if os_name == 'Linux':
        qemu = start_qemu_linux(machine_index)
    else:
        qemu = start_qemu_qnx(machine_index)
    return qemu


@pytest.fixture(name="start_qemu_fs1", scope="module")
def fixture_start_qemu_fs1(request, basic_config, reset_report_dir):
    """Start FS1 qemu machine"""
    vm = fixture_start_qemu_base(
        request, basic_config, reset_report_dir, 1)
    yield vm
    try:
        vm.close()
    except pexpect.exceptions.ExceptionPexpect:
        logger.warning("Exception occured during closing pexpect QEMU")


@pytest.fixture(name="machine_client_fs1", scope="module")
def fixture_machine_client_fs1(start_qemu_fs1, machine_config_fs1, malloc_stats_file_pattern, request, basic_config):
    """Fixture: Machine client"""
    with MachineClient(machine_config_fs1) as machine_client:
        #setup_core_dumps(machine_client)
        machine_client.execute(f'rm -f {malloc_stats_file_pattern}')
        yield machine_client
        machine_client.kill_all_apps(signal.SIGKILL)
        machine_client.kill_all_daemons(signal.SIGINT)
        target_dir = Path(basic_config.bt_reports_dir) / 'malloc_stats' / request.module.__name__
        download_malloc_logs(machine_client, machine_config_fs1, malloc_stats_file_pattern, target_dir)

@pytest.fixture(name="start_qemu_fs2", scope="module")
def fixture_start_qemu_fs2(request, basic_config, reset_report_dir):
    """Start FS2 qemu machine"""
    vm = fixture_start_qemu_base(
        request, basic_config, reset_report_dir, 2)
    yield vm
    try:
        vm.close()
    except pexpect.exceptions.ExceptionPexpect:
        logger.warning("Exception occured during closing pexpect QEMU")


@pytest.fixture(name="machine_client_fs2", scope="module")
def fixture_machine_client_fs2(start_qemu_fs2, machine_config_fs2, malloc_stats_file_pattern, request, basic_config):
    """Fixture: Machine client"""
    with MachineClient(machine_config_fs2) as machine_client:
        #setup_core_dumps(machine_client)
        machine_client.execute(f'rm -f {malloc_stats_file_pattern}')
        yield machine_client
        machine_client.kill_all_apps(signal.SIGKILL)
        machine_client.kill_all_daemons(signal.SIGINT)
        target_dir = Path(basic_config.bt_reports_dir) / 'malloc_stats' / request.module.__name__
        download_malloc_logs(machine_client, machine_config_fs2, malloc_stats_file_pattern, target_dir)

def config_network(machine_client: MachineClient, netif, ip, netmask, mcast_ip, mcast_netmask):
    os_name = get_os_info(machine_client).name
    action = 'Configuring network '
    machine_client.execute(f"ifconfig {netif} {ip} netmask {netmask}")
    add_multicast_route(machine_client, netif, ip, mcast_ip, mcast_netmask)


@pytest.fixture(name="config_network_fs1", scope="module")
def fixture_config_network_fs1(machine_client_fs1: MachineClient):
    machine_client = machine_client_fs1
    os_name = get_os_info(machine_client).name
    if os_name == 'Linux':
        config_network(machine_client, "eth1", "192.168.111.10", "255.255.255.0", "224.0.0.0", "240.0.0.0")
        config_network(machine_client, "eth2", "10.2.0.5", "255.255.255.0", "231.1.13.0", "255.255.255.0")
    else:
        config_network(machine_client, "vt1", "192.168.111.10", "255.255.255.0", "224.0.0.0", "240.0.0.0")
        config_network(machine_client, "vt2", "10.2.0.5", "255.255.255.0", "231.1.13.0", "255.255.255.0")


@pytest.fixture(name="config_network_fs2", scope="module")
def fixture_config_network_fs2(machine_client_fs2: MachineClient):
    machine_client = machine_client_fs2
    os_name = get_os_info(machine_client).name
    if os_name == 'Linux':
        config_network(machine_client, "eth1", "192.168.111.11", "255.255.255.0", "224.0.0.0", "240.0.0.0")
        config_network(machine_client, "eth2", "10.2.0.6", "255.255.255.0", "231.1.13.0", "255.255.255.0")
    else:
        config_network(machine_client, "vt1", "192.168.111.11", "255.255.255.0", "224.0.0.0", "240.0.0.0")
        config_network(machine_client, "vt2", "10.2.0.6", "255.255.255.0", "231.1.13.0", "255.255.255.0")

@pytest.fixture(name="machine_client_scapy_fs2", scope="module")
def fixture_machine_client_scapy_fs2(start_scapy_fs2, machine_config_fs2):
    """Fixture: Machine client"""
    with MachineClient(machine_config_fs2) as machine_client:
        yield machine_client

@pytest.fixture(name="machine_client_scapy_fs3", scope="module")
def fixture_machine_client_scapy_fs3(start_scapy_fs3, machine_config_fs3):
    """Fixture: Machine client"""
    with MachineClient(machine_config_fs3) as machine_client:
        yield machine_client

@pytest.fixture(name="start_scapy_fs3", scope="module")
def fixture_start_scapy_fs3(request, basic_config, reset_report_dir):
    """Start scapy machine .12"""
    vm = fixture_start_scapy_base(
        request, basic_config, reset_report_dir, 3)
    yield vm
    try:
        vm.close()
    except pexpect.exceptions.ExceptionPexpect:
        logger.warning("Exception occured during closing pexpect QEMU")

@pytest.fixture(name="config_network_scapy_fs3", scope="module")
def fixture_config_network_scapy_fs3(machine_client_scapy_fs3: MachineClient):
    machine_client = machine_client_scapy_fs3
    os_name = get_os_info(machine_client).name
    if os_name == 'Linux':
        config_network(machine_client, "eth1", "192.168.111.12", "255.255.255.0", "224.0.0.0", "240.0.0.0")
        config_network(machine_client, "eth2", "10.2.0.7", "255.255.255.0", "231.1.13.0", "255.255.255.0")
    else:
        config_network(machine_client, "vt1", "192.168.111.12", "255.255.255.0", "224.0.0.0", "240.0.0.0")
        config_network(machine_client, "vt2", "10.2.0.7", "255.255.255.0", "231.1.13.0", "255.255.255.0")


@pytest.fixture(name="machine_client_scapy_fs1", scope="module")
def fixture_machine_client_scapy_fs1(start_scapy_fs1, machine_config_fs1):
    """Fixture: Machine client"""
    with MachineClient(machine_config_fs1) as machine_client:
        yield machine_client


def start_qemu_scapy_linux(machine_index):
    rfs = "_bt/scapy/qemu/yocto-poky-rfs-scapy.qcow2"
    if machine_index == 1:
        temp_rfs = '_bt/scapy/qemu/scapy-disk-tmp1-multinet.qcow2'
        os.system(f"cp {rfs} {temp_rfs}")
        start_command = f'qemu-system-x86_64 -m 1024 -smp 1 -kernel _bt/scapy/qemu/bzImage-scapy -drive if=none,file={temp_rfs},id=hda,format=qcow2 -device virtio-blk-pci,drive=hda,id=virtblk0 -drive if=none,file=_bt/scapy/qemu/scapy-disk-tmp1.qcow2,id=hdb,format=qcow2 -device ide-hd,bus=ide.0,drive=hdb -append "root=/dev/hda console=ttyS0 net.ifnames=0" -netdev user,id=net0,net=192.168.115.0/24,hostfwd=tcp::2210-192.168.115.20:22,hostfwd=tcp::8010-192.168.115.20:8000,hostfwd=tcp::3490-192.168.115.20:3490,hostfwd=tcp::13410-192.168.115.20:13400,hostfwd=tcp::31337-192.168.115.20:31337 -device virtio-net,mac=52:54:00:12:34:71,netdev=net0 -netdev socket,id=net1,mcast=230.0.0.2:5432 -device virtio-net,mac=52:54:00:12:34:72,netdev=net1 -netdev socket,id=net2,mcast=230.0.0.1:5432 -device virtio-net,mac=52:54:00:12:34:73,netdev=net2 -nographic -accel kvm'
    elif machine_index == 2:
        temp_rfs = '_bt/scapy/qemu/scapy-disk-tmp2-multinet.qcow2'
        os.system(f"cp {rfs} {temp_rfs}")
        start_command = f'qemu-system-x86_64 -m 1024 -smp 1 -kernel _bt/scapy/qemu/bzImage-scapy -drive if=none,file={temp_rfs},id=hda,format=qcow2 -device virtio-blk-pci,drive=hda,id=virtblk0 -drive if=none,file=_bt/scapy/qemu/scapy-disk-tmp2.qcow2,id=hdb,format=qcow2 -device ide-hd,bus=ide.0,drive=hdb -append "root=/dev/hda console=ttyS0 net.ifnames=0" -netdev user,id=net0,net=192.168.115.0/24,hostfwd=tcp::2211-192.168.115.20:22,hostfwd=tcp::8011-192.168.115.20:8000,hostfwd=tcp::3491-192.168.115.20:3490,hostfwd=tcp::13411-192.168.115.20:13400,hostfwd=tcp::31338-192.168.115.20:31337 -device virtio-net,mac=52:54:00:12:34:81,netdev=net0 -netdev socket,id=net1,mcast=230.0.0.2:5432 -device virtio-net,mac=52:54:00:12:34:82,netdev=net1 -netdev socket,id=net2,mcast=230.0.0.1:5432 -device virtio-net,mac=52:54:00:12:34:83,netdev=net2 -nographic -accel kvm'
    elif machine_index == 3:
        temp_rfs = '_bt/scapy/qemu/scapy-disk-tmp3-multinet.qcow2'
        os.system(f"cp {rfs} {temp_rfs}")
        start_command = f'qemu-system-x86_64 -m 1024 -smp 1 -kernel _bt/scapy/qemu/bzImage-scapy -drive if=none,file={temp_rfs},id=hda,format=qcow2 -device virtio-blk-pci,drive=hda,id=virtblk0 -drive if=none,file=_bt/scapy/qemu/scapy-disk-tmp3.qcow2,id=hdb,format=qcow2 -device ide-hd,bus=ide.0,drive=hdb -append "root=/dev/hda console=ttyS0 net.ifnames=0" -netdev user,id=net0,net=192.168.115.0/24,hostfwd=tcp::2212-192.168.115.20:22,hostfwd=tcp::8012-192.168.115.20:8000,hostfwd=tcp::3492-192.168.115.20:3490,hostfwd=tcp::13412-192.168.115.20:13400,hostfwd=tcp::31339-192.168.115.20:31337 -device virtio-net,mac=52:54:00:12:34:91,netdev=net0 -netdev socket,id=net1,mcast=230.0.0.2:5432 -device virtio-net,mac=52:54:00:12:34:92,netdev=net1 -netdev socket,id=net2,mcast=230.0.0.1:5432 -device virtio-net,mac=52:54:00:12:34:93,netdev=net2 -nographic -accel kvm'
    

    qemu = pexpect.spawn(start_command)
    # Use qemu monitor mode to generate log output to expect (up and running indication)
    qemu.sendcontrol("a")
    qemu.send("c")
    qemu.expect("(qemu)")
    qemu.sendcontrol("a")
    qemu.send("c")
    startup_timeout = 120
    qemu.expect("RTA-VRTE-LINUX", timeout=startup_timeout)

    # Step from RTA-VRTE-LINUX to login can sometimes be very slow
    # we use a very long timeout and not the internal expect_timeout
    qemu.expect("qemux86-64 login:", timeout=startup_timeout)
    qemu.sendline("root")

    # Reaction after enter the password can be very long therefore
    # we use a very long timeout and not the internal expect_timeout
    qemu.expect("root@qemux86-64:", timeout=startup_timeout)
    logger.warning("after final pass change scapy")
    qemu.sendline("ifconfig eth0 192.168.115.20")
    qemu.sendline("ifconfig")
    qemu.expect("root@qemux86-64:", timeout=startup_timeout)
    logger.warning(qemu.before)
    logger.warning("------------")
    logger.warning(qemu.after)
    return qemu


@pytest.fixture(name="config_network_scapy_fs2", scope="module")
def fixture_config_network_scapy_fs2(machine_client_scapy_fs2: MachineClient):
    machine_client = machine_client_scapy_fs2
    os_name = get_os_info(machine_client).name
    if os_name == 'Linux':
        config_network(machine_client, "eth1", "192.168.111.11", "255.255.255.0", "224.0.0.0", "240.0.0.0")
        config_network(machine_client, "eth2", "10.2.0.6", "255.255.255.0", "231.1.13.0", "255.255.255.0")
    else:
        config_network(machine_client, "vt1", "192.168.111.11", "255.255.255.0", "224.0.0.0", "240.0.0.0")
        config_network(machine_client, "vt2", "10.2.0.6", "255.255.255.0", "231.1.13.0", "255.255.255.0")


@pytest.fixture(name="config_network_scapy_fs1", scope="module")
def fixture_config_network_scapy_fs1(machine_client_scapy_fs1: MachineClient):
    machine_client = machine_client_scapy_fs1
    os_name = get_os_info(machine_client).name
    if os_name == 'Linux':
        config_network(machine_client, "eth1", "192.168.111.10", "255.255.255.0", "224.0.0.0", "240.0.0.0")
        config_network(machine_client, "eth2", "10.2.0.5", "255.255.255.0", "231.1.13.0", "255.255.255.0")
    else:
        config_network(machine_client, "vt1", "192.168.111.10", "255.255.255.0", "224.0.0.0", "240.0.0.0")
        config_network(machine_client, "vt2", "10.2.0.5", "255.255.255.0", "231.1.13.0", "255.255.255.0")


def fixture_start_scapy_base(request, basic_config, reset_report_dir, machine_index):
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
        shutil.copy(scapy_qemu_dir/"yocto-poky-rfs-scapy.qcow2",
                    scapy_qemu_dir/"scapy-disk-tmp1.qcow2")
    if not (test_dir/"qemu-disk-scapy-tmp2.qcow2").exists():
        shutil.copy(scapy_qemu_dir/"yocto-poky-rfs-scapy.qcow2",
                    scapy_qemu_dir/"scapy-disk-tmp2.qcow2")
    if not (test_dir/"qemu-disk-scapy-tmp3.qcow2").exists():
        shutil.copy(scapy_qemu_dir/"yocto-poky-rfs-scapy.qcow2",
                    scapy_qemu_dir/"scapy-disk-tmp3.qcow2")

    qemu = start_qemu_scapy_linux(machine_index)
    
    return qemu


@pytest.fixture(name="start_scapy_fs2", scope="module")
def fixture_start_scapy_fs2(request, basic_config, reset_report_dir):
    """Start scapy machine .11"""
    vm = fixture_start_scapy_base(
        request, basic_config, reset_report_dir, 2)
    yield vm
    try:
        vm.close()
    except pexpect.exceptions.ExceptionPexpect:
        logger.warning("Exception occured during closing pexpect QEMU")

@pytest.fixture(name="start_scapy_fs1", scope="module")
def fixture_start_scapy_fs1(request, basic_config, reset_report_dir):
    """Start scapy machine .10"""
    vm = fixture_start_scapy_base(
        request, basic_config, reset_report_dir, 1)
    yield vm
    try:
        vm.close()
    except pexpect.exceptions.ExceptionPexpect:
        logger.warning("Exception occured during closing pexpect QEMU")
        
@pytest.fixture(name="cpu_load_fs1", scope="module")
def fixture_cpu_load_fs1(machine_client_fs1: MachineClient):
    c = CPULoad(machine_client_fs1.ssh_client)
    yield c

@pytest.fixture(name="cpu_load_fs2", scope="module")
def fixture_cpu_load_fs2(machine_client_fs2: MachineClient):
    c = CPULoad(machine_client_fs2.ssh_client)
    yield c
    del c
    
@pytest.fixture(name="cpu_load_fs3", scope="module")
def fixture_cpu_load_fs3(machine_client_fs3: MachineClient):
    c = CPULoad(machine_client_fs3.ssh_client)
    yield c
    del c
    
@pytest.fixture(name="os_name_fs1", scope="module")
def fixture_os_name_fs1(machine_client_fs1: MachineClient):
    stdout, _, _ = machine_client_fs1.execute("uname")
    if len(stdout) > 0:
        yield "Linux" if "linux" in stdout[0].lower() else "QNX"
    else:
        yield "unknown_OS"
    
@pytest.fixture(name="os_name_fs2", scope="module")
def fixture_os_name_fs2(machine_client_fs2: MachineClient):
    stdout, _, _ = machine_client_fs2.execute("uname")
    if len(stdout) > 0:
        yield "Linux" if "linux" in stdout[0].lower() else "QNX"
    else:
        yield "unknown_OS"

@pytest.fixture(name="os_name_fs3", scope="module")
def fixture_os_name_fs3(machine_client_fs3: MachineClient):
    stdout, _, _ = machine_client_fs3.execute("uname")
    if len(stdout) > 0:
        yield "Linux" if "linux" in stdout[0].lower() else "QNX"
    else:
        yield "unknown_OS"