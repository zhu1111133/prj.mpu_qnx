"""
Common pytest fixtures for
    - Unit Test
    - Component Test
    - Binary Test
"""

import logging
import os
import shutil
import time
import typing
from pathlib import Path
import paramiko
import pytatoo

import pytest
from tools.check_dlt.check_dlt import wait_for_matches, phm_filter
from tools.ted_facade.ted_facade import TedFacade, ProcessEvent

from tools.tester_daemon_com.ted_com import TedCom # pylint: disable=import-error
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin # pylint: disable=import-error
from tools.tester_daemon_com.ted_exm_plugin import * # pylint: disable=import-error
from tools.process_handler.process_handler import Process, terminate_process # pylint: disable=import-error
from tools.process_handler.process_handler import OsInfo # pylint: disable=import-error
from tools.process_handler.process_handler import start_process # pylint: disable=import-error
from tools.process_handler.process_handler import restart_process
from tools.tester_daemon_com.ted_exm_plugin import TedExmPlugin # pylint: disable=import-error
from tools.resource_monitor.resource_analysis import execute_resource_analysis, ssh_exec_command
from tools.resource_monitor.resource_report import generate_report

def pytest_addoption(parser):
    """
    Add pytest options

    ini file options:
        - test_type: [Unit, Component, Binary]

    command line options:
        - '--ct': Select Software Component Test
    """
    parser.addini("test_type", type="string", help="Select test type [Unit, Component, Binary]", default=None)
    parser.addoption("--ct", action="store", help="Run single Component Test (manual start of qemu required!)", default=None)
    parser.addoption("--ut", action="store", help="Run single Unit Test (manual start of qemu required!)", default=None)

@pytest.fixture(name="get_ct", scope="session")
def fixture_get_ct(request):
    """
    Fixture: Get requested Software Component Test
    """
    return request.config.getoption("--ct")

@pytest.fixture(name="get_ut", scope="session")
def fixture_get_ut(request):
    """
    Fixture: Get requested Software Component Test
    """
    return request.config.getoption("--ut")

class PytestConfig(): # pylint: disable=too-few-public-methods
    """
    Common configuration for pytest
    """
    root_dir = Path.cwd()
    bt_dir = root_dir.joinpath("_bt")
    bt_reports_dir = root_dir.joinpath("_test_reports", "_bt_reports")
    ct_dir = root_dir.joinpath("_ct")
    ct_reports_dir = root_dir.joinpath("_test_reports", "_ct_reports")
    ut_dir = root_dir.joinpath("_ut")
    ut_reports_dir = root_dir.joinpath("_test_reports", "_ut_reports")
    ut_coverage_dir = root_dir.joinpath("_test_reports", "_codecoverage_reports")

    def __init__(self):
        os.makedirs(str(self.bt_reports_dir), exist_ok=True)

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
    elif test_type == "Binary":
        if basic_config.bt_reports_dir.exists():
            shutil.rmtree(basic_config.bt_reports_dir)
        os.makedirs(basic_config.bt_reports_dir)
    else:
        raise Exception('No known test_type found')

@pytest.fixture(name="start_qemu", scope="session", autouse=True)
def fixture_start_qemu(request, basic_config, reset_report_folder, get_ut, get_ct):
    """
    Fixture: Start qemu
    """
    test_dir = Path
    test_type = request.config.getini("test_type")

    if test_type == "Unit":
        test_dir = basic_config.ut_dir
    elif test_type == "Component":
        test_dir = basic_config.ct_dir
    elif test_type == "Binary":
        test_dir: Path = basic_config.bt_dir
    else:
        raise Exception('No known test_type found')

    shutil.copy(test_dir.joinpath("qemu-disk.qcow2"), test_dir.joinpath("qemu-disk-tmp.qcow2"))

    # Reinitialize VariantManagement singleton from storage file
    pytatoo.variant_management.VariantManagement.instance(profiles=test_dir, from_store=True)
    qemu = pytatoo.target.QemuCtrl(f"{str(test_dir)}/qemu-config.json")
    if get_ut is None and get_ct is None:
        qemu.start()

    yield qemu

@pytest.fixture(name="get_ssh", scope="session")
def fixture_get_ssh(start_qemu) -> paramiko.SSHClient:
    """
    Fixture: Get SSH connection
    """
    ssh_timeout = 30.0
    ssh = paramiko.SSHClient()
    ssh.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    ssh.connect("127.0.0.1", "2210", "root", "root", timeout=ssh_timeout, auth_timeout=ssh_timeout, banner_timeout=ssh_timeout)

    yield ssh

@pytest.fixture(name="get_dlt")
def fixture_get_dlt(start_phmd_required_processes) -> pytatoo.dlt.DltReader:
    """
    Fixture: Get DltReceive connection
    """
    reader: pytatoo.dlt.DltReader = pytatoo.dlt.DltReader()
    if not reader.connect_hostname_port():
        raise RuntimeError('Failed to connect to DLT daemon.')

    yield reader

    reader.shutdown()

@pytest.fixture(name="get_os_info", scope="session")
def fixture_get_os_info(get_ssh):
    """
    Fixture: Get OS info
    """
    ssh: paramiko.SSHClient = get_ssh
    os_info = OsInfo()

    _, pipe_out, pipe_err = ssh.exec_command("cat /etc/issue")
    if pipe_err.readline() != "":
        raise Exception("Cannot determine os issue info file '/etc/issue' does not exist!")
    info = pipe_out.readline()
    if "QNX" in info:
        os_info.name = "QNX"
    elif "LINUX" in info:
        os_info.name = "LINUX"
    else:
        raise Exception("Unkown operating system")

    yield os_info

@pytest.fixture(name="start_pipcd", scope="session")
def fixture_start_pipcd(get_ssh, get_os_info):
    pipcd = Process()
    pipcd.identifier = "arapipcd"
    pipcd.bin_folder = "/opt/vrte/rb-com/bin/"
    pipcd.bin_name = "arapipcd"
    assert start_process(get_ssh, pipcd, get_os_info)
    yield
    terminate_process(get_ssh, pipcd, get_os_info)

@pytest.fixture(name="start_phmd_required_processes", scope="session")
def fixture_start_phmd_required_processes(get_ssh, get_os_info):
    """
    Fixture: Start required processes for PHM Daemon
    """
    ssh: paramiko.SSHClient = get_ssh
    all_started = True
    logger = logging.getLogger()

    dlt_daemon = Process()
    dlt_daemon.identifier = "dlt_daemon"
    dlt_daemon.bin_folder = "/opt/vrte/dev-aap-dlt/bin/"
    dlt_daemon.bin_name = "rb-dltd"
    dlt_daemon.start_arguments = ""
    dlt_daemon.env_variables.append(("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/dev-aap-dlt/etc/ecu-cfg/dltd"))

    if get_os_info.name == "QNX":
        dlt_qnx_system = Process()
        dlt_qnx_system.identifier = "dlt_qnx_system"
        dlt_qnx_system.bin_folder = "/opt/vrte/dev-aap-dlt/bin/"
        dlt_qnx_system.bin_name = "dlt-qnx-system"
        dlt_qnx_system.start_arguments = ""

    mq = Process()
    mq.identifier = "mq"
    mq.bin_folder = "/opt/vrte/prp-os-addons/bin/"
    mq.bin_name = "mq"
    mq.start_arguments = "-d"
    mq.optional = True

    arapipcd = Process()
    arapipcd.identifier = "arapipcd"
    arapipcd.bin_folder = "/opt/vrte/rb-com/bin/"
    arapipcd.bin_name = "arapipcd"
    arapipcd.start_arguments = ""

    required_procs: typing.List[Process] = [
        dlt_daemon,
        mq,
        arapipcd,
    ]

    if get_os_info.name == "QNX":
        required_procs.append(dlt_qnx_system)

    logger.info("Start rb-phmd required processes ...")
    for process in required_procs:
        if not start_process(ssh, process, get_os_info):
            all_started = False
    time.sleep(1)
    return all_started

def fixtureWasParameterized(request):
    """
    Returns true if the given request was parameterized or not.
    Parameterization of a test fixture can be done with
    @pytest.mark.parametrize('my_fixture', [param1, param2, ...], indirect=True)
    """
    try:
        # Intentionally unused
        params = request.param
    except AttributeError:
        return False
    return True

@pytest.fixture(name="restart_watchdog_driver")
def fixture_restart_watchdog_driver(request, get_ssh, get_dlt, get_os_info):
    """
    Fixture: Restart Watchdog Driver
    This is only available for QNX
    """
    if get_os_info.name != "QNX":
        logging.warning("vrte-watchdog is only available for QNX, skipping start of watchdog driver.")
        yield False
        return

    ssh: paramiko.SSHClient = get_ssh
    all_restarted = True
    vrte_watchdog = Process()
    vrte_watchdog.identifier = "vrte-watchdog"
    vrte_watchdog.bin_folder = "/opt/vrte/saf-psx-watchdog/bin/"
    vrte_watchdog.bin_name = "rb-watchdog"
    vrte_watchdog.start_arguments = ""
    # This fixture was used without parameterization
    if not fixtureWasParameterized(request):
        if restart_process(ssh, vrte_watchdog, get_os_info) is False:
            all_restarted = False
    else:
        # This fixture was used with parameterization
        # The parameters contain the environment variables for each watchdog driver process
        wdgEnvs = request.param
        # Terminate any previous watchdog driver that may be running
        terminate_process(get_ssh, vrte_watchdog, get_os_info)
        for env in wdgEnvs:
            vrte_watchdog.env_variables.append(env)
            vrte_watchdog.start_arguments = ""

            if start_process(ssh, vrte_watchdog, get_os_info) is False:
                all_restarted = False

    yield all_restarted

    if not fixtureWasParameterized(request):
        terminate_process(get_ssh, vrte_watchdog, get_os_info)
    else:
        for i in range(0, len(request.param)):
            terminate_process(get_ssh, vrte_watchdog, get_os_info)

# Helper class for easier configuration of PHM process
class PhmParams:
    # Initialize with parameters
    def __init__(self, cycle_time=None, wdg_file=None, wdg_timeout_max=None, config=None, exec="rb-phmd"):
        # If no specific config is defined, we take the default config path
        # and select a subfolder based on cycle time and wdg settings
        if not config:
            config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/"

            # Non-default cycle time specified
            # We need to point to a specific machine configuration
            if cycle_time:
                config += "phmcore_" + str(cycle_time) +"ms"

            # We need to point to a specific machine configuration with watchdog configured
            if wdg_timeout_max:
                assert wdg_file == "/dev/watchdog"
                config += "_wdg_" + str(wdg_timeout_max) + "ms"
        else:
            # A specific config path was provided, so we just take the path as it is
            pass

        self.env = [("ECUCFG_ENV_VAR_ROOTFOLDER", config)]
        self.exec = exec
        self.config = config
        self.cycle_time = cycle_time

    # Initialize from pytest param configuration format
    @classmethod
    def from_config(self, config):
        params = PhmParams()
        envs, exec, conf_path, cycle_time = config
        params.env = envs
        params.exec = exec
        params.config = conf_path
        params.cycle_time = cycle_time
        return params

    def get_phm_config_path(self):
        return self.config

    def get_cycle_time(self):
        return self.cycle_time

    # Convert to the pytest expected parameter type
    def to_param(self):
        return (self.env, self.exec, self.config, self.cycle_time)

def get_phm_process(request, binary_name="rb-phmd"):
    phmd = Process()
    phmd.identifier = "rb_phmd"
    phmd.bin_folder = "/opt/vrte/saf-aap-platform-health-management/bin/"
    phmd.bin_name = binary_name
    phmd.env_variables.append(("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg"))

    if fixtureWasParameterized(request):
        params = PhmParams.from_config(request.param)
        phmd.env_variables = params.env
        phmd.bin_name = params.exec
        logging.info("Starting phmd with config root path: " + params.get_phm_config_path())
    return phmd

@pytest.fixture(name="stress_test_report", scope='session')
def fixture_stress_test_report():
    yield
    # After all stress tests have been executed we generate the resource reports, combining the individual test results
    generate_report("./_bt/pytest/Performance/stress_test/")

@pytest.fixture(name="restart_phm_stress_test")
def fixture_restart_phm_stress_test(request, start_phmd_required_processes, get_ssh, get_os_info, get_dlt, restart_watchdog_driver, stress_test_report):
    """
    Fixture: Restart PHM Daemon (stress test)
    """
    assert start_phmd_required_processes is True
    all_restarted = True
    messages = []
    ssh: paramiko.SSHClient = get_ssh
    logger = logging.getLogger()
    measurement_interval = 5

    resmo = Process()
    resmo.identifier = "resmo"
    resmo.bin_folder = "/opt/vrte/dynamic/apps/swtests/PHM_SmokeTest/bin/"
    resmo.bin_name = "resmo"
    resmo.start_arguments = "-i " + str(measurement_interval) + " -b "

    phmd = get_phm_process(request)
    phmdcommand = "'/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd " + phmd.start_arguments + "'"
    resmo.start_arguments += phmdcommand
    resmo.env_variables = phmd.env_variables

    # Select the configuration that phm is being started with
    config = [env[1] for env in resmo.env_variables if env[0]=="ECUCFG_ENV_VAR_ROOTFOLDER"][0]

    dlt: pytatoo.dlt.DltReader = get_dlt
    # kill child process from fork() of previous resmo process as first step. Otherwise PHM construction fails.
    terminate_process(get_ssh, phmd, get_os_info, retries=5)
    terminate_process(get_ssh, resmo, get_os_info, retries=5)

    all_restarted = restart_process(ssh, resmo, get_os_info)

    ssh_exec_command("ls -l "+config+"  | grep .bin > /tmp/resmo_config_data_raw.log")

    if all_restarted is True:
        # Wait until we have all the logs from PHM startup
        wait_for_matches(dlt, ["report execution state"], timeoutInSeconds=10)

        messages = dlt.get_list_filtered(filters=[phm_filter], consume=True)
        for message in messages:
            logger.info(message.payload.get_payload_as_string())

    yield all_restarted, messages

    terminate_process(get_ssh, phmd, get_os_info, retries=5)
    terminate_process(get_ssh, resmo, get_os_info, retries=5)
    test_folder, test_name = determine_test_name(request, measurement_interval)
    execute_resource_analysis(test_folder, test_name, ssh)

def determine_test_name(request, measurement_interval : int):
    """
    Build folder and test name
    The folder name is the name of the pytest test case.
    The test case name identifies the test run for this scenario, i.e. containing the values of phm cycle time
    and reporting cycle that was used.
    The test name is built as follows: ct_<cycle time>_rc_<report cycle>_meas_<measurement interval>
    :return: (foldername, testname)
    """
    # Start with the name of the pytest case
    folder = str(request.node.name).split("[")[0]
    if fixtureWasParameterized(request):
        params = PhmParams.from_config(request.param)
        cycleTime = params.get_cycle_time()
        name = "ct_" + str(cycleTime)
        try:
            reporting_cycle = request.getfixturevalue("report_cycle")
            name += "_rc_" + str(reporting_cycle)
        except pytest.FixtureLookupError:
            logging.warning("Did not find report_cycle value")
        name += "_meas_" + str(measurement_interval)
    return folder, name


@pytest.fixture(name="restart_phm")
def fixture_restart_phm(request, start_phmd_required_processes, get_ssh, get_os_info, get_dlt):
    """
    Fixture: Restart PHM Daemon
    """
    assert start_phmd_required_processes is True
    all_restarted = True
    messages = []
    ssh: paramiko.SSHClient = get_ssh
    logger = logging.getLogger()

    phmd = get_phm_process(request)

    dlt: pytatoo.dlt.DltReader = get_dlt
    all_restarted = restart_process(ssh, phmd, get_os_info)

    if all_restarted is True:
        # Wait until we have all the logs from PHM startup
        wait_for_matches(dlt, ["report execution state"], timeoutInSeconds=10)

        messages = dlt.get_list_filtered(filters=[phm_filter], consume=True)
        for message in messages:
            logger.info(message.payload.get_payload_as_string())

    yield all_restarted, messages

    terminate_process(get_ssh, phmd, get_os_info)

@pytest.fixture(name="restart_phm_exm")
def fixture_restart_phm_exm(request, start_phmd_required_processes, get_ssh, get_os_info, get_dlt, restart_ted, get_ted_facade):
    """
    Fixture: Restart PHM Daemon with mock exm library
    Note: Ted is now a startup dependency because we need the exm plugin to create the shared memory first
    TODO: Remove duplication to fixture_restart_phm
    """
    assert start_phmd_required_processes is True
    all_restarted = True
    messages = []
    ssh: paramiko.SSHClient = get_ssh
    logger = logging.getLogger()

    phmd = get_phm_process(request, binary_name="rb-phmd-exm")

    dlt: pytatoo.dlt.DltReader = get_dlt
    all_restarted = restart_process(ssh, phmd, get_os_info)

    if all_restarted is True:
        # Wait until we have all the logs from PHM startup
        wait_for_matches(dlt, ["report execution state"], timeoutInSeconds=10)

        messages = dlt.get_list_filtered(filters=[phm_filter], consume=True)
        for message in messages:
            logger.info(message.payload.get_payload_as_string())

    yield all_restarted, messages

    terminate_process(get_ssh, phmd, get_os_info)

def get_ted_process(request, cfg_name : str, port : int):
    ted = Process()
    ted.identifier = cfg_name
    ted.bin_folder = "/opt/vrte/saf-tester-daemon/bin/"
    ted.bin_name = "rb_ted"
    ted.start_arguments = "-p " + str(port) + " --verbose 255"

    tedCfgName = cfg_name
    if fixtureWasParameterized(request):
        tedCfgName = request.param
    ted.env_variables.append(("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/saf-tester-daemon/etc/ecu-cfg/" + tedCfgName))
    return ted

@pytest.fixture(name="restart_ted")
def fixture_restart_ted(request, get_os_info, get_ssh):
    """
    Fixture: Restart Tester Daemon
    """
    all_restarted = True

    ted = get_ted_process(request, cfg_name="librb_phmtest_process_0", port=7000)
    all_restarted = restart_process(get_ssh, ted, get_os_info)

    yield all_restarted

    terminate_process(get_ssh, ted, get_os_info)
    ssh = get_ssh
    ssh.exec_command(f"rm -rf /dev/shm/phm_exm_process_state_server")

@pytest.fixture(name="restart_second_ted")
def fixture_restart_second_ted(request, get_os_info, get_ssh):
    """
    Fixture: Restart a second instance of Tester Daemon
    """
    all_restarted = True
    ted = get_ted_process(request, cfg_name="librb_phmtest_process_1", port=7001)
    # Not sure why, but termination of second instance is not working correctly for QNX without forced shutdown
    if get_os_info.name == "QNX":
        ted.force_shutdown=True
    # Note: If a second ted instance was running before (which should not happen), 
    # it would have been terminated together with the first ted instance
    all_restarted = start_process(get_ssh, ted, get_os_info)

    yield all_restarted

    terminate_process(get_ssh, ted, get_os_info)

@pytest.fixture(name="restart_phm_and_ted")
def fixture_restart_phm_and_ted(restart_ted, restart_phm):
    """
    Fixture: Restart PHM Daemon and Tester Daemon
    """
    phm_restarted, messages = restart_phm
    ted_restarted = restart_ted
    assert ted_restarted
    assert phm_restarted
    all_restarted = phm_restarted and ted_restarted

    yield all_restarted, messages

@pytest.fixture(name="restart_stm")
def fixture_restart_stm(request, start_phmd_required_processes, get_ssh, get_os_info):
    assert start_phmd_required_processes is True
    ssh: paramiko.SSHClient = get_ssh

    # fetch options for StmSimulator
    binary_name, binary_arguments = request.param
    if binary_name == "StmSimulator":
        stm_arguments = binary_arguments
    else:
        stm_arguments = ""

    stmsim = Process()
    stmsim.identifier = "stm-simulator"
    stmsim.bin_folder = "/opt/vrte/dynamic/apps/swtests/PHM_SmokeTest/bin/"
    stmsim.bin_name = "StmSimulator"
    stmsim.start_arguments = stm_arguments
    stmsim.env_variables.append(("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg"))

    all_restarted = restart_process(ssh, stmsim, get_os_info)

    yield all_restarted

    terminate_process(get_ssh, stmsim, get_os_info)


@pytest.fixture(name="restart_stm_phm_and_ted")
def fixture_restart_stm_phm_and_ted(request, start_phmd_required_processes, get_ssh, get_os_info, restart_phm_and_ted, restart_stm):
    """
    Fixture: Restart StmSimulator, PHM Daemon and Tester Daemon
    """
    assert start_phmd_required_processes is True

    all_restarted = restart_phm_and_ted and restart_stm

    yield all_restarted


@pytest.fixture(name="get_ted_plugin")
def fixture_get_ted_plugin():
    """
    Fixture: Get Tester Daemon phm plugin
    """
    ted = TedCom("127.0.0.1", 7000, 0.005)
    ted.load_plugin("librb_phmtest.so", "phm")
    ted.enter_plugin_mode("phm")
    ted_phm_plugin = TedComPhmPlugin(ted.get_socket(), "phm", 0.005)

    yield ted_phm_plugin

    ted.exit_plugin_mode("phm")
    ted.unload_plugin("phm")

def build_ted_com(port : int, load_com_plugin : bool = True, load_exm_plugin : bool = True):
    """
    Build TedCom class, connecting to given port
    :param: port The TED port to connect to
    :return: TedCom
    """
    ted = TedCom("127.0.0.1", port, 0.005)
    if load_com_plugin:
        logging.info("Loading phmtest plugin")
        ted.load_plugin("librb_phmtest.so", "phm")
    if load_exm_plugin:
        logging.info("Loading exm plugin")
        ted.load_plugin("librb_exm_plugin.so", "exm")
    return ted

def build_ted_facade(ted : TedCom):
    """
    Build TedFacade with Com and Exm Plugin
    :return: TedFacade
    """
    ted_phm_plugin = TedComPhmPlugin(ted.get_socket(), "phm")
    ted_exm_plugin = TedExmPlugin(ted.get_socket(), "exm")
    facade = TedFacade(ted, ted_phm_plugin, ted_exm_plugin)
    return facade

@pytest.fixture(name="get_ted_facade")
def fixture_get_ted_facade(get_ssh, restart_ted):
    """
    Fixture: Get Tester Daemon API
    """
    ted = build_ted_com(port=7000)
    facade = build_ted_facade(ted)

    yield facade

    ted.unload_plugin("phm")
    ted.unload_plugin("exm")

@pytest.fixture(name="get_second_ted_facade")
def fixture_get_second_ted_facade(get_ssh, restart_second_ted):
    """
    Fixture: Get Tester Daemon API for a second ted instance
    """
    # Exm plugin here, as it would fail to create the shared memory a second time
    ted = build_ted_com(port=7001, load_com_plugin=True, load_exm_plugin=False)
    facade = build_ted_facade(ted)

    yield facade

    ted.unload_plugin("phm")


def wait_for_process_restart(ted: TedFacade, dlt: pytatoo.dlt.DltReader, asrPath : str = PHMTEST_0_PROCESS):
    """
    Waits until process is recognized as restarted by phm daemon
    Caution: This resets the log capturing to not be influenced by any previous restart messages

    Args:
    :param ted: The TED facade
    :param dlt: The DLT Reader
    :param asrPath: The AUTOSAR Path of the process to restart
    """
    dlt.clear_list()
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=asrPath, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=asrPath, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=asrPath, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=asrPath, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=asrPath, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))
    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True
    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
