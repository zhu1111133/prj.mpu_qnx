"""
Common pytest fixtures for
    - Unit Tests
    - Component Tests
    - Binary Tests
"""

import logging
import os
import paramiko
import pytatoo
import pytest
import re
import signal
import subprocess
import shutil
import time
import glob
from com_machine_client import ComMachineClient, check_daemon_shutdown_failure
from pathlib import Path
from pytatoo import App, AppConfig, MachineConfig, QemuCtrl, MachineClient, FileInterfaceSsh

logger = logging.getLogger()


def pytest_addoption(parser):
    """
    Add pytest options

    ini file options:
        - test_type: [ut, ct, bt, bm]
        - test_location: [UTs, CTs, BTs, BMs]

    command line options:
        - '--ct': Select Software Component Test
        - '--ut': Select Unit Test
        - '--clean': Clean up the test report folder prior to the new test execution
    """
    parser.addini("test_type", type="string",
                  help="Select test type [ut, ct, bt, bm]", default=None)
    parser.addini("test_location", type="string",
                  help="Select test location [UTs, CTs, BTs, BMs]", default=None)
    parser.addoption("--ct", action="store",
                     help="Run single Component Test (manual start of qemu required!)", default=None)
    parser.addoption("--ut", action="store",
                     help="Run single Unit Test (manual start of qemu required!)", default=None)

    # CLI option to start with a clean test report folder
    parser.addoption("--clean", action="store_true",
                     help="Delete all existing test reports at the test report location prior to the test execution.")


# @pytest.hookimpl(hookwrapper=True)
# def pytest_runtest_call(item):
#     """Hook to make a test fail, if a daemon doesn't shutdown properly."""
#     yield
#     if check_daemon_shutdown_failure():
#         pytest.fail("A daemon did not shutdown properly")


class BasicConfig():  # pylint: disable=too-few-public-methods
    """
    Common base configuration for pytest.
    """
    def __init__(self, request):
        root_dir = Path.cwd()
        test_type = request.config.getini("test_type") # ut, ct, bt or bm
        test_location = request.config.getini("test_location") # UTs, CTs, BTs or BMs
        
        self.test_dir = root_dir.joinpath("_" + test_type)
        self.reports_dir = root_dir.joinpath("_test_reports", "_" + test_type + "_reports")
        self.coverage_dir = root_dir.joinpath("_test_reports", "_codecoverage_reports")
        self.qemu_config_dir = root_dir/"tests"/test_location/"scripts"
        self.logs_dir = self.test_dir/"logs"
        self.tools_dir = "_" + test_type +"_tools"
        self.root_test_location = test_location
        self.current_test_name: str = None


@pytest.fixture(name="basic_config", scope="session")
def fixture_basic_config(request) -> BasicConfig:
    """
    Fixture: Get basic pytest configuration
    """
    config = BasicConfig(request)
    return config


# @pytest.fixture(name="get_ct", scope="session")
# def fixture_get_ct(request):
#     """
#     Fixture: Get requested Software Component Test
#     """
#     return request.config.getoption("--ct")


@pytest.fixture(name="get_ut", scope="session")
def fixture_get_ut(request):
    """
    Fixture: Get requested Unit Test
    """
    return request.config.getoption("--ut")


@pytest.fixture(name="reset_report_dir", scope="session", autouse=True)
def fixture_reset_report_dir(request, basic_config : BasicConfig):
    cleanup = request.config.getoption("--clean")

    if cleanup:
        if basic_config.reports_dir.exists():
            shutil.rmtree(basic_config.reports_dir)
        if basic_config.coverage_dir.exists():
            shutil.rmtree(basic_config.coverage_dir)
        
    os.makedirs(basic_config.reports_dir, exist_ok=True)
    os.makedirs(basic_config.coverage_dir, exist_ok=True)

    if basic_config.logs_dir.exists():
        shutil.rmtree(basic_config.logs_dir)
    os.makedirs(basic_config.logs_dir)


def start_qemu_base(request, basic_config : BasicConfig, reset_report_dir, qemu_config):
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

    qemu = pytatoo.QemuCtrl(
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

    qemu = QemuCtrl(f"{str(basic_config.qemu_config_dir)}/{qemu_config}")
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


@pytest.fixture(name="machine_config_fs1", scope="session")
def fixture_machine_config_fs1():
    """Fixture: Machine configuration FS1"""
    machine_configuration = {
        "name": "FS1",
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
        "name": "FS2",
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
        "name": "FS3",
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
        logger.debug(f'{action}: {linux_mcast_route_cmd}')
        stdout, stderr, status = machine_client.execute(linux_mcast_route_cmd)
    elif os_name == 'QNX':
        if ip is None:
            raise RuntimeError(f'Invalid IP for QNX machine: {ip}')
        qnx_mcast_route_cmd = f'route -n add 224.0.0.0 -netmask 240.0.0.0 {ip}'
        logger.debug(f'{action}: {qnx_mcast_route_cmd}')
        stdout, stderr, status = machine_client.execute(qnx_mcast_route_cmd)
    else:
        logger.error("Unknown OS!")
        status = 1
    if status != 0:
        logger.error(f'{action} failed!')


def setup_core_dumps(machine_client: MachineClient):
    os_name = machine_client.get_os_info().name
    machine_client.execute(
        '''
        rm -rf /opt/vrte/core_dumps
        mkdir -p /opt/vrte/core_dumps
        '''
    )
    if os_name == 'Linux':

        machine_client.execute(
            '''
            echo /opt/vrte/core_dumps/%e.%p.core > /proc/sys/kernel/core_pattern
            '''
        )
    elif os_name == 'QNX':
        machine_client.execute(
            '''
            /proc/boot/dumper -w -n -d /opt/vrte/core_dumps &
            '''
        )
    else:
        logger.error("Unknown OS!")


def find_dependent_lib_paths(tools_dir):
    lib_paths = set()
    for root, _, files in os.walk(tools_dir):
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
            return executable.replace('/opt/vrte/', '_bin/rb-com/')
        else:
            return executable.replace('/opt/vrte/', '_bin/')
    return None


def print_core_dumps(dump_dir, os_name_lower, tools_dir):
    lib_paths = ':'.join(find_dependent_lib_paths(tools_dir))
    if os_name_lower == 'linux':
        sys_root = os.getenv('OECORE_TARGET_SYSROOT')
        if sys_root is None:
            logger.warning(
                "Couldn't print stack trace, please make sure to source the environment")
            return
        if os.path.exists(dump_dir):
            for filename in os.listdir(dump_dir):
                dump_file = os.path.join(dump_dir, filename)
                if os.path.isfile(dump_file):
                    logger.warning(
                        f" >>>>>>>>>>>>>>>>>>>> {dump_file} <<<<<<<<<<<<<<<<<<<< ")
                    executable = get_executable_name_linux(dump_file)
                    if executable is not None:
                        gdb_cmd = f"x86_64-boschdenso-linux-gdb {executable} {dump_file} -q -iex 'set auto-load off' -iex 'set sysroot {sys_root}' -iex 'set solib-search-path {lib_paths}' -ex 'bt full' -ex 'thread apply all bt' -ex 'q'"
                        logger.info(
                            "Getting core dump information: %s", gdb_cmd)
                        logger.info(os.popen(gdb_cmd).read())
                    else:
                        logger.warning(
                            f"Could not find executable for: {filename}")
    elif os_name_lower == 'qnx':
        sys_root = os.getenv('QNX_TARGET')
        if sys_root is None:
            logger.warning(
                "Couldn't print stack trace, please make sure to source the environment")
            return
        if os.path.exists(dump_dir):
            for filename in os.listdir(dump_dir):
                dump_file = os.path.join(dump_dir, filename)
                if os.path.isfile(dump_file):
                    logger.warning(
                        f" >>>>>>>>>>>>>>>>>>>> {dump_file} <<<<<<<<<<<<<<<<<<<< ")
                    executable = get_executable_name_qnx(dump_file)
                    if executable is not None:
                        gdb_cmd = f"ntox86_64-gdb {executable} {dump_file} -q -iex 'set auto-load off' -iex 'set sysroot {sys_root}' -iex 'set solib-search-path {lib_paths}' -ex 'bt full' -ex 'thread apply all bt' -ex 'q'"
                        logger.info(
                            "Getting core dump information: %s", gdb_cmd)
                        logger.info(os.popen(gdb_cmd).read())
                    else:
                        logger.warning(
                            f"Could not find executable for: {filename}")
    else:
        logger.error("Unknown OS!")


def consume_core_dumps(basic_config: BasicConfig, machine_client: MachineClient, machine_config):
    os_name_lower = machine_client.get_os_info().name.lower()
    tmp_dir = Path(basic_config.reports_dir) / f'core_dumps_{os_name_lower}'
    dump_dir = tmp_dir / basic_config.current_test_name / machine_client.name.lower()
    try:
        with pytatoo.FileInterfaceSsh(machine_config) as ssh:
            ssh.download('/opt/vrte/core_dumps/', str(tmp_dir))
            files = glob.glob(f"{tmp_dir}/*.*")
            if files:
                dump_dir.mkdir(parents=True, exist_ok=True)
                for file in files:
                    file_name = os.path.basename(file)
                    shutil.move(file, f"{dump_dir}/{file_name}")
                print_core_dumps(dump_dir, os_name_lower, basic_config.tools_dir)
    except:
        logger.error("Failed to download core dumps.")
    machine_client.execute("rm -rf /opt/vrte/core_dumps/*")


def machine_client_fixture(basic_config: BasicConfig, machine_config: MachineConfig, multicast_route: str):
    """Generic fixture template for machine clients."""
    with ComMachineClient(machine_config) as machine_client:
        add_multicast_route(machine_client, multicast_route)
        setup_core_dumps(machine_client)
        machine_client.execute(f"rm -rf /opt/vrte/share/tests/{basic_config.root_test_location}/results/*")
        machine_client.execute(f"mkdir -p /opt/vrte/share/tests/{basic_config.root_test_location}/results/")
        yield machine_client
        machine_client.kill_all_apps(signal.SIGINT)
        machine_client.kill_all_daemons(signal.SIGINT)
    with pytatoo.FileInterfaceSsh(machine_config) as ssh:
        ssh.download(
            f'/opt/vrte/share/tests/{basic_config.root_test_location}/results/', basic_config.reports_dir)


@pytest.fixture(name="machine_client_fs1", scope="module")
def fixture_machine_client_fs1(basic_config, machine_config_fs1, start_qemu_fs1):
    """Fixture: Machine client FS1"""
    yield from machine_client_fixture(basic_config, machine_config_fs1, "192.168.111.10")


@pytest.fixture(name="machine_client_fs2", scope="module")
def fixture_machine_client_fs2(basic_config, machine_config_fs2, start_qemu_fs2):
    """Fixture: Machine client FS2"""
    yield from machine_client_fixture(basic_config, machine_config_fs2, "192.168.111.11")


@pytest.fixture(name="machine_client_fs3", scope="module")
def fixture_machine_client_fs3(basic_config, machine_config_fs3, start_qemu_fs3):
    """Fixture: Machine client FS3"""
    yield from machine_client_fixture(basic_config, machine_config_fs3, "192.168.111.12")


def machine_client_scapy_fixture(basic_config: BasicConfig, machine_config: MachineConfig, multicast_route: str):
    """Generic fixture template for scapy machine clients."""
    with ComMachineClient(machine_config) as machine_client:
        add_multicast_route(machine_client, multicast_route)
        copy_scapy_files(machine_config, basic_config.root_test_location)
        yield machine_client
    with pytatoo.FileInterfaceSsh(machine_config) as ssh:
        ssh.download('/opt/vrte/results/', basic_config.reports_dir)


@pytest.fixture(name="machine_client_scapy_fs1", scope="module")
def fixture_machine_client_scapy_fs1(basic_config, machine_config_fs1, start_scapy_fs1):
    """Fixture: Scapy machine client FS1"""
    yield from machine_client_scapy_fixture(basic_config, machine_config_fs1, "192.168.111.10")


@pytest.fixture(name="machine_client_scapy_fs2", scope="module")
def fixture_machine_client_scapy_fs2(basic_config, machine_config_fs2, start_scapy_fs2):
    """Fixture: Scapy machine client FS2"""
    yield from machine_client_scapy_fixture(basic_config, machine_config_fs2, "192.168.111.11")


@pytest.fixture(name="machine_client_scapy_fs3", scope="module")
def fixture_machine_client_scapy_fs3(basic_config, machine_config_fs3, start_scapy_fs3):
    """Fixture: Scapy machine client FS3"""
    yield from machine_client_scapy_fixture(basic_config, machine_config_fs3, "192.168.111.12")


def copy_scapy_files(machine_config: MachineConfig, root_test_location: str):
    path = (Path('tests')/root_test_location)
    logger.info(f"Start copying scapy files from {path}.")
    logger.info(f"scp -q -o StrictHostKeyChecking=no \
                         -P {machine_config.port} \
                         {str(path)} \
                         {machine_config.user}@{machine_config.ip}:/opt")
    status = os.system(f"scp -r -q -o StrictHostKeyChecking=no \
                         -P {machine_config.port} \
                         {str(path)} \
                         {machine_config.user}@{machine_config.ip}:/opt")
    status = os.system(f"scp -r -q -o StrictHostKeyChecking=no \
                         -P {machine_config.port} \
                         {str(Path('tests/common/scapy_utils'))} \
                         {machine_config.user}@{machine_config.ip}:/opt/scapy_utils")
    logger.info(status)
    logger.info("Done copying scapy files.")


def remove_scapy_from_machine(machine_client: MachineClient):
    logger.info("Kill pytest processes on scapy image.")
    machine_client.kill_all_apps(signal=signal.Signals.SIGINT)
    machine_client.apps = []


@pytest.fixture(name="remove_scapy_fs1", scope="function")
def fixture_remove_scapy_fs1(machine_client_scapy_fs1: MachineClient):
    remove_scapy_from_machine(machine_client_scapy_fs1)


@pytest.fixture(name="remove_scapy_fs2", scope="function")
def fixture_remove_scapy_fs2(machine_client_scapy_fs2: MachineClient):
    remove_scapy_from_machine(machine_client_scapy_fs2)


@pytest.fixture(name="remove_scapy_fs3", scope="function")
def fixture_remove_scapy_fs3(machine_client_scapy_fs3: MachineClient):
    remove_scapy_from_machine(machine_client_scapy_fs3)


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


@pytest.fixture(name="crypto_daemon_config", scope="session")
def fixture_crypto_daemon_config():
    tgt_bin_dir = '/opt/vrte/crypto_daemon/bin'
    crypto_daemon_config = AppConfig(
        src_path=str(Path('_bt_tools')/'crypto-udsshm' /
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


def tcpdump_machine_client_scapy_fixture(
        basic_config: BasicConfig,
        machine_config: MachineConfig,
        machine_client_scapy: MachineClient,
        request: pytest.FixtureRequest):
    """Generic fixture template for TCP dumps."""
    install_yocto_tools(machine_config.port)
    start_tcpdump(machine_client_scapy)
    yield
    machine_client_scapy.send_signal('tcpdump', signal.SIGINT)
    time.sleep(1)
    target_dir = Path(basic_config.reports_dir) / \
        'pcap_scapy_fs1' / request.module.__name__
    target_dir.mkdir(parents=True, exist_ok=True)
    with FileInterfaceSsh(machine_config) as ssh:
        ssh.download('/opt/vrte/pcap/', str(target_dir))


@pytest.fixture(name="tcpdump_machine_client_scapy_fs1", scope="module")
def fixture_tcpdump_machine_client_scapy_fs1(
        basic_config,
        machine_config_fs1: MachineConfig,
        machine_client_scapy_fs1: MachineClient,
        request):
    """Fixture: run tcpdump in scapy machine .10"""
    yield from tcpdump_machine_client_scapy_fixture(basic_config, machine_config_fs1, machine_client_scapy_fs1, request)


@pytest.fixture(name="tcpdump_machine_client_scapy_fs2", scope="module")
def fixture_tcpdump_machine_client_scapy_fs2(
        basic_config,
        machine_config_fs2: MachineConfig,
        machine_client_scapy_fs2: MachineClient,
        request):
    """Fixture: run tcpdump in scapy machine .11"""
    yield from tcpdump_machine_client_scapy_fixture(basic_config, machine_config_fs2, machine_client_scapy_fs2, request)


@pytest.fixture(name="tcpdump_machine_client_scapy_fs3", scope="module")
def fixture_tcpdump_machine_client_scapy_fs3(
        basic_config: BasicConfig,
        machine_config_fs3: MachineConfig,
        machine_client_scapy_fs3: MachineClient,
        request):
    """Fixture: run tcpdump in scapy machine .12"""
    yield from tcpdump_machine_client_scapy_fixture(basic_config, machine_config_fs3, machine_client_scapy_fs3, request)


def create_arapipcd(machine_client: MachineClient):
    tgt_bin_dir = '/opt/vrte/bin'
    arapipcd_config = AppConfig(
        src_path=str(Path('_bin')/'rb-com'/'bin'/'arapipcd'),
        tgt_path=tgt_bin_dir,
        exe_path=f'{tgt_bin_dir}/arapipcd',
        name=f'{machine_client.name}/arapipcd',
        env={
            'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/rb-com/etc/flat-cfg',
            'LD_LIBRARY_PATH': '/opt/vrte/lib'
        },
        pre_exe_cmd="source /opt/vrte/etc/shell_settings.sh"
    )
    arapipcd = machine_client.create_daemon(arapipcd_config)


def reset_machine_with_arapipcd_on_machine(basic_config: BasicConfig, machine_config: MachineConfig, machine_client: MachineClient):
    logger.debug(
        "Initializing machine client and preparing arapipcd to run.")
    machine_client.daemons = []
    create_arapipcd(machine_client)
    machine_client.apps = []
    yield
    logger.debug(
        "Killing all apps & daemons and removing leftover shmem files.")
    machine_client.kill_all_apps(signal=signal.Signals.SIGINT)
    machine_client.kill_all_daemons(signal=signal.Signals.SIGINT)
    consume_core_dumps(basic_config,
                       machine_client, machine_config)
    os_name = machine_client.get_os_info().name
    if os_name == 'Linux':
        machine_client.execute("rm -f /dev/shm/pipc*")
        machine_client.execute("rm -f /dev/shm/*_*_*")
    elif os_name == 'QNX':
        machine_client.execute("rm -f /dev/shmem/pipc*")
        machine_client.execute("rm -f /dev/shmem/*_*_*")


@pytest.fixture(name="reset_machine_with_arapipcd_fs1", scope="function")
def fixture_reset_machine_with_arapipcd_fs1(basic_config: BasicConfig, machine_config_fs1: MachineConfig, machine_client_fs1: MachineClient):
    yield from reset_machine_with_arapipcd_on_machine(basic_config, machine_config_fs1, machine_client_fs1)


@pytest.fixture(name="reset_machine_with_arapipcd_fs2", scope="function")
def fixture_reset_machine_with_arapipcd_fs2(basic_config: BasicConfig, machine_config_fs2: MachineConfig, machine_client_fs2: MachineClient):
    yield from reset_machine_with_arapipcd_on_machine(basic_config, machine_config_fs2, machine_client_fs2)


@pytest.fixture(name="reset_machine_with_arapipcd_fs3", scope="function")
def fixture_reset_machine_with_arapipcd_fs3(basic_config: BasicConfig, machine_config_fs2: MachineConfig, machine_client_fs2: MachineClient):
    yield from reset_machine_with_arapipcd_on_machine(basic_config, machine_config_fs2, machine_client_fs2)


# UT specific fixture... TODO: Align with BTs and CTs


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
