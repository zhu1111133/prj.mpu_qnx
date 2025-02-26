#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 DENSO CORPORATION. All rights reserved.
# 
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

"""
Only required for - Alternative 2: Pytest with fixtures
Common pytest fixtures for
    - Unit Test
    - Component Test
    - Binary Test
"""

import subprocess
import pexpect
import time
from pytatoo.target import App, AppConfig, QemuCtrl, ConnectionDetailsFactory
from pytatoo.target.machine_client import MachineClient
from pytatoo.target.connection_details import ConnectionDetails
from pytatoo.fs import FsRemoteScp
from pytatoo.variants import Variants
import logging
import os
from typing import List
import shutil
from pathlib import Path
import pytest
import signal
import subprocess
from common_utils import *


SSH_IGNORE_KEY='-o StrictHostKeyChecking=no -o UserKnownHostsFile=/dev/null'


tcp_dump_name = 'tcpdump.cap'


logger = logging.getLogger(__name__)


@pytest.fixture(name="root_test_location", scope="session")
def fixture_root_test_location():
    return 'TC8'


def fixture_start_scapy_base(request, basic_config, reset_report_dir, qemu_config):
    """
    Fixture: Start qemu
    """
    test_dir = Path
    test_type = request.config.getini("test_type")

    if test_type == "TC8":
        test_dir: Path = basic_config.TC8_dir
        os.makedirs(str(basic_config.TC8_reports_dir), exist_ok=True)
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
        
    tar_gz_path = test_dir/'variant-store.tar.gz'
    variant_management: Variants = Variants()
    variant_management.load_from_store(store_tar_gz_path = tar_gz_path)
    qemu = QemuCtrl(f"{str(basic_config.TC8_qemu_config_dir)}/{qemu_config}", os_name="Linux", os_version="SCAPY")
    qemu.start()

    return qemu

def fixture_start_qemu_base(request, basic_config, reset_report_dir, qemu_config):
    """
    Fixture: Start qemu
    """
    test_dir = Path
    test_type = request.config.getini("test_type")

    if test_type == "TC8":
        test_dir: Path = basic_config.TC8_dir
        os.makedirs(str(basic_config.TC8_reports_dir), exist_ok=True)
    else:
        raise Exception('No known test_type found')

    for i in range(1,4):
        if not (test_dir/f"qemu-disk-tmp{i}.qcow2").exists():
            shutil.copy(test_dir/"qemu-disk.qcow2",
                        test_dir/f"qemu-disk-tmp{i}.qcow2")

    tar_gz_path = test_dir/'variant-store.tar.gz'
    variant_management: Variants = Variants()
    variant_management.load_from_store(store_tar_gz_path = tar_gz_path)
    qemu = QemuCtrl(f"{str(basic_config.TC8_qemu_config_dir)}/{qemu_config}")
    qemu.start()

    return qemu


@pytest.fixture(name="start_qemu_fs1", scope="module")
def fixture_start_qemu_fs1(request, basic_config, reset_report_dir):
    """Start FS1 qemu machine"""
    vm = fixture_start_qemu_base(
        request, basic_config, reset_report_dir, 'qemu_config_FS1.json')
    yield vm
    try:
        vm.stop()
    except pexpect.exceptions.ExceptionPexpect:
        logger.warning("Exception occured during closing pexpect QEMU")


@pytest.fixture(name="start_qemu_fs2", scope="module")
def fixture_start_qemu_fs2(request, basic_config, reset_report_dir):
    """Start FS2 qemu machine"""
    vm = fixture_start_qemu_base(
        request, basic_config, reset_report_dir, 'qemu_config_FS2.json')
    yield vm
    try:
        vm.stop()
    except pexpect.exceptions.ExceptionPexpect:
        logger.warning("Exception occured during closing pexpect QEMU")


@pytest.fixture(name="start_scapy_fs1", scope="module")
def fixture_start_scapy_fs1(request, basic_config, reset_report_dir):
    """Start scapy machine .10"""
    vm = fixture_start_scapy_base(
        request, basic_config, reset_report_dir, 'qemu_config_scapy_fs1.json')
    yield vm
    try:
        vm.stop()
    except pexpect.exceptions.ExceptionPexpect:
        logger.warning("Exception occured during closing pexpect QEMU")


@pytest.fixture(name="start_scapy_fs3", scope="module")
def fixture_start_scapy_fs3(request, basic_config, reset_report_dir):
    """Start scapy machine .12"""
    vm = fixture_start_scapy_base(
        request, basic_config, reset_report_dir, 'qemu_config_scapy_fs3.json')
    yield vm
    try:
        vm.stop()
    except pexpect.exceptions.ExceptionPexpect:
        logger.warning("Exception occured during closing pexpect QEMU")


@pytest.fixture(name="machine_config_fs1", scope="session")
def fixture_machine_config_fs1():
    """Fixture: Machine configuration"""
    machine_config = ConnectionDetails(name="qemu", hostname="127.0.0.1", port=2210, username="root", password="root")
    return machine_config


@pytest.fixture(name="machine_config_fs2", scope="session")
def fixture_machine_config_fs2():
    """Fixture: Machine configuration"""
    machine_config = ConnectionDetails(name="qemu", hostname="127.0.0.1", port=2211, username="root", password="root")
    return machine_config


@pytest.fixture(name="machine_config_fs3", scope="session")
def fixture_machine_config_fs3():
    """Fixture: Machine configuration"""
    machine_config = ConnectionDetails(name="qemu", hostname="127.0.0.1", port=2212, username="root", password="root")
    return machine_config


def add_multicast_route(machine_client: MachineClient, ip=None):
    os_name = get_os_info(machine_client).name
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


@pytest.fixture(name="core_dumps_path", scope="module")
def fixture_get_core_dumps_path():
    return "/opt/vrte/core_dumps"

def setup_core_dumps(machine_client: MachineClient, core_dumps_path):

    os_name = get_os_info(machine_client).name

    if os_name == 'Linux':
        machine_client.execute(
            f'''
            mkdir -p {core_dumps_path}/linux
            echo {core_dumps_path}/linux/%e.%p.core > /proc/sys/kernel/core_pattern
            '''
        )
    elif os_name == 'QNX':
        machine_client.execute(
            f'''
            mkdir -p {core_dumps_path}/qnx
            /proc/boot/dumper -w -n -d {core_dumps_path}/qnx &
            '''
        )
    else:
        logger.error("Unknown OS!")


@pytest.fixture(name="machine_client_fs1", scope="module")
def fixture_machine_client_fs1(start_qemu_fs1, machine_config_fs1, core_dumps_path, malloc_stats_file_pattern, request, basic_config):
    """Fixture: Machine client"""
    with MachineClient(machine_config_fs1) as machine_client:
        add_multicast_route(machine_client, '192.168.111.10')
        setup_core_dumps(machine_client, core_dumps_path)
        machine_client.execute(f'rm -f {malloc_stats_file_pattern}')
        yield machine_client
        machine_client.kill_all_apps(signal.SIGKILL)
        machine_client.kill_all_daemons(signal.SIGINT)
        target_dir = Path(basic_config.TC8_reports_dir) / 'malloc_stats' / request.module.__name__
        download_malloc_logs(machine_client, machine_config_fs1, malloc_stats_file_pattern, target_dir)


@pytest.fixture(name="machine_client_fs2", scope="module")
def fixture_machine_client_fs2(start_qemu_fs2, machine_config_fs2, core_dumps_path, malloc_stats_file_pattern, request, basic_config):
    """Fixture: Machine client"""
    with MachineClient(machine_config_fs2) as machine_client:
        add_multicast_route(machine_client, '192.168.111.11')
        setup_core_dumps(machine_client, core_dumps_path)
        machine_client.execute(f'rm -f {malloc_stats_file_pattern}')
        yield machine_client
        machine_client.kill_all_apps(signal.SIGKILL)
        machine_client.kill_all_daemons(signal.SIGINT)
        target_dir = Path(basic_config.TC8_reports_dir) / 'malloc_stats' / request.module.__name__
        download_malloc_logs(machine_client, machine_config_fs2, malloc_stats_file_pattern, target_dir)


@pytest.fixture(name="machine_client_scapy_fs1", scope="module")
def fixture_machine_client_scapy_fs1(start_scapy_fs1, machine_config_fs1):
    """Fixture: Machine client"""
    with MachineClient(machine_config_fs1) as machine_client:
        add_multicast_route(machine_client, '192.168.111.10')
        yield machine_client


@pytest.fixture(name="machine_client_scapy_fs3", scope="module")
def fixture_machine_client_scapy_fs3(start_scapy_fs3, machine_config_fs3):
    """Fixture: Machine client"""
    with MachineClient(machine_config_fs3) as machine_client:
        add_multicast_route(machine_client, '192.168.111.12')
        yield machine_client

def start_tcpdump(machine_client: MachineClient):
    logger.info('Starting tcpdump.')
    _, _, result = machine_client.execute(
        f'''
        mkdir -p /opt/vrte/pcap
        # -U to write after each packet
        nohup tcpdump -n -U -i eth1 -s 0 -w /opt/vrte/pcap/{tcp_dump_name} &> /dev/null < /dev/null &
        ''')
    assert result == 0


def install_yocto_tools(port_number, script="./dev/debug/install_yocto_tools.sh"):
    install_cmd = f"{script} {port_number}"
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

def download_p_cap_files(machine_config, source_dir, target_dir):
    username = machine_config.username
    remote_host = machine_config.hostname
    port = machine_config.port
    password = machine_config.password
    try:
        command = f'sshpass -p {password} scp -r -q {SSH_IGNORE_KEY} -P {port} {username}@{remote_host}:{source_dir}/{tcp_dump_name} {target_dir}'
        os.system(command)
    except Exception as e:
        logger.warning(f"Failed to download pcap files. =>{str(e)}")
        
@pytest.fixture(name="tcpdump_machine_client_scapy_fs3", scope="module")
def fixture_tcpdump_machine_client_scapy_fs3(
        basic_config,
        machine_client_scapy_fs3: MachineClient,
        ssh_scapy_fs3: FsRemoteScp,
        machine_config_fs3: ConnectionDetails,
        request):
    """Fixture: run tcpdump in scapy machine .12"""
    install_yocto_tools(machine_config_fs3.port)
    start_tcpdump(machine_client_scapy_fs3)
    yield
    machine_client_scapy_fs3.send_signal('tcpdump', signal.SIGINT)
    time.sleep(1)
    target_dir = Path(basic_config.TC8_reports_dir) / 'pcap_scapy_fs3' / request.module.__name__
    target_dir.mkdir(parents=True, exist_ok=True)
    download_p_cap_files(machine_config_fs3, '/opt/vrte/pcap/', str(target_dir))


def find_dependent_lib_paths():
    lib_paths = set()
    for root, _, files in os.walk("_TC8_tools"):
        for file in files:
            if file.find(".so") != -1:
                lib_paths.add(root)
    return lib_paths


def get_executable_name_qnx(coredump_file_name: str):
    """
    Return the name of the executable that caused the core dump.
    """
    out = subprocess.check_output(('coreinfo', '-l', coredump_file_name)).decode('ascii')

    # To determine the executable name, we look for "soname: PIE"
    # and then we read the executable path from the next line that
    # looks like "path: /opt/vrte/share/tests/.../<exe>"
    # For example:
    #   0: load base: 0x0000001e08d6a000
    #         soname: PIE
    #           path: /opt/vrte/share/tests/BTs_DSOMEIP/IT_DSOMEIP_Dynamic_3_1_RequestResponse_UDP_and_TCP/bin/FS2/IT_DSOMEIP_Dynamic_3_1_RequestResponse_UDP_and_TCP_Fusion_BTs_DSOMEIP
    #       build id: (GNU) a4948928faa29a7ae99412f047755b14
    #   1: load base: 0x00000029f472e000
    #         soname: librb-aralog-if.so
    #           path: /opt/vrte/lib/librb-aralog-if.so
    #       build id: (GNU) 3edc40dae5837ec6318e384b52c0f994

    pie = "soname: PIE"
    if pie in out:
        out = out[out.index(pie) + len(pie):].lstrip()
        path = "path: "
        if out.startswith(path):
            rest_string = out[len(path):]
            if "\n" in rest_string:
                rest_string = rest_string[:rest_string.index("\n")]
                if "tests" in rest_string:
                    exe_name = rest_string.replace('/opt/vrte/', '_bin/')
                else:
                    exe_name = rest_string.replace('/opt/vrte/', '_bin/rb-com/')
                return exe_name
    return None


def get_executable_name_linux(coredump_file_name: str):
    """
    Return the name of the executable that caused the core dump.
    """ 
    out = subprocess.check_output(['file', coredump_file_name]).decode('ascii')

    # To determine the executable path, we check the "execfn: '/opt/vrte/.../<exe>'"
    # in the output of the file command.

    start_string = "execfn: '"
    if start_string in out:
        rest_string = out[out.index(start_string) + len(start_string):]
        if "'" in rest_string:
            exe_name = rest_string[:rest_string.index("'")]
            if "tests" in exe_name:
                exe_name = exe_name.replace('/opt/vrte/', '_bin/')
            else:
                exe_name = exe_name.replace('/opt/vrte/', '_bin/rb-com/')
            return exe_name
    return None


def print_core_dumps(dump_dir, machine_client):
    lib_paths = ':'.join(find_dependent_lib_paths())
    os_name = get_os_info(machine_client).name
    if os_name == 'Linux':
        sys_root = os.getenv('OECORE_TARGET_SYSROOT')
        linux_dump_dir = dump_dir / 'linux'
        if os.path.exists(linux_dump_dir):
            for filename in os.listdir(linux_dump_dir):
                dump_file = os.path.join(linux_dump_dir, filename)
                if os.path.isfile(dump_file):
                    logger.warning(f" >>>>>>>>>>>>>>>>>>>> {dump_file} <<<<<<<<<<<<<<<<<<<< ")
                    executable = get_executable_name_linux(dump_file)
                    if executable is not None:
                        gdb_cmd = f"x86_64-boschdenso-linux-gdb {executable} {dump_file} -q -iex 'set auto-load off' -iex 'set sysroot {sys_root}' -iex 'set solib-search-path {lib_paths}' -ex 'bt full' -ex 'q'"
                        logger.info("Getting core dump information: %s", gdb_cmd)
                        logger.info(os.popen(gdb_cmd).read())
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
                    executable = get_executable_name_qnx(dump_file)
                    if executable is not None:
                        gdb_cmd = f"ntox86_64-gdb {executable} {dump_file} -q -iex 'set auto-load off' -iex 'set sysroot {sys_root}' -iex 'set solib-search-path {lib_paths}' -ex 'bt full' -ex 'q'"
                        logger.info("Getting core dump information: %s", gdb_cmd)
                        logger.info(os.popen(gdb_cmd).read())
                    else:
                        logger.warning(f"Could not find executable for: {filename}")
    else:
        logger.error("Unknown OS!")


def download_core_dumps(ssh, basic_config, machine_client, machine_config):
    dump_dir = Path(basic_config.TC8_reports_dir) / 'core_dumps'
    dump_dir.mkdir(parents=True, exist_ok=True)

    username = machine_config.username
    remote_host = machine_config.hostname
    port = machine_config.port
    password = machine_config.password
    remote_file_path = '/opt/vrte/core_dumps/*'
    try:
        command = f'sshpass -p {password} scp -r -q {SSH_IGNORE_KEY} -P {port} {username}@{remote_host}:{remote_file_path} {dump_dir}'
        os.system(command)
    except Exception as e:
        logger.warning(f"Failed to download core dumps. =>{str(e)}")
    print_core_dumps(dump_dir, machine_client)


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


def download_TC8_reports(machine_config: ConnectionDetails, source_dir, dest_dir):
    username = machine_config.username
    remote_host = machine_config.hostname
    port = machine_config.port
    password = machine_config.password
    remote_file_path = source_dir
    local_directory = dest_dir

    # Create the local directory if it does not exist
    os.makedirs(local_directory, exist_ok=True)

    try:
        command = f'sshpass -p {password} scp -r -q {SSH_IGNORE_KEY} -P {port} {username}@{remote_host}:{remote_file_path}/*.xml {local_directory}'
        command2 = f'sshpass -p {password} scp -r -q {SSH_IGNORE_KEY} -P {port} {username}@{remote_host}:{remote_file_path}/*.xfailxml {local_directory}'
        os.system(command)
        os.system(command2)
    except Exception as e:
        logger.warning(f"Failed to download test reports {str(e)}")


@pytest.fixture(name="malloc_stats_file", scope="session")
def fixture_malloc_stats_file():
    yield '/opt/vrte/bin/malloc_stats_someip_domain_gateway.log'


@pytest.fixture(name="malloc_stats_file_pattern", scope="session")
def fixture_malloc_stats_file_pattern():
    yield '/opt/vrte/bin/malloc_stats*.log'


def download_malloc_logs(machine_client: MachineClient, machine_config: ConnectionDetails, malloc_stats_file, target_dir):
    os_name = get_os_info(machine_client).name
    if os_name == 'QNX':
        logger.info('Downloading malloc logs from %s:%s', machine_config.hostname, machine_config.port)
        target_dir /= f'{machine_config.port}'
        target_dir.mkdir(parents=True, exist_ok=True)
        download_files(machine_config, malloc_stats_file, target_dir)


@pytest.fixture(name="ssh_fs2", scope="module")
def fixture_ssh_fs2(start_qemu_fs2, machine_config_fs2, basic_config, machine_client_fs2):
    """Fixture: File interface ssh"""
    with FsRemoteScp(machine_config_fs2) as ssh:
        yield ssh
        download_TC8_reports(machine_config_fs2,'/opt/vrte/results/', basic_config.TC8_reports_dir)
        download_core_dumps(ssh, basic_config, machine_client_fs2, machine_config_fs2)


def copy_scapy_files(machine_config: ConnectionDetails, root_test_location: str):
    path = (Path('tests')/root_test_location)
    logger.info(f"Start copying scapy files from {path}.")
    cmd = f"scp -r -q {SSH_IGNORE_KEY} \
                         -P {machine_config.port} \
                         {str(path)} \
                         {machine_config.username}@{machine_config.hostname}:/opt"
    logger.info(cmd)
    status = os.system(cmd)
    status = os.system(f"scp -r -q {SSH_IGNORE_KEY} \
                         -P {machine_config.port} \
                         {str(Path('tests/common/scapy_utils'))} \
                         {machine_config.username}@{machine_config.hostname}:/opt/scapy_utils")                     
    logger.info(status)
    logger.info("Done copying scapy files.")


@pytest.fixture(name="ssh_scapy_fs1", scope="module")
def fixture_ssh_scapy_fs1(
    start_scapy_fs1,
    machine_config_fs1: ConnectionDetails,
    root_test_location: str,
    basic_config
):
    """Fixture: File interface ssh"""
    with FsRemoteScp(machine_config_fs1) as ssh:
        copy_scapy_files(machine_config_fs1, root_test_location)
        yield ssh
        download_TC8_reports(machine_config_fs1,'/opt/vrte/results/', basic_config.TC8_reports_dir)


@pytest.fixture(name="ssh_scapy_fs3", scope="module")
def fixture_ssh_scapy_fs3(
    start_scapy_fs3,
    machine_config_fs3: ConnectionDetails,
    root_test_location: str,
    basic_config
):
    """Fixture: File interface ssh"""
    with FsRemoteScp(machine_config_fs3) as ssh:
        copy_scapy_files(machine_config_fs3, root_test_location)
        yield ssh
        download_TC8_reports(machine_config_fs3,'/opt/vrte/results/', basic_config.TC8_reports_dir)


def remove_scapy_from_machine(machine_client: MachineClient):
    logger.info("Kill pytest processes on scapy image.")
    stdout, _, _ = machine_client.execute("killall -9 python3")
    for line in stdout:
        logger.info(line)
    machine_client.purge_terminated()


@pytest.fixture(name="remove_scapy_fs1", scope="function")
def fixture_remove_scapy_fs1(machine_client_scapy_fs1: MachineClient):
    remove_scapy_from_machine(machine_client_scapy_fs1)


@pytest.fixture(name="crypto_daemon_config", scope="session")
def fixture_crypto_daemon_config():
    tgt_bin_dir = '/opt/vrte/crypto_daemon/bin'
    crypto_daemon_config = AppConfig(
        src_path=str(Path('_TC8_tools')/'crypto-udsshm'/'crypto_daemon'/'bin'/'crypto_daemon'),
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


def create_arapipcd(machine_client):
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

    def checkstatus_arapipcd(line):
        return True
    arapipcd = machine_client.create_daemon(arapipcd_config)
    # arapipcd.working_dir(arapipcd.working_dir)


def get_last_n_lines_of_file(machine_client: MachineClient, file_name: str, n: int = 5):
    os_name = get_os_info(machine_client).name
    if os_name == 'QNX':
        # because we miss tail on QNX for some reason
        cmd = f"awk '{{ a[i] = $0; i = (i + 1) % N; }} END {{ for (j=0; j<N; j++) {{ print(a[(i + j) % N]); }} }}' N={n} {file_name}"
    elif os_name == 'Linux':
        cmd = f"tail -n {n} {file_name}"
    out, _, _ = machine_client.execute(cmd)
    return out


def show_malloc_stats(machine_client: MachineClient, malloc_stats_file: str):
    logger = logging.getLogger()
    if get_os_info(machine_client).name == 'QNX':
        # Uncomment if it's needed to trigger dumping of stats via signal, check enablement in allochook.c too
        # target_app.kill(signal.SIGUSR2)
        lines = get_last_n_lines_of_file(machine_client, malloc_stats_file, 7) # 5 malloc functions + process name + test name
        for line in lines:
            logger.info(line[:-1])


def kill_apps_and_daemons(machine_client: MachineClient, malloc_stats_file: str):
    os_name = get_os_info(machine_client).name
    logger.info("Kill any apps and running someip_domain_gateway on adaptive image.")
    machine_client.kill_all_apps(signal=signal.Signals.SIGKILL)
    time.sleep(1)
    machine_client.kill_all_daemons(signal=signal.Signals.SIGINT)
    time.sleep(1)
    machine_client.purge_terminated()
    show_malloc_stats(machine_client, malloc_stats_file)
    if os_name == 'Linux':
        machine_client.execute("rm -f /dev/shm/pipc*")
        machine_client.execute("rm -f /dev/shm/*_*_*")
    elif os_name == 'QNX':
        machine_client.execute("rm -f /dev/shmem/pipc*")
        machine_client.execute("rm -f /dev/shmem/*_*_*")


def restart_arapipcd(machine_client: MachineClient):
    arapipcd = create_arapipcd(machine_client)
    return arapipcd


@pytest.fixture(name="kill_apps_and_daemons_restart_arapipcd_fs2", scope="function")
def fixture_kill_apps_and_daemons_restart_arapipcd_fs2(machine_client_fs2: MachineClient, malloc_stats_file: str):
    yield restart_arapipcd(machine_client_fs2)
    kill_apps_and_daemons(machine_client_fs2, malloc_stats_file)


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
            'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg/gateway',
            'PROCESSIDENTIFIER': 'someip_domain_gateway',
            'DSOMEIP_CONFIGURATION': ''
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    yield someip_domain_gateway_config
