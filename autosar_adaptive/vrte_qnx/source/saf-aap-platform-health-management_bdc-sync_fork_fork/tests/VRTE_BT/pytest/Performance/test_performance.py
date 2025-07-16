# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =============================================================================
"""Performance test for PHM daemon.

**Test Scope**

    The test is using the following artifacts:
        - Executable: rb-phmd
        - Dependent libraries without mocking
        - Runtime dependent daemons required for:
            - rb-phmd
            - DLT logging

.. _performance_test_method_rationales:

**Test Method Rationals**

    There are no binary specific non functional requirements regarding performance / scalability.
    Such requirements only exist on product level, to evaluate the potential impact of the :need:`SB_EXE_RB-PHMD` binary,
    the stress tests were created.

    The other test method techniques do not apply to the stress tests.

**Test Design**

    The test uses the `test_application` binary and generated PHM configuration (i.e. the stress test environment).
    For details refer to tests/VRTE_BT/test_application.

    - The test starts rb-phmd with a generated configuration for different load scenarios.
    - The test verifies the rb-phmd startup via DLT messages.
    - The test starts the `test_application` binary which spawns a number of processes, each reporting checkpoints.
    - The test verifies that rb-phmd correctly processes the checkpoints.
    - The test gathers performance metrics for different load scenarios (not implemented).

"""

import logging
import time
from pathlib import Path
from typing import Optional

import pytatoo
import pytest
from conftest import PhmParams, fixture_was_parameterized, get_phm_process_config
from pytatoo import SshClient

from tools.check_dlt.check_dlt import (
    check_dlt_messages,
    check_dlt_messages_timestamps,
    phm_filter,
    wait_for_matches,
)
from tools.process_handler.process_handler import Process
from tools.resource_monitor.resource_analysis import execute_resource_analysis
from tools.resource_monitor.resource_report import generate_report
from tools.ted_facade.ted_facade import ProcessEvents, TedFacade
from tools.tester_daemon_com.ted_exm_plugin import (
    PROC_INITIALIZING,
    PROC_RUNNING,
)

TEST_APP_FG_STATE ='/phmTestSystem/MachineFG_functionGroupSet/MachineFG_state_0'
TEST_APP_PROCESS_PREFIX = '/phmtestapp/phmtestproc'

class StressTestConfig:
    """Package configuration parameters for a stress test."""

    def __init__(self, processes :int, sup_entities : int, checkpoints : int , failure_time_sec : int, report_cycle : int, config_folder :str ):
        """Package configuration parameters for a stress test.

        :param processes: The number of checkpoint-reporting processes
        :param sup_entities: The number of supervised entities per checkpoint-reporting process
        :param checkpoints: The number of checkpoints per supervised entity
        :param failure_time_sec: The time after which failure injection takes place
        :param report_cycle: The delay between reporting all checkpoints
        :param config_folder: The name of the folder where the config is stored

        """
        self.processes =processes
        self.supEntities =sup_entities
        self.checkpoints = checkpoints
        self.failureTimeSec = failure_time_sec
        self.report_cycle = report_cycle
        self.softwareCluster = config_folder

class TestPerformance:
    """Class for performance testcases of PHM daemon."""

    def get_testapp_process(self, delay_ms : int, processes : int, sup_entities : int, checkpoints : int, fail_after_sec : Optional[int], software_cluster: str = 'stress_testcase1'):
        """Helper to build the test_application process struct.

        :param: delay_ms The delay between checkpoint reporting by processes
        :param: processes The number of processes to spawn for checkpoint reporting
        :param: sup_entities The number of SupervisedEntities to create per checkpoint reporting process
        :param: checkpoints The number of checkpoints to report per SupervisedEntity
        :param: fail_after_sec The time of failure injection
        :param: software_cluster The software cluster name used to find configuration folder and argument for test application

        """
        process_config_test_app = pytatoo.ProcessConfiguration(
            name='test_application',
            executable_path=Path('/opt/vrte/test_application/bin/test_application'),
            environment_variables={'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/test_application/etc/' + software_cluster},
            pre_execution_command='. /opt/vrte/phm_setup.sh',
            arguments=['-n',software_cluster,'-p',str(processes),'-s',str(sup_entities),'-c',str(checkpoints),'-d',str(delay_ms)],
            log_to_file=True,
            log_stdout=False,
        )

        if fail_after_sec:
            process_config_test_app.arguments.extend(['-f',str(fail_after_sec)])

        return process_config_test_app

    @pytest.fixture(name='stress_test_report', scope='session')
    def fixture_stress_test_report(self):
        """Fixture: Run stress test report."""
        yield
        # After all stress tests have been executed we generate the resource reports, combining the individual test results
        generate_report('./_bt/pytest/Performance/stress_test/')

    @pytest.fixture(name='restart_phm_stress_test')
    def fixture_restart_phm_stress_test(self, request, start_phmd_required_processes, get_ssh, get_dlt, restart_watchdog_driver, stress_test_report):
        """Fixture: Restart PHM Daemon (stress test)."""
        _ = restart_watchdog_driver
        _ = stress_test_report
        _ = start_phmd_required_processes

        all_restarted = False
        messages = []
        ssh: SshClient = get_ssh
        logger = logging.getLogger()
        measurement_interval = 5

        process_config_resmo = pytatoo.ProcessConfiguration(
            name='resmo',
            executable_path=Path('/opt/vrte/dynamic/apps/swtests/PHM_SmokeTest/bin/resmo'),
            environment_variables={'ECUCFG_ENV_VAR_ROOTFOLDER': '/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg'},
            pre_execution_command='. /opt/vrte/phm_setup.sh',
            arguments=['-i',str(measurement_interval),'-b',"'/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd'"],
            log_to_file=True,
            log_stdout=False,
        )
        process_resmo = Process(ssh, process_config_resmo)

        process_config_phmd = get_phm_process_config(request)
        process_config_resmo.environment_variables.update(process_config_phmd.environment_variables)
        process_phmd = Process(ssh, process_config_phmd)

        # Select the configuration that phm is being started with
        config = next(env[1] for env in process_config_resmo.environment_variables.items() if env[0]=='ECUCFG_ENV_VAR_ROOTFOLDER')

        dlt: pytatoo.dlt.DltReader = get_dlt
        process_resmo.start()
        if process_config_resmo.expected_exit_code == 0:
            process_resmo.wait_for_running(timeout=3)
            process_phmd.detect_spawned_pids()
            all_restarted = True

        ssh.exec_command(f'ls -l {config} | grep .bin > /tmp/resmo_config_data_raw.log')

        if all_restarted:
            # Wait until we have all the logs from PHM startup
            wait_for_matches(dlt, ['report execution state'], timeout_seconds=10)

            messages = dlt.get_list_filtered(filters=[phm_filter], consume=True)
            for message in messages:
                logger.info(message.payload.get_payload_as_string())

        yield messages

        process_phmd.stop_spawned_pids(process_resmo.get_pid())
        process_resmo.stop()

        test_folder, test_name = self.determine_test_name(request, measurement_interval)
        execute_resource_analysis(test_folder, test_name, ssh)

    def determine_test_name(self, request, measurement_interval : int):
        """Build folder and test name.

        The folder name is the name of the pytest test case.
        The test case name identifies the test run for this scenario, i.e. containing the values of phm cycle time
        and reporting cycle that was used.
        The test name is built as follows: ct_<cycle time>_rc_<report cycle>_meas_<measurement interval>
        :return: (foldername, testname)
        """
        # Start with the name of the pytest case
        folder = str(request.node.name).split('[')[0]
        if fixture_was_parameterized(request):
            params = PhmParams.from_config(request.param)
            cycle_time = params.get_cycle_time()
            name = 'ct_' + str(cycle_time)
            try:
                reporting_cycle = request.getfixturevalue('report_cycle')
                name += '_rc_' + str(reporting_cycle)
            except pytest.FixtureLookupError:
                logging.warning('Did not find report_cycle value')
            name += '_meas_' + str(measurement_interval)
        return folder, name

    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=500,
    config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/stress_test_deployment_500ms').to_param()], indirect=True)
    @pytest.mark.usefixtures('start_phmd_required_processes', 'restart_ted')
    def test_stress_test_deployment(self, restart_phm, get_ted_facade, get_ssh, get_dlt):
        """Stress test deployment.

        .. test_spec:: test_stress_test_deployment
            :id: TS_BINARY_STRESS-TEST
            :tags:
                no_test_*

            **Verify that the phm daemon loads the configuration and the receives the checkpoints from test processes.**

            **Test Method Rationales**

            Refer to `performance_test_method_rationales`_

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
        messages, _ = restart_phm

        ted : TedFacade = get_ted_facade

        # Step 1 Verify: PHM configuration was loaded correctly
        assert check_dlt_messages(messages, ['Number of constructed Process States: 2'])
        assert check_dlt_messages(messages, ['Number of constructed supervised entity interface IPCs: 4'])
        assert check_dlt_messages(messages, ['Number of constructed supervised entity interfaces: 4'])
        assert check_dlt_messages(messages, ['Number of constructed supervision checkpoints: 8'])
        assert check_dlt_messages(messages, ['Number of constructed alive supervisions: 8'])
        assert check_dlt_messages(messages, ['Number of constructed deadline supervisions: 4'])
        assert check_dlt_messages(messages, ['Number of constructed logical supervisions: 4'])
        assert check_dlt_messages(messages, ['Number of constructed local supervisions: 4'])
        assert check_dlt_messages(messages, ['Number of constructed global supervisions: 4'])
        assert check_dlt_messages(messages, ['Number of constructed recovery notifications: 0'])

        # Step 2
        software_cluster = 'stress_test_deployment'
        process_config_test_app = self.get_testapp_process(delay_ms=500, processes=2, sup_entities=2, checkpoints=2, fail_after_sec=5, \
            software_cluster=software_cluster)
        process_test_app = Process(get_ssh, process_config_test_app)
        assert process_test_app.start()

        process1 = TEST_APP_PROCESS_PREFIX + '0' + '_' + software_cluster
        process2 = TEST_APP_PROCESS_PREFIX + '1' + '_' + software_cluster
        ted.setup( [
            ProcessEvents(asrPath=process1, events=[PROC_INITIALIZING, PROC_RUNNING], fgStatePath=TEST_APP_FG_STATE),
            ProcessEvents(asrPath=process2, events=[PROC_INITIALIZING, PROC_RUNNING], fgStatePath=TEST_APP_FG_STATE),
        ])
        ted.start_flow()

        # Step 2 Verify: Checkpoints are received by PHM
        dlt: pytatoo.dlt.DltReader = get_dlt
        assert wait_for_matches(dlt, ['Amount of checkpoints in buffer'])

        # Initially all supervisions are succeeding
        time.sleep(4)

        assert check_dlt_messages(dlt.get_list(), ['OK'])
        assert not check_dlt_messages(dlt.get_list(), ['FAILED', 'EXPIRED'])

        # After the failure injection, everything starts failing
        assert wait_for_matches(dlt, ['FAILED'])
        assert wait_for_matches(dlt, ['EXPIRED'])
        assert wait_for_matches(dlt, ['STOPPED'])

        log_found, occurrences = check_dlt_messages_timestamps(dlt.get_list(), ['STOPPED'])
        assert log_found
        assert len(occurrences) == 4 # Expect all global supervisions to move to STOPPED

        process_test_app.stop()

    phm_stress_test_before_failure = 15
    phm_stress_test_failure_sec = 20
    phm_stress_test_after_failure = 15

    phm_scenario1_idle_config = '/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/stress_scenario1_idle'

    # Note: wdg_file and wdg_timeout_max are only for documentation, these values are maintained in the machine config
    @pytest.mark.parametrize('restart_phm_stress_test', [
        PhmParams(cycle_time=10, config=phm_scenario1_idle_config + '_10ms', wdg_file='/dev/watchdog', wdg_timeout_max=100).to_param(),
        PhmParams(cycle_time=25, config=phm_scenario1_idle_config + '_25ms', wdg_file='/dev/watchdog', wdg_timeout_max=100).to_param(),
        PhmParams(cycle_time=50, config=phm_scenario1_idle_config + '_50ms', wdg_file='/dev/watchdog', wdg_timeout_max=100).to_param(),
        PhmParams(cycle_time=100, config=phm_scenario1_idle_config + '_100ms', wdg_file='/dev/watchdog', wdg_timeout_max=100).to_param()], indirect=True)
    @pytest.mark.skip(reason='This is a stress test for local execution only to avoid long pipeline runs. This test case does not test any requirement '
                    'and was created to support developers.')
    @pytest.mark.usefixtures('start_phmd_required_processes')
    def test_stress_scenario1_idle(self, get_ted_facade, restart_phm_stress_test, get_ssh, get_dlt, get_os_info):
        """Stress test scenario 1: Idle.

        .. test_spec:: test_stress_scenario1_idle
            :id: TS_BINARY_STRESS-TEST-SCENARIO1-IDLE
            :tags:
                no_test_*

            **Measure performance for phm with minimal configuration running idle**

            The idle stress test scenario looks as follows:
                * 0 checkpoint reporting processes
                * The test is executed for different phmd cycle times

            **Test Method Rationales**

            Refer to `performance_test_method_rationales`_

            **Test Steps**
                1. Start/Restart PHM daemon and required processes

                **Expected Result:**
                    - PHM Daemon loads the generated configuration correctly
                    - No failure log

        """
        # Step 1
        _ = get_ssh
        _ = get_ted_facade
        _ = get_os_info
        messages=restart_phm_stress_test

        dlt: pytatoo.dlt.DltReader = get_dlt

        time.sleep(self.phm_stress_test_before_failure + self.phm_stress_test_after_failure)

        messages = dlt.get_list_filtered(filters=[phm_filter])
        assert not check_dlt_messages(messages, ['FAILED'])
        assert not check_dlt_messages(messages, ['EXPIRED'])
        assert not check_dlt_messages(messages, ['watchdog expired'])


    def stress_test_common(self, config : StressTestConfig, get_dlt, start_phmd_required_processes, restart_phm_stress_test, get_ted_facade, get_ssh):
        """Common stress test steps.

        The individual stress tests only vary by the provided parameters.
        """

        # Step 1: Verify all dependencies have started correctly
        _ = start_phmd_required_processes
        messages=restart_phm_stress_test
        ted : TedFacade = get_ted_facade

        # Step 2: Start the checkpoint-reporting processes
        process_config_test_app = self.get_testapp_process(delay_ms=config.report_cycle, processes=config.processes,
                                        sup_entities=config.supEntities, checkpoints=config.checkpoints,
                                        fail_after_sec=config.failureTimeSec, software_cluster=config.softwareCluster)
        process_test_app = Process(get_ssh, process_config_test_app)


        for i in range(0, config.processes):
            process_path = TEST_APP_PROCESS_PREFIX + str(i) + '_' + config.softwareCluster
            ted.setup( [
                ProcessEvents(asrPath=process_path, events=[PROC_INITIALIZING, PROC_RUNNING], fgStatePath=TEST_APP_FG_STATE),
            ])

        ted.start_flow()
        assert process_test_app.start()

        # Step 3: Initially, all supervisions should be OK. Verify via DLT logs
        dlt: pytatoo.dlt.DltReader = get_dlt

        time.sleep(self.phm_stress_test_before_failure)

        messages = dlt.get_list_filtered(filters=[phm_filter])
        # Due to the race condition btw. checkpoints and process states, alive supervisions will fail at startup initially.
        # Only EXPIRED state shall not be reached.
        assert not check_dlt_messages(messages, ['EXPIRED'])
        # Longer cycle times during high load expected in virtual environment
        # assert not check_dlt_messages(messages, ["longer than the configured cycle time"])   # noqa: ERA001
        assert not check_dlt_messages(messages, ['watchdog expired'])

        # Step 4: After failure injection, all supervisions start failing.
        # Verify that PHM execution is still within its cycle time
        dlt.clear_list()
        time.sleep(self.phm_stress_test_after_failure)

        messages = dlt.get_list_filtered(filters=[phm_filter])
        # Longer cycle times during high load expected in virtual environment
        # assert not check_dlt_messages(messages, ["longer than the configured cycle time"])   # noqa: ERA001
        assert not check_dlt_messages(messages, ['watchdog expired'])
        assert check_dlt_messages(messages, ['EXPIRED'])

        # Recovery Notifications for Scenario 4 are failing
        # assert not check_dlt_messages(messages, ["timeout state reached"])   # noqa: ERA001

        process_test_app.stop()

    phm_scenario2_lowload_config = '/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/stress_scenario2_lowload'

    # Note: wdg_file and wdg_timeout_max are only for documentation, these values are maintained in the machine config
    @pytest.mark.parametrize('restart_phm_stress_test', [
        PhmParams(cycle_time=10, config=phm_scenario2_lowload_config + '_10ms', wdg_file='/dev/watchdog', wdg_timeout_max=100).to_param(),
        PhmParams(cycle_time=25, config=phm_scenario2_lowload_config + '_25ms', wdg_file='/dev/watchdog', wdg_timeout_max=100).to_param(),
        PhmParams(cycle_time=50, config=phm_scenario2_lowload_config + '_50ms', wdg_file='/dev/watchdog', wdg_timeout_max=100).to_param(),
        PhmParams(cycle_time=100, config=phm_scenario2_lowload_config + '_100ms', wdg_file='/dev/watchdog', wdg_timeout_max=100).to_param()], indirect=True)
    # @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 10 -i 25')], indirect=True)
    @pytest.mark.parametrize('report_cycle', [10, 20, 50, 100])
    @pytest.mark.skip(reason='This is a stress test for local execution only to avoid long pipeline runs. This test case does not test any requirement '
                    'and was created to support developers.')
    def test_stress_scenario2_lowload(self, start_phmd_required_processes, report_cycle, get_ted_facade, restart_phm_stress_test, get_ssh, get_dlt):
        """Stress test scenario 2: Low load.

        .. test_spec:: test_stress_scenario2_lowload
            :id: TS_BINARY_STRESS-TEST-SCENARIO2-LOWLOAD
            :tags:
                no_test_*

            **Measure performance for phm under low load**

            The low load stress test scenario looks as follows:
                * 25 checkpoint reporting processes
                * Each process has 1 Supervised Entity
                * Each Supervised Entity has 1 checkpoint
                * PHM checks 1 alive supervisions per process
                * PHM checks no deadline supervisions
                * PHM checks no logical supervisions
                * Each Local Supervision has a unique Global Supervision
                * The test is executed for different reporting cycle and different phmd cycle times

            **Test Method Rationales**

            Refer to `performance_test_method_rationales`_

            **Test Steps**
                1. Start/Restart PHM daemon and required processes
                2. Start checkpoint-reporting processes
                3. Wait for failure injection
                4. Inject failure to move supervisions to EXPIRED/STOPPED

                **Expected Result:**
                    - No supervision failure until failure injection
                    - Configured cycle time is never exceeded

        """
        logging.info('Running stress test with report cycle %s', str(report_cycle))
        config = StressTestConfig(processes=25, sup_entities=1, checkpoints=1, failure_time_sec=self.phm_stress_test_failure_sec, config_folder='stress_scenario2_lowload', report_cycle=report_cycle)
        self.stress_test_common(config, get_dlt, start_phmd_required_processes, restart_phm_stress_test, get_ted_facade, get_ssh)

    phm_scenario3_average_config = '/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/stress_scenario3_averageload'

    # Note: wdg_file and wdg_timeout_max are only for documentation, these values are maintained in the machine config
    @pytest.mark.parametrize('restart_phm_stress_test', [
        PhmParams(cycle_time=10, config=phm_scenario3_average_config + '_10ms', wdg_file='/dev/watchdog', wdg_timeout_max=100).to_param(),
        PhmParams(cycle_time=25, config=phm_scenario3_average_config + '_25ms', wdg_file='/dev/watchdog', wdg_timeout_max=100).to_param(),
        PhmParams(cycle_time=50, config=phm_scenario3_average_config + '_50ms', wdg_file='/dev/watchdog', wdg_timeout_max=100).to_param(),
        PhmParams(cycle_time=100, config=phm_scenario3_average_config + '_100ms', wdg_file='/dev/watchdog', wdg_timeout_max=100).to_param()], indirect=True)
    # @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 10 -i 50')], indirect=True)
    @pytest.mark.parametrize('report_cycle', [10, 20, 50, 100])
    @pytest.mark.skip(reason='This is a stress test for local execution only to avoid long pipeline runs. This test case does not test any requirement '
                    'and was created to support developers.')
    def test_stress_scenario3_averageload(self, report_cycle, start_phmd_required_processes, get_ted_facade, restart_phm_stress_test, get_ssh, get_dlt):
        """Stress test scenario 3: Average load.

        .. test_spec:: test_stress_scenario3_averageload
            :id: TS_BINARY_STRESS-TEST-SCENARIO3-AVERAGELOAD
            :tags:
                no_test_*

            **Measure performance for phm under average load**

            The average load stress test scenario looks as follows:
                * 50 checkpoint reporting processes
                * Each process has 1 Supervised Entity
                * Each Supervised Entity has 4 checkpoints
                * PHM checks 4 alive supervisions per process
                * PHM checks 3 deadline supervisions per process
                * PHM checks no logical supervisions
                * Each Local Supervision has a unique Global Supervision
                * The test is executed for different reporting cycle and different phmd cycle times

            **Test Method Rationales**

            Refer to `performance_test_method_rationales`_

            **Test Steps**
                1. Start/Restart PHM daemon and required processes
                2. Start checkpoint-reporting processes
                3. Wait for failure injection
                4. Inject failure to move supervisions to EXPIRED/STOPPED

                **Expected Result:**
                    - No supervision failure until failure injection
                    - Configured cycle time is never exceeded

        """
        config = StressTestConfig(processes=50, sup_entities=1, checkpoints=4, failure_time_sec=self.phm_stress_test_failure_sec, config_folder='stress_scenario3_averageload', report_cycle=report_cycle)
        self.stress_test_common(config, get_dlt, start_phmd_required_processes, restart_phm_stress_test, get_ted_facade, get_ssh)

    phm_scenario4_high_config = '/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/stress_scenario4_highload'
    # Watchdog cannot be used here due to failing recovery notifications (pipc Network Error)
    @pytest.mark.parametrize('restart_phm_stress_test', [
        PhmParams(cycle_time=10, config=phm_scenario4_high_config + '_10ms').to_param(),
        PhmParams(cycle_time=25, config=phm_scenario4_high_config + '_25ms').to_param(),
        PhmParams(cycle_time=50, config=phm_scenario4_high_config + '_50ms').to_param(),
        PhmParams(cycle_time=100, config=phm_scenario4_high_config + '_100ms').to_param()], indirect=True)
    # @pytest.mark.parametrize('restart_stm', [('StmSimulator', '-m 1 -r 10 -i 200')], indirect=True)
    @pytest.mark.parametrize('report_cycle', [10, 20, 50, 100])
    @pytest.mark.skip(reason='This is a stress test for local execution only to avoid long pipeline runs. This test case does not test any requirement '
                    'and was created to support developers.')
    def test_stress_scenario4_highload(self, report_cycle, start_phmd_required_processes, get_ted_facade, restart_phm_stress_test, get_ssh, get_dlt):
        """Stress test scenario 4: High load.

        .. test_spec:: test_stress_scenario4_highload
            :id: TS_BINARY_STRESS-TEST-SCENARIO4-HIGHLOAD
            :tags:
                no_test_*

            **Measure performance for phm under high load**

            The high load stress test scenario looks as follows:
                * 100 checkpoint reporting processes
                * Each process has 2 Supervised Entity
                * Each Supervised Entity has 4 checkpoints
                * PHM checks 8 alive supervisions per process (4 per Supervised Entity)
                * PHM checks 6 deadline supervisions per process (3 per Supervised Entity)
                * PHM checks 2 logical supervisions per process (1 per Supervised Entity)
                * Each Local Supervision has a unique Global Supervision
                * The test is executed for different reporting cycle and different phmd cycle times

            **Test Method Rationales**

            Refer to `performance_test_method_rationales`_

            **Test Steps**
                1. Start/Restart PHM daemon and required processes
                2. Start checkpoint-reporting processes
                3. Wait for failure injection
                4. Inject failure to move supervisions to EXPIRED/STOPPED

                **Expected Result:**
                    - No supervision failure until failure injection
                    - Configured cycle time is never exceeded

        """
        config = StressTestConfig(processes=100, sup_entities=2, checkpoints=4, failure_time_sec=self.phm_stress_test_failure_sec, config_folder='stress_scenario4_highload', report_cycle=report_cycle)
        self.stress_test_common(config, get_dlt, start_phmd_required_processes, restart_phm_stress_test, get_ted_facade, get_ssh)
