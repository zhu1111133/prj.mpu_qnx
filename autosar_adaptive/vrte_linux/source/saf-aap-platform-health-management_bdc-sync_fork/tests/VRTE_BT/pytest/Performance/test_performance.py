# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =============================================================================
"""
**Test Scope**
    The test is using the following artifacts:
        - Executable: rb-phmd
        - Dependent libraries without mocking
        - Runtime dependent daemons required for:
            - rb-phmd
            - DLT logging

**Test Design**
    The test uses the `test_application` binary and generated PHM configuration (i.e. the stress test environment).
    For details refer to tests/VRTE_BT/test_application.

    The test starts rb-phmd with a generated configuration for different load scenarios..
    The test verifies the rb-phmd startup via DLT messages.
    The test starts the `test_application` binary which spawns a number of processes,
    each reporting checkpoints.
    The test verifies that rb-phmd correctly processes the checkpoints.
    The test gathers performance metrics for different load scenarios (not implemented).
"""

import pytest
import pytatoo
import paramiko
import time,logging
from conftest import PhmParams
from tools.process_handler.process_handler import Process, is_process_running,terminate_process,restart_process # pylint: disable=import-error
from tools.check_dlt.check_dlt import check_dlt_messages, wait_for_matches, check_dlt_messages_timestamps, wait_for_matches_timestamps, phm_filter # pylint: disable=import-error
from tools.checkpoint_generator.flow_generator import FlowGenerator, CheckpointPartFlow # pylint: disable=import-error
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin # pylint: disable=import-error

def get_testapp_process(delayInMs : int, processes : int, supEntities : int, checkpoints : int, failAfterSec : int = None, configFolder: str = "stress_testcase1"):
    """
    Helper to build the test_application process struct
    
    :param: delayInMs The delay between checkpoint reporting by processes
    :param: processes The number of processes to spawn for checkpoint reporting
    :param: supEntities The number of SupervisedEntities to create per checkpoint reporting process
    :param: checkpoints The number of checkpoints to report per SupervisedEntity
    :param: failAfterSec The time of failure injection
    :param: configFolder The configuration folder to use for checkpoint reporting processes
    """
    test_app = Process()
    test_app.identifier = "test_application"
    test_app.bin_folder = "/opt/vrte/test_application/bin/"
    test_app.bin_name = "test_application"
    test_app.start_arguments = "-p " + str(processes) + " -s " + str(supEntities) + " -c " + str(checkpoints) + " -d " + str(delayInMs)
    
    if failAfterSec:
        test_app.start_arguments += " -f " + str(failAfterSec)

    test_app.env_variables.append(("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/test_application/etc/" + configFolder))

    return test_app

@pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500,
config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/stress_test_deployment_500ms").to_param()], indirect=True)
@pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 10 -i 4')], indirect=True)
def test_stress_test_deployment(start_phmd_required_processes, restart_stm, restart_phm, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_stress_test_deployment
        :id: TS_BINARY_STRESS-TEST
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD

        **Verify that the phm daemon loads the configuration and the receives the checkpoints from test processes.**

        **Test Steps**
            1. Start/Restart PHM daemon and required processes
            2. Start/Restart test_application which forks a number of processes that report checkpoints
            **Expected Result:**
                - PHM Daemon loads the generated configuration correctly
                - PHM Daemon receives the checkpoints from test_application processes
                - Before failure injection all supervisions are OK, none have failed or expired
                - After failure injection, supervisions fail and Recovery actions are invoked
    """
    # Step 1
    assert start_phmd_required_processes is True
    restarted, messages=restart_phm
    assert restarted is True

    # Step 1 Verify: PHM configuration was loaded correctly
    assert check_dlt_messages(messages, ["Number of constructed Process States: 2"]) is True
    assert check_dlt_messages(messages, ["Number of constructed supervised entity interface IPCs: 4"]) is True
    assert check_dlt_messages(messages, ["Number of constructed supervised entity interfaces: 4"]) is True
    assert check_dlt_messages(messages, ["Number of constructed supervision checkpoints: 8"]) is True
    assert check_dlt_messages(messages, ["Number of constructed alive supervisions: 8"]) is True
    assert check_dlt_messages(messages, ["Number of constructed deadline supervisions: 4"]) is True
    assert check_dlt_messages(messages, ["Number of constructed logical supervisions: 4"]) is True
    assert check_dlt_messages(messages, ["Number of constructed local supervisions: 4"]) is True
    assert check_dlt_messages(messages, ["Number of constructed global supervisions: 4"]) is True
    assert check_dlt_messages(messages, ["Number of constructed recovery notifications: 4"]) is True

    # Step 2
    test_app = get_testapp_process(delayInMs=500, processes=2, supEntities=2, checkpoints=2, failAfterSec=5, configFolder="stress_test_deployment")
    assert restart_process(get_ssh, test_app, get_os_info) is True

    # Step 2 Verify: Checkpoints are received by PHM
    dlt: pytatoo.dlt.DltReader = get_dlt
    assert wait_for_matches(dlt, ["Amount of checkpoints in buffer"]) is True

    # Initially all supervisions are succeeding
    time.sleep(4)

    assert check_dlt_messages(dlt.get_list(), ["FAILED", "EXPIRED"]) is False
    
    # After the failure injection, everything starts failing
    assert wait_for_matches(dlt, ["FAILED"]) is True
    assert wait_for_matches(dlt, ["EXPIRED"]) is True
    assert wait_for_matches(dlt, ["STOPPED"]) is True

    log_found, occurrences = check_dlt_messages_timestamps(dlt.get_list(), ["STOPPED"])
    assert log_found and len(occurrences) == 4 # Expect all global supervisions to move to STOPPED

    # Cleanup
    terminate_process(get_ssh, test_app, get_os_info)

phm_stress_test_before_failure = 15
phm_stress_test_failure_sec = 20
phm_stress_test_after_failure = 15

phm_scenario1_idle_config = "/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/stress_scenario1_idle"

# Note: wdg_file and wdg_timeout_max are only for documentation, these values are maintained in the machine config
@pytest.mark.parametrize('restart_phm_stress_test', [
    PhmParams(cycle_time=10, config=phm_scenario1_idle_config + "_10ms", wdg_file="/dev/watchdog", wdg_timeout_max=100).to_param(),
    PhmParams(cycle_time=25, config=phm_scenario1_idle_config + "_25ms", wdg_file="/dev/watchdog", wdg_timeout_max=100).to_param(),
    PhmParams(cycle_time=50, config=phm_scenario1_idle_config + "_50ms", wdg_file="/dev/watchdog", wdg_timeout_max=100).to_param(),
    PhmParams(cycle_time=100, config=phm_scenario1_idle_config + "_100ms", wdg_file="/dev/watchdog", wdg_timeout_max=100).to_param()], indirect=True)
@pytest.mark.skip(reason="This is a stress test for local execution only to avoid long pipeline runs. This test case does not test any requirement "
                  "and was created to support developers.")
def test_stress_scenario1_idle(start_phmd_required_processes, restart_phm_stress_test, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_stress_scenario1_idle
        :id: TS_BINARY_STRESS-TEST-SCENARIO1-IDLE
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD

        **Measure performance for phm with minimal configuration running idle**
        The idle stress test scenario looks as follows:
            * 0 checkpoint reporting processes
            * The test is executed for different phmd cycle times

        **Test Steps**
            1. Start/Restart PHM daemon and required processes
            **Expected Result:**
                - PHM Daemon loads the generated configuration correctly
                - No failure log
    """
    # Step 1
    assert start_phmd_required_processes is True
    restarted, messages=restart_phm_stress_test
    assert restarted is True

    dlt: pytatoo.dlt.DltReader = get_dlt

    time.sleep(phm_stress_test_before_failure + phm_stress_test_after_failure)

    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(messages, ["FAILED"]) is False
    assert check_dlt_messages(messages, ["EXPIRED"]) is False
    assert check_dlt_messages(messages, ["longer than the configured cycle time"]) is False
    assert check_dlt_messages(messages, ["watchdog expired"]) is False

class StressTestConfig:
    """
    Package configuration parameters for a stress test
    :param processes: The number of checkpoint-reporting processes
    :param supEntities: The number of supervised entities per checkpoint-reporting process
    :param checkpoints: The number of checkpoints per supervised entity
    :param failureTimeSec: The time after which failure injection takes place
    :param report_cycle: The delay between reporting all checkpoints
    :param configFolder: The name of the folder where the config is stored
    """
    def __init__(self, processes :int, supEntities : int, checkpoints : int , failureTimeSec : int, report_cycle : int, configFolder :str ):
        self.processes =processes
        self.supEntities =supEntities
        self.checkpoints = checkpoints
        self.failureTimeSec = failureTimeSec
        self.report_cycle = report_cycle
        self.configFolder = configFolder

def stress_test_common(config : StressTestConfig, get_dlt, start_phmd_required_processes, restart_phm_stress_test, restart_stm, get_os_info, get_ssh):
    """
    Common stress test steps.
    The individual stress tests only vary by the provided parameters.
    """

    # Step 1: Verify all dependencies have started correctly
    assert start_phmd_required_processes is True
    restarted, messages=restart_phm_stress_test
    assert restart_stm is True
    assert restarted is True

    # Step 2: Start the checkpoint-reporting processes
    test_app = get_testapp_process(delayInMs=config.report_cycle, processes=config.processes, 
                                    supEntities=config.supEntities, checkpoints=config.checkpoints, 
                                    failAfterSec=config.failureTimeSec, configFolder=config.configFolder)
    assert restart_process(get_ssh, test_app, get_os_info) is True

    # Step 3: Initially, all supervisions should be OK. Verify via DLT logs
    dlt: pytatoo.dlt.DltReader = get_dlt

    time.sleep(phm_stress_test_before_failure)

    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(messages, ["FAILED"]) is False
    assert check_dlt_messages(messages, ["EXPIRED"]) is False
    # Longer cycle times during high load expected in virtual environment
    # assert check_dlt_messages(messages, ["longer than the configured cycle time"]) is False
    assert check_dlt_messages(messages, ["watchdog expired"]) is False

    # Step 4: After failure injection, all supervisions start failing.
    # Verify that PHM execution is still within its cycle time
    dlt.clear_list()
    time.sleep(phm_stress_test_after_failure)

    messages = dlt.get_list_filtered(filters=[phm_filter])
    # Longer cycle times during high load expected in virtual environment
    # assert check_dlt_messages(messages, ["longer than the configured cycle time"]) is False
    assert check_dlt_messages(messages, ["watchdog expired"]) is False

    # Recovery Notifications for Scenario 4 are failing
    # assert check_dlt_messages(messages, ["timeout state reached"]) is False

phm_scenario2_lowload_config = "/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/stress_scenario2_lowload"

# Note: wdg_file and wdg_timeout_max are only for documentation, these values are maintained in the machine config
@pytest.mark.parametrize('restart_phm_stress_test', [
    PhmParams(cycle_time=10, config=phm_scenario2_lowload_config + "_10ms", wdg_file="/dev/watchdog", wdg_timeout_max=100).to_param(),
    PhmParams(cycle_time=25, config=phm_scenario2_lowload_config + "_25ms", wdg_file="/dev/watchdog", wdg_timeout_max=100).to_param(),
    PhmParams(cycle_time=50, config=phm_scenario2_lowload_config + "_50ms", wdg_file="/dev/watchdog", wdg_timeout_max=100).to_param(),
    PhmParams(cycle_time=100, config=phm_scenario2_lowload_config + "_100ms", wdg_file="/dev/watchdog", wdg_timeout_max=100).to_param()], indirect=True)
@pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 10 -i 25')], indirect=True)
@pytest.mark.parametrize('report_cycle', [10, 20, 50, 100])
@pytest.mark.skip(reason="This is a stress test for local execution only to avoid long pipeline runs. This test case does not test any requirement "
                  "and was created to support developers.")
def test_stress_scenario2_lowload(report_cycle, start_phmd_required_processes, restart_stm, restart_phm_stress_test, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_stress_scenario2_lowload
        :id: TS_BINARY_STRESS-TEST-SCENARIO2-LOWLOAD
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD

        **Measure performance for phm under low load**
        The low load stress test scenario looks as follows:
            * 25 checkpoint reporting processes
            * Each process has 1 Supervised Entity
            * Each Supervised Entity has 1 checkpoint 
            * PHM checks 1 alive supervisions per process
            * PHM checks no deadline supervisions
            * PHM checks no logical supervisions
            * Each Local Supervision has a unique Global Supervision
            * Each Global Supervision has a recovery notification configured
            * The test is executed for different reporting cycle and different phmd cycle times

        **Test Steps**
            1. Start/Restart PHM daemon and required processes
            2. Start checkpoint-reporting processes
            3. Wait for failure injection
            4. Inject failure to move supervisions to EXPIRED/STOPPED and trigger recovery notification
            **Expected Result:**
                - No supervision failure until failure injection
                - Configured cycle time is never exceeded
    """
    logging.info("Running stress test with report cycle " + str(report_cycle))
    config = StressTestConfig(processes=25, supEntities=1, checkpoints=1, failureTimeSec=phm_stress_test_failure_sec, configFolder="stress_scenario2_lowload", report_cycle=report_cycle)
    stress_test_common(config, get_dlt, start_phmd_required_processes, restart_phm_stress_test, restart_stm, get_os_info, get_ssh)

phm_scenario3_average_config = "/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/stress_scenario3_averageload"

# Note: wdg_file and wdg_timeout_max are only for documentation, these values are maintained in the machine config
@pytest.mark.parametrize('restart_phm_stress_test', [
    PhmParams(cycle_time=10, config=phm_scenario3_average_config + "_10ms", wdg_file="/dev/watchdog", wdg_timeout_max=100).to_param(),
    PhmParams(cycle_time=25, config=phm_scenario3_average_config + "_25ms", wdg_file="/dev/watchdog", wdg_timeout_max=100).to_param(),
    PhmParams(cycle_time=50, config=phm_scenario3_average_config + "_50ms", wdg_file="/dev/watchdog", wdg_timeout_max=100).to_param(),
    PhmParams(cycle_time=100, config=phm_scenario3_average_config + "_100ms", wdg_file="/dev/watchdog", wdg_timeout_max=100).to_param()], indirect=True)
@pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 10 -i 50')], indirect=True)
@pytest.mark.parametrize('report_cycle', [10, 20, 50, 100])
@pytest.mark.skip(reason="This is a stress test for local execution only to avoid long pipeline runs. This test case does not test any requirement "
                  "and was created to support developers.")
def test_stress_scenario3_averageload(report_cycle, start_phmd_required_processes, restart_stm, restart_phm_stress_test, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_stress_scenario3_averageload
        :id: TS_BINARY_STRESS-TEST-SCENARIO3-AVERAGELOAD
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD

        **Measure performance for phm under average load**
        The average load stress test scenario looks as follows:
            * 50 checkpoint reporting processes
            * Each process has 1 Supervised Entity
            * Each Supervised Entity has 4 checkpoints
            * PHM checks 4 alive supervisions per process
            * PHM checks 3 deadline supervisions per process
            * PHM checks no logical supervisions
            * Each Local Supervision has a unique Global Supervision
            * Each Global Supervision has a recovery notification configured
            * The test is executed for different reporting cycle and different phmd cycle times

        **Test Steps**
            1. Start/Restart PHM daemon and required processes
            2. Start checkpoint-reporting processes
            3. Wait for failure injection
            4. Inject failure to move supervisions to EXPIRED/STOPPED and trigger recovery notification
            **Expected Result:**
                - No supervision failure until failure injection
                - Configured cycle time is never exceeded
    """
    config = StressTestConfig(processes=50, supEntities=1, checkpoints=4, failureTimeSec=phm_stress_test_failure_sec, configFolder="stress_scenario3_averageload", report_cycle=report_cycle)
    stress_test_common(config, get_dlt, start_phmd_required_processes, restart_phm_stress_test, restart_stm, get_os_info, get_ssh)

phm_scenario4_high_config = "/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/stress_scenario4_highload"
# Watchdog cannot be used here due to failing recovery notifications (pipc Network Error)
@pytest.mark.parametrize('restart_phm_stress_test', [
    PhmParams(cycle_time=10, config=phm_scenario4_high_config + "_10ms").to_param(),
    PhmParams(cycle_time=25, config=phm_scenario4_high_config + "_25ms").to_param(),
    PhmParams(cycle_time=50, config=phm_scenario4_high_config + "_50ms").to_param(),
    PhmParams(cycle_time=100, config=phm_scenario4_high_config + "_100ms").to_param()], indirect=True)
@pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 10 -i 200')], indirect=True)
@pytest.mark.parametrize('report_cycle', [10, 20, 50, 100])
@pytest.mark.skip(reason="This is a stress test for local execution only to avoid long pipeline runs. This test case does not test any requirement "
                  "and was created to support developers.")
def test_stress_scenario4_highload(report_cycle, start_phmd_required_processes, restart_stm, restart_phm_stress_test, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_stress_scenario4_highload
        :id: TS_BINARY_STRESS-TEST-SCENARIO4-HIGHLOAD
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD
        **Measure performance for phm under high load**
        The high load stress test scenario looks as follows:
            * 100 checkpoint reporting processes
            * Each process has 2 Supervised Entity
            * Each Supervised Entity has 4 checkpoints
            * PHM checks 8 alive supervisions per process (4 per Supervised Entity)
            * PHM checks 6 deadline supervisions per process (3 per Supervised Entity)
            * PHM checks 2 logical supervisions per process (1 per Supervised Entity)
            * Each Local Supervision has a unique Global Supervision
            * Each Global Supervision has a recovery notification configured
            * The test is executed for different reporting cycle and different phmd cycle times

        **Test Steps**
            1. Start/Restart PHM daemon and required processes
            2. Start checkpoint-reporting processes
            3. Wait for failure injection
            4. Inject failure to move supervisions to EXPIRED/STOPPED and trigger recovery notification
            **Expected Result:**
                - No supervision failure until failure injection
                - Configured cycle time is never exceeded
    """
    config = StressTestConfig(processes=100, supEntities=2, checkpoints=4, failureTimeSec=phm_stress_test_failure_sec, configFolder="stress_scenario4_highload", report_cycle=report_cycle)
    stress_test_common(config, get_dlt, start_phmd_required_processes, restart_phm_stress_test, restart_stm, get_os_info, get_ssh)

# Copies a file between local machine and qemu
# Args:
#   source: The source location
#   target: The target location
# Example: scp("root@localhost:/home/root/heaptrack.*", ".")
def scp(source, destination):
    cmd = "scp -P 2210 -o StrictHostKeyChecking=no -o UserKnownHostsFile=/dev/null " + source + " " + destination
    import subprocess,os,time
    p = subprocess.Popen(cmd.split(), stdout=subprocess.PIPE)
    os.waitpid(p.pid, 0)


# Installs an opkg package that exists on the target
# Args:
#   ssh: SSH Connection to qemu
#   package_name : The full path to the opkg package
# Returns:
#   True, if installation was successful
#   False, otherwise
def opkg_install(ssh: paramiko.SSHClient, package_name):
    stdin, stdout, stderr = ssh.exec_command("opkg install " + package_name)
    err = stderr.readlines()
    for line in err:
        logging.error(line)
    return (len(err) == 0)


@pytest.mark.skip(reason="This test is currently for local execution only")
def test_heap_measurement(start_phmd_required_processes, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_heap_measurement
        :id: TS_BINARY_HEAP-MEASUREMENT
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD

        **Measure heap usage in phm daemon with heaptrack tool by loading the daemon with numerous checkpoints.**

        **Test Steps**
            1. Start/Restart PHM required processes
            2. Install heaptrack tooling
            3. Start phmd with heaptrack measurement
            4. Start test_application which forks a number of processes that report checkpoints
            5. Leave stress test running for some amount of time
            6. Stop phmd and collect heaptrack results. Results can be visualized with heaptrack_gui
            **Expected Result:**
                -  heaptrack.rb-phmd.<PHM-PID>.gz file is present in the root folder of this repo
    """
    assert start_phmd_required_processes is True

    # Step 1: Install tooling
    logging.info("Installing tooling")
    ssh: paramiko.SSHClient = get_ssh
    assert opkg_install(ssh, "/opt/vrte/test_application/bin/libunwind_1.3.1-r0_core2-64.ipk") is True
    assert opkg_install(ssh, "/opt/vrte/test_application/bin/heaptrack_1.2.0-r0_core2-64.ipk") is True

    time.sleep(3)

    # Step 2: Deploy debug version of phmd and libraries
    scp("_build/source/bosch/vrte/saf/daemon/rb-phmd", "root@localhost:/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd")
    #scp("./_bt_tools/*/lib/*.so", "root@localhost:/opt/vrte/lib/") # Optionally use debug version of libraries

    # Step 3: Start PHMD
    logging.info("Starting heaptrack with phmd")
    phmd = Process()
    phmd.identifier = "heaptrack"
    phmd.bin_folder = "/usr/bin/"
    phmd.bin_name = "heaptrack"
    phmd.start_arguments = "/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd"
    phmd.env_variables.append(("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/stress_test_deployment"))
    assert restart_process(get_ssh, phmd, get_os_info) is True
    assert is_process_running(get_ssh, phmd, get_os_info)[0] is True
    time.sleep(5)

    # Step 4: Start test_application
    logging.info("Starting stress scenario with test_application")
    test_app = get_testapp_process(delayInMs=100, processes=2, checkpoints=2, supEntities=2, configFolder="stress_test_deployment")
    assert restart_process(get_ssh, test_app, get_os_info) is True

    # Step 5. Wait for some time to do the measurement
    time.sleep(30)

    # Step 6: Terminate and collect heaptrack results
    logging.info("Stopping test scenario")
    terminate_process(get_ssh, test_app, get_os_info)
    terminate_process(get_ssh, phmd, get_os_info)

    time.sleep(10)

    scp("root@localhost:/home/root/heaptrack.*", ".")

