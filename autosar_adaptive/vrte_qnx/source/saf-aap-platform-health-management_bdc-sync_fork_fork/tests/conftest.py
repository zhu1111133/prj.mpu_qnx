"""This file contains common pytest fixtures for following tests.

- Unit Test
- Component Test
- Binary Test
"""

import hashlib
import logging
import os
import shutil
import signal
import sys
import time
from pathlib import Path
from typing import Optional

import pytatoo
import pytest
from pytatoo import ConnectionDetails, ConnectionDetailsFactory, FsRemoteScp, SshClient
from pytatoo.variants import Variants

from tools.analyze_heap.analyze_heap import verify_heap_log
from tools.check_dlt.check_dlt import phm_filter, wait_for_matches
from tools.process_handler.process_handler import (
    Process,
    get_shared_memory_path,
)
from tools.ted_facade.ted_facade import ProcessEvents, TedFacade
from tools.tester_daemon_com.ted_com import TedCom
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin
from tools.tester_daemon_com.ted_exm_plugin import (
    FG0_MON1_INIT_FGSTATE,
    LOG_PROC_INITIALIZING,
    LOG_PROC_RUNNING,
    LOG_PROC_TERMINATED,
    LOG_PROC_TERMINATING,
    PHMTEST_0_PROCESS,
    PROC_INITIALIZING,
    PROC_RUNNING,
    PROC_TERMINATED,
    PROC_TERMINATING,
    TedExmPlugin,
)

sys.path.append(os.path.abspath('tests/VRTE_BT/pytest'))

# Fixed size for SupervisedEntity IPC communication
K_SUPERVISED_ENTITY_IPC_SIZE = 512

def pytest_addoption(parser):
    """Add pytest options.

    ini file options:
        - test_type: [Unit, Component, Binary]

    command line options:
        - '--ct': Select Software Component Test
    """
    parser.addini('test_type', type='string', help='Select test type [Unit, Component, Binary]', default=None)
    parser.addoption('--ct', action='store', help='Run single Component Test (manual start of qemu required!)', default=None)
    parser.addoption('--ut', action='store', help='Run single Unit Test (manual start of qemu required!)', default=None)

@pytest.fixture(name='get_ct', scope='session')
def fixture_get_ct(request):
    """Fixture: Get requested Software Component Test."""
    return request.config.getoption('--ct')

@pytest.fixture(name='get_ut', scope='session')
def fixture_get_ut(request):
    """Fixture: Get requested Software Component Test."""
    return request.config.getoption('--ut')

class PytestConfig:
    """Common configuration for pytest."""
    root_dir = Path.cwd()
    bt_dir = root_dir.joinpath('_bt')
    bt_log_dir = root_dir.joinpath('_bt','logs')
    bt_reports_dir = root_dir.joinpath('_test_reports', '_bt_reports')
    bt_stress_report_dir = root_dir.joinpath('_bt','pytest','Performance','stress_test')
    ct_dir = root_dir.joinpath('_ct')
    ct_reports_dir = root_dir.joinpath('_test_reports', '_ct_reports')
    ut_dir = root_dir.joinpath('_ut')
    ut_reports_dir = root_dir.joinpath('_test_reports', '_ut_reports')
    ut_coverage_dir = root_dir.joinpath('_test_reports', '_codecoverage_reports')

    def __init__(self):
        """Initialization for PytestConfig."""
        os.makedirs(str(self.bt_reports_dir), exist_ok=True)

@pytest.fixture(name='basic_config', scope='session')
def fixture_basic_config() -> PytestConfig:
    """Fixture: Get basic pytest configuration."""
    return PytestConfig()

@pytest.fixture(name='reset_report_folder', scope='session', autouse=True)
def fixture_reset_report_folder(request, basic_config):
    """Fixture: Reset generated report folder."""
    test_type = request.config.getini('test_type')

    if test_type == 'Unit':
        if basic_config.ut_reports_dir.exists():
            shutil.rmtree(basic_config.ut_reports_dir)
        os.makedirs(basic_config.ut_reports_dir)
        if basic_config.ut_coverage_dir.exists():
            shutil.rmtree(basic_config.ut_coverage_dir)
        os.makedirs(basic_config.ut_coverage_dir)
    elif test_type == 'Component':
        if basic_config.ct_reports_dir.exists():
            shutil.rmtree(basic_config.ct_reports_dir)
        os.makedirs(basic_config.ct_reports_dir)
    elif test_type == 'Binary':
        if basic_config.bt_reports_dir.exists():
            shutil.rmtree(basic_config.bt_reports_dir)
        os.makedirs(basic_config.bt_reports_dir)
        if basic_config.bt_stress_report_dir.exists():
            shutil.rmtree(basic_config.bt_stress_report_dir)
        os.makedirs(basic_config.bt_stress_report_dir)
    else:
        raise Exception('No known test_type found')

@pytest.fixture(name='reset_log_folder', scope='session', autouse=True)
def fixture_reset_log_folder(request, basic_config):
    """Fixture: Reset log folder."""
    test_type = request.config.getini('test_type')

    if test_type == 'Binary':
        if basic_config.bt_log_dir.exists():
            shutil.rmtree(basic_config.bt_log_dir)
        os.makedirs(basic_config.bt_log_dir)

@pytest.fixture(name='start_qemu', scope='session', autouse=True)
def fixture_start_qemu(request, basic_config, reset_report_folder, reset_log_folder, get_ut, get_ct):
    """Fixture: Start qemu."""
    _ = reset_report_folder
    _ = reset_log_folder

    test_dir = Path
    test_type = request.config.getini('test_type')

    if test_type == 'Unit':
        test_dir = basic_config.ut_dir
    elif test_type == 'Component':
        test_dir = basic_config.ct_dir
    elif test_type == 'Binary':
        test_dir: Path = basic_config.bt_dir
    else:
        raise Exception('No known test_type found')

    shutil.copy(test_dir.joinpath('qemu-disk.qcow2'), test_dir.joinpath('qemu-disk-tmp.qcow2'))

    variant_management: Variants = Variants()
    # Load variant data from profiles path and reading the variant data from a store file.
    variant_management.load_from_store(store_tar_gz_path=Path(test_dir.joinpath('variant-store.tar.gz')))

    qemu = pytatoo.QemuCtrl(f'{test_dir!s}/qemu-config.json')
    is_qemu_relevant = get_ut is None and get_ct is None
    if is_qemu_relevant:
        qemu.start()

    yield qemu

    if is_qemu_relevant:
        qemu.stop()
    variant_management.close()

@pytest.fixture(name='get_ssh', scope='session')
def fixture_get_ssh(start_qemu):
    """Fixture: Get SSH connection."""
    # Define connection details using the pytatoo framework.
    _ = start_qemu

    ssh_timeout = 30.0
    connection_details: ConnectionDetails = ConnectionDetailsFactory() \
        .with_name('qemu') \
        .with_hostname('127.0.0.1') \
        .with_port(2210) \
        .with_credentials_from_variants() \
        .build()

    # Create a SSH client using the pytatoo framework.
    ssh: SshClient = SshClient(connection_details=connection_details, timeout=ssh_timeout)
    ssh.connect()

    yield ssh
    ssh.close()

@pytest.fixture(name='get_ssh2', scope='session')
def fixture_get_ssh2(start_qemu):
    """Fixture: Get second SSH connection for extending active number of connections.

    Note: Currently there is an upper limit (9 connections) for single ssh connection factory object.
    This fixture is used only when any test refers to more than 9 connections. e.g., three watchdog test
    """
    # Define connection details using the pytatoo framework.
    _ = start_qemu

    ssh2_timeout = 30.0
    connection_details2: ConnectionDetails = ConnectionDetailsFactory() \
        .with_name('qemu') \
        .with_hostname('127.0.0.1') \
        .with_port(2210) \
        .with_credentials_from_variants() \
        .build()

    # Create a SSH client using the pytatoo framework.
    ssh2: SshClient = SshClient(connection_details=connection_details2, timeout=ssh2_timeout)
    ssh2.connect()

    yield ssh2
    ssh2.close()

@pytest.fixture(name='get_scp', scope='session')
def fixture_get_scp():
    """Fixture: Get SCP connection."""
    # Define connection details using the pytatoo framework.
    connection_details: ConnectionDetails = ConnectionDetailsFactory() \
        .with_name('qemu') \
        .with_hostname('127.0.0.1') \
        .with_port(2210) \
        .with_credentials_from_variants() \
        .build()

    try:
        with FsRemoteScp(connection_details) as scp_client:
            yield scp_client
    except OSError as exc:
        raise UserWarning('Cannot enable FsRemoteScp connection') from exc

@pytest.fixture(name='get_dlt')
def fixture_get_dlt(start_phmd_required_processes) -> pytatoo.dlt.DltReader:
    """Fixture: Get DltReader connection."""
    _ = start_phmd_required_processes
    reader: pytatoo.dlt.DltReader = pytatoo.dlt.DltReader()
    if not reader.connect_hostname_port():
        raise RuntimeError('Failed to connect to DLT daemon.')

    yield reader

    reader.shutdown()

@pytest.fixture(name='get_os_info', scope='session')
def fixture_get_os_info():
    """Fixture: Get OS info."""
    os_info = Variants().variant_data.target_info.operating_system.name.lower()
    if 'neutrino' in os_info or 'linux' in os_info:
        pass
    else:
        raise Exception('Unkown operating system')
    return os_info

@pytest.fixture(name='start_phmd_required_processes', scope='session')
def fixture_start_phmd_required_processes(start_phmd_required_processes_without_pipc, start_pipcd):
    """Fixture: Start required processes for PHM Daemon.

    Order of processes: mq, dlt_qnx_system, dlt_daemon, pipcd
    """
    _ = start_phmd_required_processes_without_pipc
    _ = start_pipcd
    return

@pytest.fixture(name='start_pipcd', scope='session')
def fixture_start_pipcd(get_ssh):
    """Fixture: Start pipc as required process for PHM Daemon."""
    process_config_arapipcd = pytatoo.ProcessConfiguration(
        name='arapipcd',
        executable_path=Path('/opt/vrte/rb-com/bin/arapipcd'),
        environment_variables={'LD_LIBRARY_PATH': '/opt/vrte/lib:$LD_LIBRARY_PATH'},
        log_stdout=False,
    )
    process_arapipcd = Process(get_ssh, process_config_arapipcd)
    process_arapipcd.start()
    process_arapipcd.wait_for_running(timeout=3)
    yield
    process_arapipcd.stop()

@pytest.fixture(name='start_phmd_required_processes_without_pipc', scope='session')
def fixture_start_phmd_required_processes_without_pipc(get_ssh, get_os_info):
    """Fixture: Start required processes for PHM Daemon without pipc."""
    logger = logging.getLogger()
    ssh: SshClient = get_ssh

    phmd_required_procs_group = pytatoo.ProcessGroupHandler(connection=ssh, auto_purge_terminated=True)
    phmd_required_procs_group.create_batch(name='phmd_required_procs')

    if get_os_info == 'neutrino':
        process_config_mq = pytatoo.ProcessConfiguration(
            name='mq',
            executable_path=Path('/opt/vrte/prp-os-addons/bin/mq'),
            environment_variables={'LD_LIBRARY_PATH': '/opt/vrte/lib:$LD_LIBRARY_PATH'},
            arguments=['-d'],
            optional=True,
            log_stdout=False,
        )
        _ = phmd_required_procs_group.create_process(process_configuration=process_config_mq, add_to_batch_name='phmd_required_procs')

        process_config_dlt_qnx_system = pytatoo.ProcessConfiguration(
            name='dlt_qnx_system',
            executable_path=Path('/opt/vrte/dev-aap-dlt/bin/dlt-qnx-system'),
            environment_variables={'LD_LIBRARY_PATH': '/opt/vrte/lib:$LD_LIBRARY_PATH'},
            log_stdout=False,
        )
        _ = phmd_required_procs_group.create_process(process_configuration=process_config_dlt_qnx_system, add_to_batch_name='phmd_required_procs')

    process_config_dlt_daemon = pytatoo.ProcessConfiguration(
        name='dlt_daemon',
        executable_path=Path('/opt/vrte/dev-aap-dlt/bin/rb-dltd'),
        environment_variables={'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/dev-aap-dlt/etc/ecu-cfg/dltd',
                               'LD_LIBRARY_PATH': '/opt/vrte/lib:$LD_LIBRARY_PATH'},
        log_stdout=False,
    )
    _ = phmd_required_procs_group.create_process(process_configuration=process_config_dlt_daemon, add_to_batch_name='phmd_required_procs')

    logger.info('Start rb-phmd required processes ...')
    phmd_required_procs_group.start_batch(name='phmd_required_procs')
    for process in phmd_required_procs_group.batches['phmd_required_procs']:
        process.wait_for_running(timeout=3)

    yield

    phmd_required_procs_group.stop_batch(name='phmd_required_procs')


def fixture_was_parameterized(request):
    """Returns true if the given request was parameterized or not.

    Parameterization of a test fixture can be done with
    @pytest.mark.parametrize('my_fixture', [param1, param2, ...], indirect=True)
    """
    try:
        # Intentionally unused
        params = request.param # noqa F841
    except AttributeError:
        return False
    return True

@pytest.fixture(name='restart_watchdog_driver')
def fixture_restart_watchdog_driver(request, get_ssh2, get_os_info):
    """Fixture: Restart Watchdog Driver.

    This is only available for QNX
    """
    if get_os_info != 'neutrino':
        logging.warning('vrte-watchdog is only available for QNX-neutrino, skipping start of watchdog driver.')
        yield
        return

    ssh: SshClient = get_ssh2

    watchdog_procs_group = pytatoo.ProcessGroupHandler(connection=ssh, auto_purge_terminated=True)
    watchdog_procs_group.create_batch(name='watchdog_procs')

    if not fixture_was_parameterized(request):
        process_config_watchdog = pytatoo.ProcessConfiguration(
            name='rb-watchdog',
            executable_path=Path('/opt/vrte/saf-psx-watchdog/bin/rb-watchdog'),
            environment_variables={'LD_LIBRARY_PATH': '/opt/vrte/lib:$LD_LIBRARY_PATH'},
            log_stdout=False,
            arguments = ['>', '/tmp/rb-watchdog.log'],
        )
        _ = watchdog_procs_group.create_process(process_configuration=process_config_watchdog, add_to_batch_name='watchdog_procs')
    else:
        # The parameters contain the environment variables for each watchdog driver process
        process_configs_watchdog = []
        for index, wdg_env in enumerate(request.param):
            process_configs_watchdog.append(pytatoo.ProcessConfiguration(
                name='rb-watchdog',
                executable_path=Path('/opt/vrte/saf-psx-watchdog/bin/rb-watchdog'),
                log_stdout=False,
                environment_variables = {'LD_LIBRARY_PATH': '/opt/vrte/lib:$LD_LIBRARY_PATH',
                                         wdg_env[0]: wdg_env[1]},
                arguments = ['>', '/tmp/rb-watchdog_' + str(index) + '.log'],
            ))
            _ = watchdog_procs_group.create_process(process_configuration=process_configs_watchdog[index], add_to_batch_name='watchdog_procs')

    watchdog_procs_group.start_batch(name='watchdog_procs')
    for process in watchdog_procs_group.batches['watchdog_procs']:
        process.wait_for_running(timeout=3)

    yield

    watchdog_procs_group.stop_batch(name='watchdog_procs')

class PhmParams:
    """Helper class for easier configuration of PHM process."""
    # Initialize with parameters
    def __init__(self, cycle_time=None, wdg_file=None, wdg_timeout_max=None, config=None, exit_code=0):
        """Initialize PhmParams."""
        # If no specific config is defined, we take the default config path
        # and select a subfolder based on cycle time and wdg settings
        if not config:
            config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/'

            # Non-default cycle time specified
            # We need to point to a specific machine configuration
            if cycle_time:
                config += 'phmcore_' + str(cycle_time) +'ms'

            # We need to point to a specific machine configuration with watchdog configured
            if wdg_timeout_max:
                assert wdg_file == '/dev/watchdog'
                config += '_wdg_' + str(wdg_timeout_max) + 'ms'
        else:
            # A specific config path was provided, so we just take the path as it is
            pass

        self.env = [('ECUCFG_ENV_VAR_ROOTFOLDER', config)]
        self.config = config
        self.cycle_time = cycle_time
        self.exit_code = exit_code

    @classmethod
    def from_config(cls, config):
        """Initialize from pytest param configuration format."""
        params = PhmParams()
        envs, conf_path, cycle_time, exit_code = config
        params.env = envs
        params.config = conf_path
        params.cycle_time = cycle_time
        params.exit_code = exit_code
        return params

    def get_phm_config_path(self):
        """Get PHM config path."""
        return self.config

    def get_cycle_time(self):
        """Get cycle time."""
        return self.cycle_time

    # Convert to the pytest expected parameter type
    def to_param(self):
        """Convert to the pytest expected parameter type."""
        return (self.env, self.config, self.cycle_time, self.exit_code)

def get_phm_process_config_without_parameterized():
    """Get PHM process configuration without parameterized."""
    return pytatoo.ProcessConfiguration(
        name='rb-phmd',
        executable_path=Path('/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd'),
        environment_variables={'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg'},
        pre_execution_command='. /opt/vrte/phm_setup.sh',
        log_to_file=True,
        log_stdout=False,
    )

def get_phm_process_config(request):
    """Get PHM process configuration with parameterized."""
    process_config_phm = pytatoo.ProcessConfiguration(
        name='rb-phmd',
        executable_path=Path('/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd'),
        environment_variables={'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg'},
        pre_execution_command='. /opt/vrte/phm_setup.sh',
        log_to_file=True,
        log_stdout=False,
    )

    if fixture_was_parameterized(request):
        params = PhmParams.from_config(request.param)
        process_config_phm.environment_variables = dict(params.env)
        process_config_phm.expected_exit_code = params.exit_code
        logging.info('Starting phmd with config root path: %s', params.get_phm_config_path())
    return process_config_phm

@pytest.fixture(name='get_periodicity')
def fixture_get_periodicity(request):
    """Fixture: Get periodicity."""
    return request.param

@pytest.fixture(name='restart_phm')
def fixture_restart_phm(request, start_phmd_required_processes, get_ssh, get_dlt, restart_ted, get_ted_facade):
    """Fixture: Restart PHM Daemon with mock exm library.

    Waits until rb-phmd reports execution state via ExM ExecutionClient API.
    Note: Ted is now a startup dependency because we need the exm plugin to create the shared memory first.
    """
    _, _ = restart_ted
    _ = get_ted_facade
    _ = start_phmd_required_processes

    messages = []
    ssh: SshClient = get_ssh
    logger = logging.getLogger()

    # In order to store heap logs in a specific folder in the context of parametrized tests,
    # create hashed string out of raw testcase name.
    testname_hashed = hashlib.md5(request.node.name.encode('utf-8')).hexdigest()
    ssh.exec_command(f'mkdir -p /tmp/{testname_hashed}/', block_until_eof=True)

    process_config_phmd = get_phm_process_config(request)
    heap_env = {'HEAP_TRACE_ENABLED_LATER': '1', \
                'HEAP_TRACE': '/tmp/' + testname_hashed + '/phm_heap.log', \
                'LD_PRELOAD': '/opt/vrte/lib/libheap_trace.so:$LD_PRELOAD'}
    process_config_phmd.environment_variables.update(heap_env)
    process_phmd = Process(ssh, process_config_phmd)

    dlt: pytatoo.dlt.DltReader = get_dlt
    process_phmd.start()

    if process_config_phmd.expected_exit_code == 0:
        process_phmd.wait_for_running(timeout=3)
        # Wait until we have all the logs from PHM startup
        wait_for_matches(dlt, ['report execution state'], timeout_seconds=10)
    else:
        # Wait until we have all the logs of the failed PHM startup
        wait_for_matches(dlt, ['Initialization of the PHM daemon failed!'], timeout_seconds=10)

    messages = dlt.get_list_filtered(filters=[phm_filter], consume=True)
    for message in messages:
        logger.info(message.payload.get_payload_as_string())

    yield messages, process_phmd

    logger.info('Hashed testname: %s', testname_hashed)
    save_logs(request, ssh, testname_hashed)
    process_phmd.send_signal(signal.Signals.SIGTERM)
    assert verify_heap_log(str(request.node.name))


class TedParams:
    """Helper class for easier configuration of Ted process.

    This allows to configure the phm configuration loaded by TED as well as
    pinning TED processes to a specified core
    """
    def __init__(self, config_name : Optional[str] = None, core_affinity : Optional[int] = None, exit_code = 0):
        """Initialize TedParams."""
        self.config_name = config_name
        self.core_affinity = core_affinity
        self.exit_code = exit_code

    @classmethod
    def from_config(cls, config):
        """Initialize from pytest param configuration format."""
        params = TedParams()
        config, core, exit_code = config
        params.config_name = config
        params.core_affinity = core
        params.exit_code = exit_code
        return params

    def to_param(self):
        """Convert to pytest param configuration format."""
        return (self.config_name, self.core_affinity, self.exit_code)

def get_ted_process(request, cfg_name : str, port : int):
    """Get tester daemon process."""
    process_config_ted = pytatoo.ProcessConfiguration(
        name=cfg_name,
        executable_path=Path('/opt/vrte/saf-tester-daemon/bin/rb_ted'),
        environment_variables={'LD_LIBRARY_PATH': '/opt/vrte/lib:$LD_LIBRARY_PATH'},
        arguments=['-p',str(port),'--verbose','255'],
        log_stdout=False,
    )

    ted_cfg_name = cfg_name
    if fixture_was_parameterized(request):
        params = TedParams.from_config(request.param)
        if params.config_name is not None:
            ted_cfg_name = params.config_name
        if params.core_affinity is not None:
            process_config_ted.arguments.extend(['--core',str(params.core_affinity)])
        process_config_ted.expected_exit_code = params.exit_code

    process_config_ted.environment_variables.update({'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/saf-tester-daemon/etc/ecu-cfg/' + ted_cfg_name})
    return process_config_ted

class TedStatus:
    """Tester Daemon status."""
    def __init__(self, restart_success : bool, cfg_name :str):  # noqa FBT001
        """Initialize TedStatus."""
        self.restart_success = restart_success
        self.cfg_name = cfg_name

    def __bool__(self):
        """Get restart status."""
        return self.restart_success

    def __nonzero__(self):
        """Get restart status."""
        return self.__bool__()

    def __eq__(self, other):
        """Compare two TedStatus."""
        if isinstance(other, TedStatus):
            return (self.cfg_name == other.cfg_name) and (self.restart_success == other.restart_success)
        if isinstance(other, bool):
            return (self.restart_success == other)
        return False

    def name(self):
        """Get config name."""
        return self.cfg_name

@pytest.fixture(name='restart_ted')
def fixture_restart_ted(request, get_ssh):
    """Fixture: Restart Tester Daemon."""
    ssh: SshClient = get_ssh

    cfg_name = 'librb_phmtest_process_0'
    process_config_ted = get_ted_process(request, cfg_name=cfg_name, port=7000)
    process_config_ted.arguments.extend(['2>', '/tmp/' + process_config_ted.name + '_' + cfg_name + '_err.log'])
    process_config_ted.arguments.extend(['>', '/tmp/' + process_config_ted.name + '_' + cfg_name + '.log'])
    process_ted = Process(ssh, process_config_ted)
    process_ted.start()
    if process_config_ted.expected_exit_code == 0:
        process_ted.wait_for_running(timeout=3)

    yield cfg_name, process_ted

    process_ted.stop()

    exec_shmem_path = get_shared_memory_path() + '/phm_exm*'
    ssh.exec_command(f'rm -rf {exec_shmem_path}', block_until_eof=True)

@pytest.fixture(name='restart_second_ted')
def fixture_restart_second_ted(request, get_ssh):
    """Fixture: Restart a second instance of Tester Daemon."""
    ssh: SshClient = get_ssh

    cfg_name2 = 'librb_phmtest_process_1'
    process_config_ted2 = get_ted_process(request, cfg_name=cfg_name2, port=7001)
    process_config_ted2.arguments.extend(['2>', '/tmp/' + process_config_ted2.name + '_' + cfg_name2 + '_err.log'])
    process_config_ted2.arguments.extend(['>', '/tmp/' + process_config_ted2.name + '_' + cfg_name2 + '.log'])
    process_ted2 = Process(ssh, process_config_ted2)

    process_ted2.start()
    if process_config_ted2.expected_exit_code == 0:
        process_ted2.wait_for_running(timeout=3)

    yield cfg_name2, process_ted2

    process_ted2.stop()

@pytest.fixture(name='restart_third_ted')
def fixture_restart_third_ted(request, get_ssh):
    """Fixture: Restart a third instance of Tester Daemon."""
    ssh: SshClient = get_ssh

    cfg_name3 = 'librb_phmtest_process_2'
    process_config_ted3 = get_ted_process(request, cfg_name=cfg_name3, port=7002)
    process_config_ted3.arguments.extend(['2>', '/tmp/' + process_config_ted3.name + '_' + cfg_name3 + '_err.log'])
    process_config_ted3.arguments.extend(['>', '/tmp/' + process_config_ted3.name + '_' + cfg_name3 + '.log'])
    process_ted3 = Process(ssh, process_config_ted3)

    process_ted3.start()
    if process_config_ted3.expected_exit_code == 0:
        process_ted3.wait_for_running(timeout=3)

    yield cfg_name3, process_ted3

    process_ted3.stop()

@pytest.fixture(name='restart_phm_and_ted')
def fixture_restart_phm_and_ted(restart_ted, restart_phm):
    """Fixture: Restart PHM Daemon and Tester Daemon."""
    phm_messages, process_phmd = restart_phm
    _, process_ted = restart_ted

    return phm_messages, process_phmd, process_ted

@pytest.fixture(name='restart_stm')
def fixture_restart_stm(request, start_phmd_required_processes, get_ssh):
    """Fixture: Restart STM simulator."""
    _ = start_phmd_required_processes
    ssh: SshClient = get_ssh

    # fetch options for StmSimulator
    binary_name, binary_arguments = request.param
    stm_arguments = binary_arguments if binary_name == 'StmSimulator' else ''

    process_config_stmsim = pytatoo.ProcessConfiguration(
        name='StmSimulator',
        executable_path=Path('/opt/vrte/dynamic/apps/swtests/PHM_SmokeTest/bin/StmSimulator'),
        arguments=stm_arguments.split(),
        environment_variables={'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/saf-tester-daemon/etc/ecu-cfg/stm_fake_process',
                               'LD_LIBRARY_PATH': '/opt/vrte/lib:$LD_LIBRARY_PATH'},
        log_to_file=True,
        log_stdout=False,
    )
    process_stmsim = Process(ssh, process_config_stmsim)
    process_stmsim.start()
    if process_config_stmsim.expected_exit_code == 0:
        process_stmsim.wait_for_running(timeout=3)

    yield

    process_stmsim.stop()

@pytest.fixture(name='restart_stm_phm_and_ted')
def fixture_restart_stm_phm_and_ted(start_phmd_required_processes, restart_phm_and_ted, restart_stm):
    """Fixture: Restart StmSimulator, PHM Daemon and Tester Daemon."""
    _ = start_phmd_required_processes
    _ = restart_stm

    return restart_phm_and_ted

def build_ted_com(port : int, load_com_plugin : bool = True, load_exm_plugin : bool = True): # noqa FBT001
    """Build TedCom class, connecting to given port.

    :param: port The TED port to connect to
    :return: TedCom
    """
    ted = TedCom('127.0.0.1', port, 0.005)
    if load_com_plugin:
        logging.info('Loading phmtest plugin')
        ted.load_plugin('librb_phmtest.so', 'phm')
    if load_exm_plugin:
        logging.info('Loading exm plugin')
        ted.load_plugin('librb_exm_plugin.so', 'exm')
    return ted

def build_ted_facade(ted : TedCom):
    """Build TedFacade with Com and Exm Plugin.

    :return: TedFacade
    """
    ted_phm_plugin = TedComPhmPlugin(ted.get_socket(), 'phm')
    ted_exm_plugin = TedExmPlugin(ted.get_socket(), 'exm')
    return TedFacade(ted, ted_phm_plugin, ted_exm_plugin)

@pytest.fixture(name='get_ted_facade')
def fixture_get_ted_facade(restart_ted):
    """Fixture: Get Tester Daemon API."""
    _, _ = restart_ted

    ted = build_ted_com(port=7000)
    facade = build_ted_facade(ted)

    yield facade

    ted.unload_plugin('phm')
    ted.unload_plugin('exm')

@pytest.fixture(name='get_second_ted_facade')
def fixture_get_second_ted_facade(restart_second_ted):
    """Fixture: Get Tester Daemon API for a second ted instance."""
    # No Exm plugin here, as it would fail to create the shared memory a second time
    _, _ = restart_second_ted

    ted = build_ted_com(port=7001, load_com_plugin=True, load_exm_plugin=False)
    facade = build_ted_facade(ted)

    yield facade

    ted.unload_plugin('phm')

@pytest.fixture(name='get_third_ted_facade')
def fixture_get_third_ted_facade(restart_third_ted):
    """Fixture: Get Tester Daemon API for a third ted instance."""
    # No Exm plugin here, as it would fail to create the shared memory a second time
    _, _ = restart_third_ted

    ted = build_ted_com(port=7002, load_com_plugin=True, load_exm_plugin=False)
    facade = build_ted_facade(ted)

    yield facade

    ted.unload_plugin('phm')


def wait_for_process_restart(ted: TedFacade, dlt: pytatoo.dlt.DltReader, asr_path : str = PHMTEST_0_PROCESS):
    """Waits until process is recognized as restarted by phm daemon.

    Args:
        ted: The TED facade.
        dlt: The DLT Reader.
        asr_path: The AUTOSAR Path of the process to restart.

    Caution: This resets the log capturing to not be influenced by any previous restart messages.
    """
    dlt.clear_list()
    event_flow = []
    event_flow.append(ProcessEvents(asrPath=asr_path, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE))
    event_flow.append(ProcessEvents(asrPath=asr_path, events=[PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE))
    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING])
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING])
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING])


def save_logs(request, ssh: pytatoo.SshClient, testname_hashed: str):
    """Save log files.

    :param request: test details
    :param ssh: ssh connection
    :param testname_hashed: hashed string of testcase name
    """
    test_name=str(request.node.name)
    logging.info('Downloading logs for test %s', test_name)
    local_path='./_bt/logs/' + test_name
    if not os.path.exists(local_path):
        os.makedirs(local_path)

    scp_client = pytatoo.FsRemoteScp(ssh)

    if wait_for_tmp_folder(ssh):
        # Subdirectories are not scanned to avoid copying accumated logs of parametrized tests.
        # If subdirectories need to be copied, please copy by specifying subdirectory explicitly in an additional command.
        scp_client.download(remote_path=Path('/tmp/'), local_path=Path(local_path), file_filter='.*\\.log', recursive = False, skip_last_folder=True)

        # Download heap logs only for currently running testcase. (You may see multiple folders from previous parametrized test runs.)
        scp_client.download(remote_path=Path('/tmp/' + testname_hashed + '/'), local_path=Path(local_path), skip_last_folder=True)
    else:
        pytest.fail('Cannot access /tmp/ folder downloading logs.')


def wait_for_tmp_folder(ssh: pytatoo.SshClient, retries: int = 5) -> bool:
    """Wait for /tmp/ folder with specified retries. This function is necessary to debug race conditions in pipeline.

    :param ssh: ssh connection
    :return: True if /tmp/ folder exists, else False.
    """
    for counter in range(retries):
        _, pipe_out, _ = ssh.exec_command_blocking('if [ -d /tmp/ ]; then echo FOUND; else echo NOT_FOUND; fi')
        logging.info('Checking if /tmp/ exists (attempt=%d)', counter)
        if pipe_out.strip() == 'FOUND':
            logging.info('/tmp/ is found.')
            return True
        time.sleep(1)
    return False

